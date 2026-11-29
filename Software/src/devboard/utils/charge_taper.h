#ifndef CHARGE_TAPER_H
#define CHARGE_TAPER_H

#include <stdint.h>

// Minimum through the band, never above the incoming allowance; zero at its endpoint.
inline uint32_t tapered_charge_power_W(uint32_t base_W, uint32_t remaining, uint32_t span, uint16_t floor_W) {
  if (span == 0 || remaining >= span) {
    return base_W;
  }
  if (base_W == 0 || remaining == 0) {
    return 0;
  }
  const uint32_t linear_W = (uint64_t)base_W * remaining / span;
  const uint32_t bounded_floor_W = floor_W < base_W ? floor_W : base_W;
  return linear_W > bounded_floor_W ? linear_W : bounded_floor_W;
}

#endif
