# Independent SoC and voltage charge-taper minimum power

The settings page now has two independent 0–2000 W minimum-power settings:

- SoC taper minimum charge power (legacy storage key CHGTAPERFLOOR).
- Voltage taper minimum charge power (new key CHGTAPERVFLOOR).

These are minimums through the taper band, not nonzero power at its endpoint.
The SoC taper still reaches zero at 100% scaled/reported SoC. The voltage taper
still reaches zero at its configured ending cell voltage, retaining its existing
50 mV release hysteresis. Both start from the existing safety/user-capped
allowance; the lower result wins, rather than multiplying the reductions.

An unset voltage minimum inherits the existing shared value, so valid existing
UI settings do not change on upgrade. Saving the settings writes the new
independent field. No higher power or different voltage is selected automatically.
The SoC minimum is also capped by the incoming allowance, correcting a case
where its floor could raise a smaller nonzero BMS/user power limit. Neither
minimum can override a safety zero.

Why retain SoC taper? It is a soft approach to the reported upper SoC limit,
helps maintain stable inverter operation near the top, and can allow a balancing
trickle. It is not required for observer Ah integration. The Tesla driver makes
it optional for LFP and mandatory for other selected chemistries; this change
does not alter that policy or any chemistry setting. The source explains the
function's purpose but cannot establish a particular operator's historical
reason for re-enabling it.

A drifted SoC estimate can reach its taper before the cell-voltage knee, making
a small shared tail take a long time to reach the physical full anchor. Separate
minimums allow the SoC approach and final voltage tail to be tuned independently.
They do not fix a wrong capacity estimate or a SoC scaling window: if the reported
SoC reaches 100% before the observer's physical full anchor, the SoC taper still
stops charging. Check real versus reported SoC when diagnosing this condition.

Observer full anchoring requires fresh power input, maximum cell voltage at/above
the configured full threshold, and measured absolute power at/below the configured
anchor power limit for the existing debounce period. A voltage-controlled tail
must allow that combination; a charge-power allowance is not a guaranteed actual
charging power. No anchor voltage or power threshold is changed here.

Validation: six native taper cases plus ten existing observer/metrics cases pass,
including independent tails, zero endpoints, incoming safety zero, smaller BMS/user
limits, legacy profile, overflow-resistant arithmetic and lower-limit selection.
Web help validation and C++ formatting checks pass. Full board compilation and
manual firmware installation remain separate steps; production was not changed.

Rollback: use the previous firmware. It ignores CHGTAPERVFLOOR and returns to the
legacy shared CHGTAPERFLOOR value; record both chosen values before rollback.

