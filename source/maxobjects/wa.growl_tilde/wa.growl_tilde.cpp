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

using namespace c74::min;

namespace {   

// Minimal State-Variable Bandpass Filter (Chamberlin/ZDF-friendly normalized form)
struct SvBandpass {
    double ic1 = 0.0;
    double ic2 = 0.0;

    void reset() {
        ic1 = 0.0;
        ic2 = 0.0;
    }

    double process(double x, double cutoff_hz, double q, double sr) {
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
inline double rosenberg_pulse(double phase, double open_quotient = 0.65, double speed_quotient = 0.7) {
    const double tp = std::clamp(open_quotient * speed_quotient, 0.05, 0.9);
    const double te = std::clamp(open_quotient, tp + 0.05, 0.98);

    if (phase < tp) {
        const double t = phase / tp;
        return 0.5 * (1.0 - std::cos(PI * t));
    }
    if (phase < te) {
        const double t = (phase - tp) / (te - tp);
        return std::cos(0.5 * PI * t);
    }
    return 0.0;
}

inline double fast_tanh(double x) {
    return std::tanh(x);
}

} // namespace

class growl_tilde : public sample_operator<1, 1> {
public:
    MIN_DESCRIPTION{"Coupled vocal/false-cord death metal growl synthesizer."};
    MIN_TAGS{"audio, synthesis, physical modeling"};
    MIN_AUTHOR{"Min-DevKit"};
    MIN_RELATED{"gen~, svf~, reson~"};

    inlet<>  pitch_in{this, "(signal) fundamental pitch in Hz (or CV-mapped)"};
    outlet<> out{this, "(signal) growl output"};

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
        description{"Asymmetric nonlinear saturation drive."}};

    attribute<number> bias{this, "bias", 0.14,
        range{-0.5, 0.5},
        description{"DC/asymmetry bias for even-order chest harmonics."}};

    // Formant centers (defaulting to a dropped-larynx guttural "u/o" shape)
    attribute<number> f1_hz{this, "f1_hz", 330.0, range{150.0, 900.0}, description{"Formant 1 (throat/jaw)."}};
    attribute<number> f2_hz{this, "f2_hz", 720.0, range{400.0, 1800.0}, description{"Formant 2 (tongue/vowel)."}};
    attribute<number> f3_hz{this, "f3_hz", 2350.0, range{1200.0, 4200.0}, description{"Formant 3 (snarl/rasp)."}};

    message<> dspsetup{this, "dspsetup",
        MIN_FUNCTION {
            sr_ = std::max(1.0, static_cast<double>(samplerate()));
            reset_state();
            return {};
        }
    };

    samples<1> operator()(sample pitch_cv) {
        const double f0 = (pitch_cv > 10.0) ? static_cast<double>(pitch_cv) : static_cast<double>(base_hz);

        // 1. Substepped Lorenz attractor (false-cord chaotic driver)
        // Scaled so rattle_rate feels musical; clamped for numerical stability.
        const double dt = (rattle_rate / sr_) * 0.35;
        constexpr double sigma = 10.0;
        constexpr double rho   = 28.0;
        constexpr double beta  = 8.0 / 3.0;

        for (int s = 0; s < 2; ++s) {
            const double dx = sigma * (lz_y_ - lz_x_);
            const double dy = lz_x_ * (rho - lz_z_) - lz_y_;
            const double dz = lz_x_ * lz_y_ - beta * lz_z_;
            lz_x_ += dx * dt * 0.5;
            lz_y_ += dy * dt * 0.5;
            lz_z_ += dz * dt * 0.5;
        }
        const double chaos = std::clamp(lz_x_ * 0.06, -1.0, 1.0);

        // 2. Coupled glottal phases (f0 + subharmonic f0/2) with false-cord FM
        const double mod_f0 = std::max(20.0, f0 * (1.0 + 0.18 * rattle_depth * chaos));
        phase_main_ += mod_f0 / sr_;
        if (phase_main_ >= 1.0) phase_main_ -= 1.0;

        phase_sub_ += (0.5 * mod_f0) / sr_;
        if (phase_sub_ >= 1.0) phase_sub_ -= 1.0;

        const double g_main = rosenberg_pulse(phase_main_, 0.68, 0.72);
        const double g_sub  = rosenberg_pulse(phase_sub_,  0.74, 0.65);

        // Cross-modulate false-cord chaos with glottal opening
        const double glottal = (1.0 - sub_mix) * g_main + sub_mix * g_sub;
        const double source  = glottal * (1.0 + rattle_depth * chaos) + 0.12 * rattle_depth * chaos;

        // 3. Asymmetric waveshaping (even + odd harmonics)
        const double driven = source * grit_drive + bias;
        const double shaped = fast_tanh(driven) - fast_tanh(bias);

        // 4. Parallel vocal-tract formants + light post-formant bite
        const double r1 = f1_.process(shaped, f1_hz, 3.2, sr_);
        const double r2 = f2_.process(shaped, f2_hz, 4.0, sr_);
        const double r3 = f3_.process(shaped, f3_hz, 5.5, sr_);

        const double tract = 0.55 * r1 + 0.35 * r2 + 0.25 * r3;
        const double out_sample = fast_tanh(tract * 1.6);

        return { static_cast<sample>(out_sample) };
    }

private:
    void reset_state() {
        phase_main_ = 0.0;
        phase_sub_  = 0.0;
        lz_x_ = 0.1;
        lz_y_ = 0.0;
        lz_z_ = 0.0;
        f1_.reset();
        f2_.reset();
        f3_.reset();
    }

    double sr_ = 48000.0;
    double phase_main_ = 0.0;
    double phase_sub_  = 0.0;

    double lz_x_ = 0.1;
    double lz_y_ = 0.0;
    double lz_z_ = 0.0;

    SvBandpass f1_, f2_, f3_;
};

MIN_EXTERNAL(growl_tilde);