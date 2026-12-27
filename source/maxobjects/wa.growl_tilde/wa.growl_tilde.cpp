#include "wa.growl_tilde.h"
/*
#include <MaxPatcher.h>

Growl::Instance::Instance(const atoms& args)
   : object<Growl::Instance>()
   , vector_operator<>()
   , in_gate{this, "(signal/number) gate 0/1, (list) pitch velocity", "signal"}
   , out{this, "(signal) growl", "signal"}
   , freq{this, "freq", 85.0, description{"Fundamental (Hz)"}}
   , jitter{this, "jitter", 0.03, description{"Random pitch wobble"}}
   , sub{this, "sub", 0.6, description{"Sub-octave level"}}
   , noiseamt{this, "noiseamt", 0.5, description{"Breath noise level"}}
   , fryrate{this, "fryrate", 35.0, description{"Rattle rate (Hz)"}}
   , frydepth{this, "frydepth", 0.7, description{"Rattle amount"}}
   , drive{this, "drive", 6.0, description{"Distortion"}}
   , vowel{this, "vowel", 1.0, description{"0=U 1=O 2=A"}}
   , shift{this, "shift", 0.9, description{"Formant scale"}}
   , width{this, "width", 2.5, description{"Formant bandwidth multiplier"}}
   , burst{this, "burst", 0.8, description{"Consonant level"}}
   , cstart{this, "cstart", 0, description{"Consonant on note-on (0-10)"}}
   , cend{this, "cend", 0, description{"Consonant on note-off (0-10)"}}
   , att{this, "att", 8.0, description{"Attack (ms)"}}
   , rel{this, "rel", 120.0, description{"Release (ms)"}}
   , gain{this, "gain", 2.0, description{"Output gain"}}
   , number{this, "number", "Gate 0/1", Max::Patcher::minBind(this, &Instance::numberFunction)}
   , list{this, "list", "pitch velocity", Max::Patcher::minBind(this, &Instance::listFunction)}
   , dspsetup{this, "dspsetup", Max::Patcher::minBind(this, &Instance::setupFunction)}
{
}

void Growl::Instance::operator()(audio_bundle input, audio_bundle output)
{
   const Params p = snapshot(); // read attributes once per vector
   const bool sigGate = in_gate.has_signal_connection();
   const double* in = input.samples(0);
   double* out = output.samples(0);

   for (int i = 0; i < input.frame_count(); ++i)
   {
      out[i] = voice.process(sigGate ? in[i] : gate, p);
   }
}

atoms Growl::Instance::numberFunction(const atoms& args, const int inlet)
{
   gate = static_cast<double>(args[0]) > 0.0 ? 1.0 : 0.0;
   return {};
}

atoms Growl::Instance::listFunction(const atoms& args, const int inlet)
{
   if (args.size() < 2)
      return {};
   const double pitch = args[0];
   const double vel = args[1];
   if (vel > 0)
   {
      freq = 440.0 * std::pow(2.0, (pitch - 69.0) / 12.0);
      gate = 1.0;
      note = static_cast<int>(pitch);
   }
   else if (static_cast<int>(pitch) == note)
   { // ignore stale note-offs (legato)
      gate = 0.0;
   }
   return {};
}

atoms Growl::Instance::setupFunction(const atoms& args, const int inlet)
{
   voice.set_samplerate(args[0]);
   return {};
}

Growl::Params Growl::Instance::snapshot() const
{
   Params p;
   p.freq = freq;
   p.jitter = jitter;
   p.sub = sub;
   p.noiseamt = noiseamt;
   p.fryrate = fryrate;
   p.frydepth = frydepth;
   p.drive = drive;
   p.vowel = vowel;
   p.shift = shift;
   p.width = width;
   p.burst = burst;
   p.cstart = cstart;
   p.cend = cend;
   p.att = att;
   p.rel = rel;
   p.gain = gain;
   return p;
}

MIN_EXTERNAL(Growl::Instance);
*/

#include "c74_min.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

using namespace c74::min;

namespace Growl
{

   // Minimal State-Variable Bandpass Filter (Chamberlin/ZDF-friendly normalized form)
   struct SvBandpass
   {
      double ic1 = 0.0;
      double ic2 = 0.0;

