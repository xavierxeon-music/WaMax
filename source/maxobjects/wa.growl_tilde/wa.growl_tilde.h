#ifndef GrowlH
#define GrowlH
/*
#include "c74_min.h"
using namespace c74::min;

#include "GrowlVoice.h"

namespace Growl
{

   class Instance : public object<Instance>, public vector_operator<>
   {
   public:
      MIN_DESCRIPTION{"Death-metal growl synthesizer with vowels and consonants."};

   public:
      Instance(const atoms& args = {});

   public:
      void operator()(audio_bundle input, audio_bundle output);

   private:
      atoms numberFunction(const atoms& args, const int inlet);
      atoms listFunction(const atoms& args, const int inlet);
      atoms setupFunction(const atoms& args, const int inlet);
      Params snapshot() const;

   private:
      inlet<> in_gate;
      outlet<> out;

      attribute<number> freq;
      attribute<number> jitter;
      attribute<number> sub;
      attribute<number> noiseamt;
      attribute<number> fryrate;
      attribute<number> frydepth;
      attribute<number> drive;
      attribute<number> vowel;
      attribute<number> shift;
      attribute<number> width;
      attribute<number> burst;
      attribute<int> cstart;
      attribute<int> cend;
      attribute<number> att;
      attribute<number> rel;
      attribute<number> gain;

      message<> number;
      message<> list;
      message<> dspsetup;

      Voice voice;
      double gate{0.0};
      int note{-1};
   };

} // namespace Growl
*/

#include "c74_min.h"
using namespace c74::min;

#include "GrowlTools.h"

namespace Growl
{
   class Voice : public object<Voice>, public sample_operator<2, 1>
   {
   public:
      MIN_DESCRIPTION{"Coupled vocal/false-cord death metal growl synthesizer with envelope-driven formants and fricative bursts."};

   public:
      Voice(const atoms& args = {});

   public:
      samples<1> operator()(sample pitch_cv, sample env_cv);

   private:
      void reset_state();
      atoms dspSetupFunction(const atoms& args, const int inlet);

   private:
      inlet<> pitch_in;
      inlet<> env_in;
      outlet<> out;

      // Core vocal controls
      attribute<number> base_hz;
      attribute<number> sub_mix;
      attribute<number> rattle_rate;
      attribute<number> rattle_depth;
      attribute<number> grit_drive;
      attribute<number> bias;

      // Formant centers (defaulting to a dropped-larynx guttural "u/o" shape)
      attribute<number> f1_hz;
      attribute<number> f2_hz;
      attribute<number> f3_hz;

      // Envelope / gate modulation depths
      attribute<number> env_f1_depth;
      attribute<number> env_f2_depth;
      attribute<number> env_grit_depth;
      attribute<number> env_attack_ms;
      attribute<number> env_release_ms;

      // Fricative / consonant burst controls
      attribute<number> noise_mix;
      attribute<number> noise_center_hz;
      attribute<number> noise_q;
      attribute<number> transient_boost;

      message<> dspsetup;

   private:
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
   };
} // namespace Growl

#endif // GrowlH
