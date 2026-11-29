#include <gtest/gtest.h>

#include "../Software/src/devboard/utils/charge_taper.h"

TEST(ChargeTaper, IndependentFloorsHaveDifferentTailLimits) {
  EXPECT_EQ(tapered_charge_power_W(6000, 1, 100, 2000), 2000u);
  EXPECT_EQ(tapered_charge_power_W(6000, 1, 100, 400), 400u);
}

TEST(ChargeTaper, EndpointAndSafetyZeroOverrideEitherFloor) {
  EXPECT_EQ(tapered_charge_power_W(6000, 0, 100, 2000), 0u);
  EXPECT_EQ(tapered_charge_power_W(0, 50, 100, 2000), 0u);
}

TEST(ChargeTaper, FloorNeverRaisesAnIncomingNonzeroLimit) {
  EXPECT_EQ(tapered_charge_power_W(100, 1, 100, 2000), 100u);
  EXPECT_EQ(tapered_charge_power_W(100, 50, 100, 400), 100u);
}

TEST(ChargeTaper, SharedLegacyFloorPreservesTheNormalProfile) {
  EXPECT_EQ(tapered_charge_power_W(6000, 50, 100, 400), 3000u);
  EXPECT_EQ(tapered_charge_power_W(6000, 1, 100, 400), 400u);
  EXPECT_EQ(tapered_charge_power_W(6000, 50, 100, 0), 3000u);
  EXPECT_EQ(tapered_charge_power_W(6000, 1, 100, 0), 60u);
}

TEST(ChargeTaper, OutsideBandPassesThroughAndMultiplicationDoesNotOverflow) {
  EXPECT_EQ(tapered_charge_power_W(6000, 150, 100, 2000), 6000u);
  EXPECT_EQ(tapered_charge_power_W(6000, 50, 0, 400), 6000u);
  EXPECT_EQ(tapered_charge_power_W(2000000, 9999, 10000, 400), 1999800u);
}

TEST(ChargeTaper, LowerLimitWinsWithoutMultiplyingTheTapers) {
  const uint32_t soc_W = tapered_charge_power_W(6000, 1, 100, 2000);
  const uint32_t voltage_W = tapered_charge_power_W(6000, 1, 100, 400);
  EXPECT_EQ(soc_W < voltage_W ? soc_W : voltage_W, 400u);
}
