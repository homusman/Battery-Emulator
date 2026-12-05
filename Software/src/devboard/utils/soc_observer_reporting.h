#ifndef SOC_OBSERVER_REPORTING_H
#define SOC_OBSERVER_REPORTING_H

#include <stdint.h>
#include "soc_observer_progress.h"

// Reporting only: never changes the integrator, anchors, Ah counts or voltage protections.
inline uint16_t soc_observer_reported_pptt(uint16_t counted, bool at_full, uint16_t ceiling,
                                         uint16_t full, uint16_t empty) {
  if (at_full || full <= empty + 1u) return counted;
  const uint16_t maximum = full - 1u;
  if (ceiling > maximum) ceiling = maximum;
  if (ceiling <= empty) ceiling = empty + 1u;
  return counted > ceiling ? ceiling : counted;
}

inline uint16_t soc_observer_reported_window(uint16_t counted, bool at_full, bool at_empty,
                                              uint16_t ceiling, uint16_t floor) {
  // Corrupt/crossed settings must not lift the output above the charge ceiling.
  if (ceiling < 2u) ceiling = 2u;
  if (ceiling > 9999u) ceiling = 9999u;
  if (floor < 1u) floor = 1u;
  if (floor >= ceiling) floor = ceiling - 1u;
  const uint16_t capped = soc_observer_reported_pptt(counted, at_full, ceiling, 10000, 0);
  return !at_empty && capped < floor ? floor : capped;
}

inline const char* soc_observer_leg_status(const SocObserverProgress& progress) {
  if (!progress.valid) return "not_initialized";
  if (progress.anchor == 0) return "unanchored";
  return progress.dirty ? "unclean" : "clean_so_far";
}

#endif