      void reset()
      {
         ic1 = 0.0;
         ic2 = 0.0;
      }

      double process(double x, double cutoff_hz, double q, double sr)
      {
         cutoff_hz = std::clamp(cutoff_hz, 20.0, sr * 0.45);
         q = std::clamp(q, 0.2, 20.0);

         const double g = std::tan(PI * cutoff_hz / sr);
         const double k = 1.0 / q;
         const double a1 = 1.0 / (1.0 + g * (g + k));
         const double a2 = g * a1;
         const double a3 = g * a2;

         const double v3 = x - ic2;
         const double v1 = a1 * ic1 + a2 * v3;
         const double v2 = ic2 + a2 * ic1 + a3 * v3;

         ic1 = 2.0 * v1 - ic1;
         ic2 = 2.0 * v2 - ic2;

         // Bandpass output
         return k * v1;
      }
   };

   // Rosenberg-style glottal pulse from phase in [0, 1)
   inline double rosenberg_pulse(double phase, double open_quotient = 0.65, double speed_quotient = 0.7)
   {
      const double tp = std::clamp(open_quotient * speed_quotient, 0.05, 0.9);
      const double te = std::clamp(open_quotient, tp + 0.05, 0.98);

      if (phase < tp)
      {
         const double t = phase / tp;
         return 0.5 * (1.0 - std::cos(PI * t));
      }
      if (phase < te)
      {
         const double t = (phase - tp) / (te - tp);
         return std::cos(0.5 * PI * t);
      }
      return 0.0;
   }

   inline double fast_tanh(double x)
   {
      return std::tanh(x);
   }

   inline double sanitize_env(double x)
   {
      if (!std::isfinite(x))
      {
         return 0.0;
      }
      return std::clamp(std::abs(x), 0.0, 1.0);
   }

   // Fast deterministic xorshift32 PRNG for audio-rate noise
   inline double next_noise(uint32_t& state)
   {
      state ^= state << 13;
      state ^= state >> 17;
      state ^= state << 5;
      return (static_cast<double>(state) / 2147483647.5) - 1.0;
   }

   class Voice : public object<Voice>, public sample_operator<2, 1>
   {
   public:
      MIN_DESCRIPTION{"Coupled vocal/false-cord death metal growl synthesizer with envelope-driven formants and fricative bursts."};
      MIN_TAGS{"audio, synthesis, physical modeling"};
      MIN_AUTHOR{"Min-DevKit"};
      MIN_RELATED{"gen~, svf~, reson~, average~"};

      inlet<> pitch_in{this, "(signal) fundamental pitch in Hz (or CV-mapped)", "signal"};
      inlet<> env_in{this, "(signal) envelope or gate signal (0.0 - 1.0) to open formants, grit, and fricatives", "signal"};
      outlet<> out{this, "(signal) growl output", "signal"};

      // Core vocal controls
      attribute<number> base_hz{this, "base_hz", 85.0,
                                description{"Fallback fundamental frequency in Hz when pitch_in is disconnected/zero."}};

      attribute<number> sub_mix{this, "sub_mix", 0.65,
                                range{0.0, 1.0},
                                description{"Subharmonic (f0/2) blend into the glottal source."}};

      attribute<number> rattle_rate{this, "rattle_rate", 32.0,
                                    range{1.0, 120.0},
                                    description{"False-cord oscillation/rattle speed (Lorenz integration rate)."}};

      attribute<number> rattle_depth{this, "rattle_depth", 0.45,
                                     range{0.0, 1.0},
                                     description{"Cross-modulation depth from false cords into glottal source."}};

      attribute<number> grit_drive{this, "grit_drive", 3.2,
                                   range{0.5, 12.0},
                                   description{"Base asymmetric nonlinear saturation drive."}};

      attribute<number> bias{this, "bias", 0.14,
                             range{-0.5, 0.5},
                             description{"DC/asymmetry bias for even-order chest harmonics."}};

