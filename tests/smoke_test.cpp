#include <gtest/gtest.h>

#include "dag/version.hpp"

// Phase 0 smoke test: proves the library links and CTest runs.
// Real graph/channel/executor tests arrive in phases 1+.

TEST(Smoke, VersionIsNotEmpty) {
  EXPECT_FALSE(dag::version().empty());
}

TEST(Smoke, VersionMatchesProject) {
  EXPECT_EQ(dag::version(), "0.1.0");
}
