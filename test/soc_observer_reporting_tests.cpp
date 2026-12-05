#include <gtest/gtest.h>
#include "../Software/src/devboard/utils/soc_observer_reporting.h"

TEST(SocObserverReporting, CapDoesNotChangeCountAndConfirmedAnchorReleasesIt) {
  const uint16_t counted = 9999;
  EXPECT_EQ(soc_observer_reported_pptt(counted, false, 9800, 10000, 0), 9800);
  EXPECT_EQ(counted, 9999);
  EXPECT_EQ(soc_observer_reported_pptt(10000, true, 9800, 10000, 0), 10000);
  EXPECT_EQ(soc_observer_reported_pptt(9799, false, 9800, 10000, 0), 9799);
  EXPECT_EQ(soc_observer_reported_pptt(10000, false, 9800, 10000, 0), 9800);
  EXPECT_EQ(soc_observer_reported_pptt(9999, false, 9999, 10000, 0), 9999);
  EXPECT_EQ(soc_observer_reported_pptt(9999, false, 65000, 10000, 0), 9999);
}

TEST(SocObserverReporting, LegStatusTracksAnchorDirtAndReset) {
  SocObserverProgress p;
  EXPECT_STREQ(soc_observer_leg_status(p), "not_initialized");
  p.reset(0);p.add(1.0f);
  EXPECT_STREQ(soc_observer_leg_status(p), "unanchored");
  p.reset(2);p.add(10.0f);
  EXPECT_STREQ(soc_observer_leg_status(p), "clean_so_far");
  p.mark_dirty("power input missing");
  EXPECT_STREQ(soc_observer_leg_status(p), "unclean");
  p.reset(1);
  EXPECT_STREQ(soc_observer_leg_status(p), "clean_so_far");
}

TEST(SocObserverReporting, FloorWaitsForVoltageAnchorAndDoesNotRescale) {
  EXPECT_EQ(soc_observer_reported_window(100, false, false, 9800, 600), 600);
  EXPECT_EQ(soc_observer_reported_window(0, false, false, 9800, 600), 600);
  EXPECT_EQ(soc_observer_reported_window(0, false, true, 9800, 600), 0);
  EXPECT_EQ(soc_observer_reported_window(700, false, false, 9800, 600), 700);
  EXPECT_EQ(soc_observer_reported_window(0, false, false, 9999, 1), 1);
  EXPECT_EQ(soc_observer_reported_window(10000, false, false, 9800, 600), 9800);
  EXPECT_EQ(soc_observer_reported_window(10000, true, false, 9800, 600), 10000);
  EXPECT_EQ(soc_observer_reported_window(100, false, false, 9800, 9900), 9799);
}
