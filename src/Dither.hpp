#pragma once
#include <cmath>
#include <cstdint>
#include <random>
#include <stdexcept>
namespace halo {
enum class DitherMode { Off, RPDF, TPDF, HighPassTPDF };
class Dither {
 std::mt19937_64 rng;
 double previous = 0;
 double uniform() { return std::generate_canonical<double,53>(rng)-0.5; }
public:
 explicit Dither(std::uint64_t seed):rng(seed){}
 double quantize(double x,int bits,DitherMode mode) {
  if(bits!=16 && bits!=24 && bits!=32) throw std::invalid_argument("Unsupported PCM depth");
  if(!std::isfinite(x)) throw std::runtime_error("Nonfinite sample");
  const double scale=std::ldexp(1.0,bits-1);
  double noise=0;
  switch(mode) {
   case DitherMode::Off: break;
   case DitherMode::RPDF: noise=uniform(); break;
   case DitherMode::TPDF: noise=uniform()+uniform(); break;
   case DitherMode::HighPassTPDF: {double u=uniform(); noise=u-previous; previous=u; break;}
  }
  const double q=std::round(x*scale+noise);
  if(q < -scale || q >= scale) throw std::overflow_error("PCM overload; reduce gain explicitly");
  return q/scale;
 }
};
}
