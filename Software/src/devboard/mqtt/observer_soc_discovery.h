#ifndef OBSERVER_SOC_DISCOVERY_H
#define OBSERVER_SOC_DISCOVERY_H

// Kept independent of ESP32 services so the actual discovery payload is host-testable.
template <typename Document>
void set_observer_soc_discovery(Document& doc, const char* command_topic, const char* state_topic) {
  doc["name"] = "Observer SoC override";
  doc["command_topic"] = command_topic;
  doc["state_topic"] = state_topic;
  doc["value_template"] = "{{ value_json.observer_soc | default(none) }}";
  doc["min"] = 0;
  doc["max"] = 100;
  doc["step"] = 0.1;
  doc["mode"] = "box";
  doc["unit_of_measurement"] = "%";
  doc["icon"] = "mdi:battery-sync";
  doc["entity_category"] = "diagnostic";
  doc["retain"] = false;
  doc["qos"] = 0;
  doc["optimistic"] = false;
  doc["availability_mode"] = "all";
  doc["availability"][1]["topic"] = state_topic;
  doc["availability"][1]["value_template"] =
      "{{ 'online' if value_json.observer_soc_ready | default(false) else 'offline' }}";
}

#endif
