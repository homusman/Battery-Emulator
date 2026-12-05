# Observer reporting limits and live leg status

BE Settings > SOC observer now has **Maximum reported SOC before full anchor, percent** (0.01-99.99%, default 99.99%). Save and reboot. Choose a ceiling below the inverter's observed charge-stop threshold, for example 98% when 99% prevents charging. The exact inverter threshold is not established by BE.

The ceiling affects inverter-facing reported SoC after SoC-window scaling. The observer's own SoC, Ah integration, learned capacity, persistence, full/empty anchor detection and nominal remaining-energy calculation are unchanged. A confirmed full anchor releases the ceiling; it applies again after leaving that anchor. Reboot/manual calibration does not fabricate an anchor. Existing cell/pack voltage, current, temperature and charge protections remain active, as does charge taper. This setting cannot override an inverter's independent charge restrictions.

This follows the observer's existing single-pack scope, and does not apply when the observer is disabled, uninitialized, in forced-balancing mode or using multiple configured BE packs. Separate Solis and Fronius installations are not the same as configuring multiple packs within one BE.

MQTT additionally publishes `<BE topic prefix>/observer_current_leg_status` with `not_initialized`, `unanchored`, `clean_so_far`, or `unclean`. It is non-retained and uses the existing BE MQTT availability. HA discovers **Observer current leg status** under Diagnostics. The same status is included in the primary `/info` JSON. Existing start-anchor, counting, clean-so-far and reason attributes remain available. Clean so far is provisional; duration and opposite-anchor requirements still decide whether a completed leg qualifies for learning. Reset/reboot starts unanchored until an anchor is reached.

Source tests cover reporting ceilings, anchor release, scaled output at 100%, lower values, defaults and leg-status transitions. Firmware must be compiled for the LilyGo T-CAN485 (`lilygo_330`) and flashed manually; no production commands are sent by this change.


## Minimum reported SoC before empty anchor

**Minimum reported SOC before empty anchor, percent** defaults to 0.01%, preserving the observer's ordinary just-above-empty reporting. To address an inverter that stops at 5%, choose a value above that threshold, for example 6%, if continuing to the configured voltage-based empty anchor is intended. Save and reboot. The floor must be below the reporting ceiling; crossed settings are not saved.

The floor applies after the existing SoC-window rescaling. It does not rescale the internal counter again or alter the configured empty-anchor voltage. It releases when the empty anchor is confirmed and applies again after leaving that anchor. This intentionally stops the inverter's displayed-SoC reserve from stopping discharge early. Existing cell/BMS/pack protection limits still take precedence; never lower them merely to obtain a clean calibration leg. The anchor's configured cell voltage, load and weakest cell determine physical depth of discharge, not the reported percentage. Reaching an anchor is not proof of 100% physical DoD. Daily operating reserve and occasional calibration are separate choices.