      // Formant centers (defaulting to a dropped-larynx guttural "u/o" shape)
      attribute<number> f1_hz{this, "f1_hz", 330.0, range{150.0, 900.0}, description{"Base Formant 1 (throat/jaw)."}};
      attribute<number> f2_hz{this, "f2_hz", 720.0, range{400.0, 1800.0}, description{"Base Formant 2 (tongue/vowel)."}};
      attribute<number> f3_hz{this, "f3_hz", 2350.0, range{1200.0, 4200.0}, description{"Formant 3 (snarl/rasp)."}};

      // Envelope / gate modulation depths
      attribute<number> env_f1_depth{this, "env_f1_depth", 240.0,
                                     range{0.0, 600.0},
                                     description{"Max upward F1 sweep in Hz at full envelope/gate."}};

      attribute<number> env_f2_depth{this, "env_f2_depth", 420.0,
                                     range{0.0, 1200.0},
                                     description{"Max upward F2 sweep in Hz at full envelope/gate."}};

      attribute<number> env_grit_depth{this, "env_grit_depth", 4.5,
                                       range{0.0, 10.0},
                                       description{"Max additional saturation drive at full envelope/gate."}};

      attribute<number> env_attack_ms{this, "env_attack_ms", 8.0,
                                      range{0.5, 100.0},
                                      description{"Envelope follower attack time in ms (tames raw gates)."}};

      attribute<number> env_release_ms{this, "env_release_ms", 90.0,
                                       range{5.0, 500.0},
                                       description{"Envelope follower release time in ms."}};

      // Fricative / consonant burst controls
      attribute<number> noise_mix{this, "noise_mix", 0.55,
                                  range{0.0, 1.5},
                                  description{"Scaled fricative/noise blend into the glottal source."}};

      attribute<number> noise_center_hz{this, "noise_center_hz", 3100.0,
                                        range{900.0, 8500.0},
                                        description{"Center frequency for the fricative bandpass filter."}};

      attribute<number> noise_q{this, "noise_q", 1.4,
                                range{0.4, 8.0},
                                description{"Q factor for the fricative bandpass filter."}};

      attribute<number> transient_boost{this, "transient_boost", 1.6,
                                        range{0.0, 4.0},
                                        description{"Extra burst weight on rising envelope edges for sharper consonants."}};

