#include <gtest/gtest.h>

#include "../Software/src/devboard/utils/soc_observer_metrics.h"

TEST(SocObserverMetrics, FullAnchorCorrectionUsesConfiguredEnergy) {
  const auto before = calculate_soc_observer_metrics(150000, 150, 50000, 8200);
  const auto full = calculate_soc_observer_metrics(150000, 150, 50000, 10000);
  EXPECT_EQ(before.remaining_Wh, 41000u);
  EXPECT_EQ(full.remaining_Wh, 50000u);
  EXPECT_EQ(full.soh_pptt, 10000u);
}

TEST(SocObserverMetrics, HealthUsesWorkingAhAgainstFixedNominalAh) {
  const uint32_t nominal_Ah = 150;
  const auto initial = calculate_soc_observer_metrics(150000, nominal_Ah, 50000, 10000);
  const auto learned = calculate_soc_observer_metrics(135000, nominal_Ah, 50000, 10000);
  EXPECT_EQ(initial.soh_pptt, 10000u);
  EXPECT_EQ(learned.soh_pptt, 9000u);
  EXPECT_TRUE(learned.soh_valid);
  EXPECT_EQ(learned.remaining_Wh, 50000u);
}

TEST(SocObserverMetrics, MissingNominalAhLeavesHealthUnknown) {
  const auto estimated = calculate_soc_observer_metrics(150000, 0, 50000, 10000);
  EXPECT_FALSE(estimated.soh_valid);
  EXPECT_EQ(estimated.remaining_Wh, 50000u);
  EXPECT_FALSE(calculate_soc_observer_metrics(0, 150, 50000, 10000).soh_valid);
}

TEST(SocObserverMetrics, EmptyAndOutOfRangeSocStayWithinConfiguredEnergy) {
  EXPECT_EQ(calculate_soc_observer_metrics(150000, 150, 50000, 0).remaining_Wh, 0u);
  EXPECT_EQ(calculate_soc_observer_metrics(150000, 150, 50000, 10800).remaining_Wh, 50000u);
  EXPECT_EQ(calculate_soc_observer_metrics(150000, 150, 0, 10000).remaining_Wh, 0u);
}

TEST(SocObserverMetrics, LargePacksDoNotOverflowAndHealthIsCapped) {
  const auto large = calculate_soc_observer_metrics(2000000, 2000, 1000000, 10000);
  EXPECT_EQ(large.remaining_Wh, 1000000u);
  EXPECT_EQ(large.soh_pptt, 10000u);
  EXPECT_EQ(calculate_soc_observer_metrics(160000, 150, 50000, 10000).soh_pptt, 10000u);
}
