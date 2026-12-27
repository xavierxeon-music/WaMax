#ifndef GrowlToolsH
#define GrowlToolsH

#include <cstdint>

namespace Growl
{
   // Minimal State-Variable Bandpass Filter (Chamberlin/ZDF-friendly normalized form)
   struct SvBandpass
   {
      double ic1 = 0.0;
      double ic2 = 0.0;

      void reset();
      double process(double x, double cutoff_hz, double q, double sr);
   };

   // Rosenberg-style glottal pulse from phase in [0, 1)
   double rosenberg_pulse(double phase, double open_quotient = 0.65, double speed_quotient = 0.7);
   double fast_tanh(double x);
   double sanitize_env(double x);

   // Fast deterministic xorshift32 PRNG for audio-rate noise
   double next_noise(uint32_t& state);

} // namespace Growl

#endif // NOT GrowlToolsH