      message<> dspsetup{
         this, "dspsetup",
         MIN_FUNCTION{
            sr_ = std::max(1.0, static_cast<double>(samplerate()));
      reset_state();
      return {};
   }
}; // namespace Growl

samples<1> operator()(sample pitch_cv, sample env_cv)
{
   const double f0 = (std::isfinite(pitch_cv) && pitch_cv > 10.0)
                        ? static_cast<double>(pitch_cv)
                        : static_cast<double>(base_hz);

   // 0. Envelope / gate follower with anti-zipper smoothing + onset transient
   const double env_target = sanitize_env(static_cast<double>(env_cv));
   const double atk_samples = std::max(1.0, (static_cast<double>(env_attack_ms) * 0.001) * sr_);
   const double rel_samples = std::max(1.0, (static_cast<double>(env_release_ms) * 0.001) * sr_);
   const double coeff = (env_target > env_state_)
                           ? (1.0 - std::exp(-1.0 / atk_samples))
                           : (1.0 - std::exp(-1.0 / rel_samples));
   const double prev_env = env_state_;
   env_state_ += (env_target - env_state_) * coeff;

   // Positive delta catches syllable/consonant onsets and decays smoothly
   const double env_delta = std::max(0.0, env_state_ - prev_env) * sr_ * 0.025;
   const double burst_follower = std::max(env_delta, burst_state_ * 0.996);
   burst_state_ = std::clamp(burst_follower, 0.0, 2.0);

   // Slight curve so mid-level syllables still open the jaw naturally
   const double env_shaped = std::pow(std::clamp(env_state_, 0.0, 1.0), 0.75);

   // 1. Substepped Lorenz attractor (false-cord chaotic driver)
   const double dt = (static_cast<double>(rattle_rate) / sr_) * 0.35;
   constexpr double sigma = 10.0;
   constexpr double rho = 28.0;
   constexpr double beta = 8.0 / 3.0;

   for (int s = 0; s < 2; ++s)
   {
      const double dx = sigma * (lz_y_ - lz_x_);
      const double dy = lz_x_ * (rho - lz_z_) - lz_y_;
      const double dz = lz_x_ * lz_y_ - beta * lz_z_;
      lz_x_ += dx * dt * 0.5;
      lz_y_ += dy * dt * 0.5;
      lz_z_ += dz * dt * 0.5;
   }
   const double chaos = std::clamp(lz_x_ * 0.06, -1.0, 1.0);

   // 2. Coupled glottal phases (f0 + subharmonic f0/2) with false-cord FM
   const double mod_f0 = std::max(20.0, f0 * (1.0 + 0.18 * static_cast<double>(rattle_depth) * chaos));
   phase_main_ += mod_f0 / sr_;
   if (phase_main_ >= 1.0)
      phase_main_ -= 1.0;

   phase_sub_ += (0.5 * mod_f0) / sr_;
   if (phase_sub_ >= 1.0)
      phase_sub_ -= 1.0;

   const double g_main = rosenberg_pulse(phase_main_, 0.68, 0.72);
   const double g_sub = rosenberg_pulse(phase_sub_, 0.74, 0.65);

   // Filtered fricative/noise burst scaled by envelope + transient onset
   const double raw_noise = next_noise(rng_state_);
   const double fricative_bp = fricative_.process(
      raw_noise,
      static_cast<double>(noise_center_hz),
      static_cast<double>(noise_q),
      sr_);
   const double fricative_scale = static_cast<double>(noise_mix) * (env_shaped + static_cast<double>(transient_boost) * burst_state_);
   const double fricative_burst = fricative_bp * fricative_scale;

   // Cross-modulate false-cord chaos with glottal opening, then inject fricative burst
   const double glottal = (1.0 - static_cast<double>(sub_mix)) * g_main + static_cast<double>(sub_mix) * g_sub;
   const double source = glottal * (1.0 + static_cast<double>(rattle_depth) * chaos) + 0.12 * static_cast<double>(rattle_depth) * chaos + fricative_burst;

   // 3. Envelope-modulated asymmetric waveshaping (even + odd harmonics)
   const double eff_drive = std::clamp(
      static_cast<double>(grit_drive) + env_shaped * static_cast<double>(env_grit_depth),
      0.5, 16.0);
   const double driven = source * eff_drive + static_cast<double>(bias);
   const double shaped = fast_tanh(driven) - fast_tanh(static_cast<double>(bias));

   // 4. Envelope-opened vocal-tract formants + light post-formant bite
   const double eff_f1 = std::clamp(
      static_cast<double>(f1_hz) + env_shaped * static_cast<double>(env_f1_depth),
      150.0, 1200.0);
   const double eff_f2 = std::clamp(
      static_cast<double>(f2_hz) + env_shaped * static_cast<double>(env_f2_depth),
      400.0, 2600.0);

   const double r1 = f1_.process(shaped, eff_f1, 3.2, sr_);
   const double r2 = f2_.process(shaped, eff_f2, 4.0, sr_);
   const double r3 = f3_.process(shaped, static_cast<double>(f3_hz), 5.5, sr_);

   const double tract = 0.55 * r1 + 0.35 * r2 + 0.25 * r3;
   const double out_sample = fast_tanh(tract * (1.2 + 0.6 * env_shaped));

   return {static_cast<sample>(out_sample)};
}

private:
void reset_state()
{
   phase_main_ = 0.0;
   phase_sub_ = 0.0;
   env_state_ = 0.0;
   burst_state_ = 0.0;
   rng_state_ = 0x9E3779B9u;
   lz_x_ = 0.1;
   lz_y_ = 0.0;
   lz_z_ = 0.0;
   fricative_.reset();
   f1_.reset();
   f2_.reset();
   f3_.reset();
}

double sr_ = 48000.0;
double phase_main_ = 0.0;
double phase_sub_ = 0.0;
double env_state_ = 0.0;
double burst_state_ = 0.0;
uint32_t rng_state_ = 0x9E3779B9u;

double lz_x_ = 0.1;
double lz_y_ = 0.0;
double lz_z_ = 0.0;

SvBandpass fricative_;
SvBandpass f1_, f2_, f3_;
}
;

} // namespace Growl

MIN_EXTERNAL(Growl::Voice);
