#include <type_traits>

#include <gtest/gtest.h>

// 同一个 TU 同时包含配置层与实现层的头。两个层各自定义过 ScanPolicy 时，
// 这里会直接编译失败——装配层（读 Config、驱动 TableScanner）必然是这个场景。
#include "common/config.h"
#include "scan/table_scanner.h"

namespace mvcc {
namespace {

static_assert(std::is_same_v<std::remove_cvref_t<decltype(Config{}.scan_policy)>, ScanPolicy>);

TEST(ExperimentEnums, ScanPolicyParsedFromConfigReachesTheScanner) {
  Config config;
  std::string error;
  ASSERT_TRUE(config.Set("scan_policy", "hotfirst_bypass", &error)) << error;
  EXPECT_EQ(config.scan_policy, ScanPolicy::kHotFirstBypass);
  EXPECT_STREQ(ToString(config.scan_policy), "hotfirst_bypass");
}

}  // namespace
}  // namespace mvcc
