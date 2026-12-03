#include <gtest/gtest.h>
#include "../Software/src/devboard/mqtt/observer_soc_discovery.h"
#include "../Software/src/lib/bblanchon-ArduinoJson/ArduinoJson.h"

TEST(ObserverSocDiscovery, UsesBoundedExplicitNonRetainedCommand) {
  JsonDocument doc;
  set_observer_soc_discovery(doc, "be/command/SET_SOC", "be/info");
  EXPECT_STREQ(doc["command_topic"], "be/command/SET_SOC");
  EXPECT_EQ(doc["min"].as<int>(), 0);
  EXPECT_EQ(doc["max"].as<int>(), 100);
  EXPECT_NEAR(doc["step"].as<float>(), 0.1f, 1e-6f);
  EXPECT_STREQ(doc["mode"], "box");
  EXPECT_STREQ(doc["entity_category"], "diagnostic");
  EXPECT_FALSE(doc["retain"].as<bool>());
  EXPECT_EQ(doc["qos"].as<int>(), 0);
}

TEST(ObserverSocDiscovery, WaitsForActualUnscaledStateInsteadOfOptimisticSuccess) {
  JsonDocument doc;
  set_observer_soc_discovery(doc, "be/command/SET_SOC", "be/info");
  EXPECT_STREQ(doc["state_topic"], "be/info");
  EXPECT_STREQ(doc["value_template"], "{{ value_json.observer_soc | default(none) }}");
  EXPECT_FALSE(doc["optimistic"].as<bool>());
}

TEST(ObserverSocDiscovery, ObserverReadinessAndBrokerAvailabilityMustBothHold) {
  JsonDocument doc;
  doc["availability"][0]["topic"] = "be/status";
  set_observer_soc_discovery(doc, "be/command/SET_SOC", "be/info");
  EXPECT_STREQ(doc["availability_mode"], "all");
  EXPECT_STREQ(doc["availability"][0]["topic"], "be/status");
  EXPECT_STREQ(doc["availability"][1]["topic"], "be/info");
  EXPECT_NE(std::string(doc["availability"][1]["value_template"].as<const char*>()), "");
}
