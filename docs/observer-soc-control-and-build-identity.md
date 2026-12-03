# Observer SoC control and firmware identity

## Home Assistant control

With MQTT and Home Assistant discovery enabled, the BE device exposes **Observer SoC override** in Diagnostics. Enter a percentage from 0 to 100 (0.1 steps). This adjusts the pack-1 Ah observer, not the battery BMS. Each command resets the current learning leg; use it for deliberate calibration rather than normal dispatch.

The control is unavailable when the observer is disabled, its capacity is not available, or forced balancing is active. It reports the actual unscaled observer SoC after BE processes the command, rather than assuming success. Anchor/clamping rules continue to apply. Commands are not retained by MQTT.

After installing firmware, allow MQTT telemetry to update. If the control is absent, enable/re-run Home Assistant discovery in BE settings (including discovery on firmware update). No Home Assistant YAML is required.

## Build identity

The existing web-page version label, MQTT Emulator Version sensor and Home Assistant device software version use the same build identifier:

- Clean tagged builds retain their release version.
- Git builds without tags show `dev-<commit> (branch)`.
- Locally modified firmware adds `-dirty-<source fingerprint>`.
- Source ZIP builds without Git metadata show `source-<source fingerprint>`.

A fingerprint identifies source content, not an official release or verified binary. It excludes generated version headers and build outputs. It cannot identify old firmware that only reports `unknown`; flashing a newly identified build is needed for that.

The LilyGo RS485 + CAN board is built using PlatformIO environment `lilygo_330`. Compile with `pio run -e lilygo_330`; use the existing operator-managed update procedure. Do not substitute firmware for a different board. No device flashing is performed by these source changes.

## Validation

`python test/build_identity_tests.py` exercises clean Git builds, tags, dirty/untracked files, repeatability and ZIPs nested below an unrelated Git checkout. `test/observer_soc_discovery_tests.cpp` exercises the actual discovery payload with ArduinoJson, including command bounds, non-retention, state feedback and availability.
