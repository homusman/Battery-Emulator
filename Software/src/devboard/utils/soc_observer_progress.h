#ifndef SOC_OBSERVER_PROGRESS_H
#define SOC_OBSERVER_PROGRESS_H

#include <stdint.h>

// Live terminal Ah since startup, a manual SOC reset, or the latest anchor.
// These diagnostics never decide whether a completed leg can teach capacity.
struct SocObserverProgress {
  bool valid = false;
  bool counting = false;
  uint8_t anchor = 0;  // 0 = unanchored, 1 = full, 2 = empty
  bool dirty = false;
  const char* reason = nullptr;
  float charge_Ah = 0.0f;
  float discharge_Ah = 0.0f;
  float net_Ah = 0.0f;  // positive into the pack; reversals subtract

  void reset(uint8_t start_anchor) {
    valid = true;
    counting = false;
    anchor = start_anchor;
    dirty = false;
    reason = nullptr;
    charge_Ah = 0.0f;
    discharge_Ah = 0.0f;
    net_Ah = 0.0f;
  }

  void add(float delta_Ah) {
    net_Ah += delta_Ah;
    if (delta_Ah >= 0.0f) {
      charge_Ah += delta_Ah;
    } else {
      discharge_Ah -= delta_Ah;
    }
    counting = true;
  }

  void mark_dirty(const char* why) {
    if (!dirty) {
      dirty = true;
      reason = why;
    }
  }
};

#endif
