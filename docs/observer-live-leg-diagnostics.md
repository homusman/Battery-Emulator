# Live observer leg Ah diagnostics

The existing clean charge/discharge leg sensors are the most recent completed
clean anchor-to-anchor legs, independently for each direction. They remain
unknown until such a leg completes in the current firmware session. The all-leg
sensors also require a completed anchor-to-anchor leg but do not require it to
be clean. These completed-leg figures are RAM diagnostics, not restored from
the saved working-capacity value after reboot.

New MQTT-discovered Home Assistant diagnostic sensors:

- Observer current leg charge (Ah): gross positive charge counted in this leg.
- Observer current leg discharge (Ah): gross discharged charge, also positive.
- Observer current leg net (Ah): charge minus discharge; positive into the pack.

They become available when the observer initializes, without waiting for an
anchor or a clean run. Reversals appear in the two gross counters and subtract
from net Ah. Values continue accumulating if a leg becomes unclean. Missing
power or invalid voltage does not invent charge: the counters hold, counting
is false, and the first unclean reason is retained.

Attributes on each new sensor:

- start_anchor: none, full or empty.
- counting: whether the latest observer update integrated a valid sample.
- clean_so_far: an anchor exists and no cleanliness failure has been observed.
  This is not acceptance: completion, minimum duration and capacity-learning
  limits are evaluated separately by the existing observer.
- reason: awaiting first anchor, the first cleanliness failure, or none.

Counts reset at startup, manual SET_SOC, and every fired anchor, including a
repeat of the same anchor. They are not lifetime totals and are not saved to
flash. The existing completed-leg sensors, capacity learning, anchor rules,
SoC integration and inverter commands are unchanged.

Build the firmware for the existing board and install manually using the usual
firmware procedure. MQTT discovery publishes the new diagnostic entities after
the updated firmware connects. This change does not install or restart a live
emulator. Rolling back to the previous firmware removes the new values; any
retained discovery entries can remain unknown until manually removed in HA.

Validation: native C++ tests cover unanchored progress, polarity/reversals,
unclean progress, first-reason retention and anchor/manual-reset behavior,
alongside the existing observer capacity/energy tests. Full board firmware
compilation is a separate check.

