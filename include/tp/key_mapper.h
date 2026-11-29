#pragma once

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <numeric>
#include <random>
#include <vector>

namespace mvcc {

// 逻辑热点排名 -> 物理行号：固定种子的置换表把热点均匀打散到全表（§11）。
// 直接映射会让 Zipf 把竞争压到表头几页，行锁与写冲突全部集中在那里；
// 页级局部性应由负载本身制造，而不是由映射放大。
class KeyMapper {
 public:
  KeyMapper(uint64_t row_count, uint64_t seed) {
    assert(row_count > 0);

    permutation_.resize(row_count);
    std::iota(permutation_.begin(), permutation_.end(), uint64_t{0});
    std::mt19937_64 rng(seed);
    std::shuffle(permutation_.begin(), permutation_.end(), rng);
  }

  uint64_t Map(uint64_t rank) const { return permutation_[rank]; }

 private:
  std::vector<uint64_t> permutation_;
};

}  // namespace mvcc
