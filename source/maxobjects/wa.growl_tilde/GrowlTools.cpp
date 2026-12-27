#include "GrowlTools.h"

#include <algorithm>
//#include <array>
#include <cmath>
#include <numbers>

static constexpr double PI = std::numbers::pi;

void Growl::SvBandpass::reset()
{
   ic1 = 0.0;
   ic2 = 0.0;
}

double Growl::SvBandpass::process(double x, double cutoff_hz, double q, double sr)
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

// Rosenberg-style glottal pulse from phase in [0, 1)
double Growl::rosenberg_pulse(double phase, double open_quotient, double speed_quotient)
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

double Growl::fast_tanh(double x)
{
   return std::tanh(x);
}

double Growl::sanitize_env(double x)
{
   if (!std::isfinite(x))
   {
      return 0.0;
   }
   return std::clamp(std::abs(x), 0.0, 1.0);
}

// Fast deterministic xorshift32 PRNG for audio-rate noise
double Growl::next_noise(uint32_t& state)
{
   state ^= state << 13;
   state ^= state >> 17;
   state ^= state << 5;
   return (static_cast<double>(state) / 2147483647.5) - 1.0;
}