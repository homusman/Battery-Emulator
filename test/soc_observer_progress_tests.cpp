#include <gtest/gtest.h>

#include "../Software/src/devboard/utils/soc_observer_progress.h"

TEST(SocObserverProgress, CountsBeforeFirstAnchorWithoutClaimingACleanLeg) {
  SocObserverProgress p;
  EXPECT_FALSE(p.valid);
  p.reset(0);
  p.add(12.5f);
  EXPECT_TRUE(p.valid);
  EXPECT_TRUE(p.counting);
  EXPECT_EQ(p.anchor, 0);
  EXPECT_FLOAT_EQ(p.charge_Ah, 12.5f);
  EXPECT_FLOAT_EQ(p.net_Ah, 12.5f);
}

TEST(SocObserverProgress, ReversalsHaveSeparatePositiveTotalsAndSignedNet) {
  SocObserverProgress p;
  p.reset(1);
  p.add(-20.0f);
  p.add(3.5f);
  EXPECT_FLOAT_EQ(p.discharge_Ah, 20.0f);
  EXPECT_FLOAT_EQ(p.charge_Ah, 3.5f);
  EXPECT_FLOAT_EQ(p.net_Ah, -16.5f);
}

TEST(SocObserverProgress, RejectedProgressRemainsVisibleAndKeepsFirstReason) {
  SocObserverProgress p;
  p.reset(2);
  p.add(8.0f);
  p.mark_dirty("power input missing");
  p.counting = false;
  EXPECT_FLOAT_EQ(p.net_Ah, 8.0f);
  p.mark_dirty("loop stalled");
  EXPECT_STREQ(p.reason, "power input missing");
  p.add(2.0f);
  EXPECT_FLOAT_EQ(p.charge_Ah, 10.0f);
  EXPECT_TRUE(p.dirty);
}

TEST(SocObserverProgress, AnchorAndManualResetClearOnlyLiveProgress) {
  SocObserverProgress p;
  p.reset(1);
  p.add(-15.0f);
  p.mark_dirty("no pack voltage");
  p.reset(2);
  EXPECT_EQ(p.anchor, 2);
  EXPECT_FALSE(p.dirty);
  EXPECT_FALSE(p.counting);
  EXPECT_EQ(p.reason, nullptr);
  EXPECT_FLOAT_EQ(p.net_Ah, 0.0f);
  EXPECT_FLOAT_EQ(p.discharge_Ah, 0.0f);
  p.add(4.0f);
  p.reset(0);
  EXPECT_TRUE(p.valid);
  EXPECT_EQ(p.anchor, 0);
  EXPECT_FLOAT_EQ(p.charge_Ah, 0.0f);
}
