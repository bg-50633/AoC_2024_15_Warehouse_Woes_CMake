#include <gtest/gtest.h>

#include"Robot.h"
#include"Warehouse.h"

// Demonstrate some basic assertions.
TEST(DemoTest, BasicAssertions) {
	// Expect two strings not to be equal.
	EXPECT_STRNE("hello", "world") << "DemoTest-BasicAssertions: Basic assertion 1 failed.";
	// Expect equality.
	EXPECT_EQ(7 * 6, 42) << "DemoTest-BasicAssertions: Basic assertion 2 failed.";
}

TEST(RobotTests, SetPositionTest) {
	Robot robot;
	Position2D posSet{1, 2};
	Position2D posGet{};

	robot.SetPosition(posSet);
	posGet = robot.GetPosition();

	EXPECT_EQ(posSet.x, posGet.x) << "RobotTests-SetPositionTest: Set position X failed";
	EXPECT_EQ(posSet.y, posGet.y) << "RobotTests-SetPositionTest: Set position Y failed";
}