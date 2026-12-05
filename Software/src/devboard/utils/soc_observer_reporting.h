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

inline const char* soc_observer_leg_status(const SocObserverProgress& progress) {
  if (!progress.valid) return "not_initialized";
  if (progress.anchor == 0) return "unanchored";
  return progress.dirty ? "unclean" : "clean_so_far";
}

#endif
