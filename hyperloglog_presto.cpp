//===----------------------------------------------------------------------===//
//
//                         BusTub
//
// hyperloglog_presto.cpp
//
//===----------------------------------------------------------------------===//

#include "primer/hyperloglog_presto.h"
#include <bitset>
#include "primer/hyperloglog.h"

namespace bustub {

/** @brief Parameterized constructor. */
template <typename KeyType>
HyperLogLogPresto<KeyType>::HyperLogLogPresto(int16_t n_leading_bits) : cardinality_(0) {
  _b=n_leading_bits;
  if (_b < 0) { _b = 0; }
  if(_b>20){
    _b=20;
  }
  _m = 1ULL << _b;
  //this initialise all the register or buckets we have
  dense_bucket_.assign(_m,0);
}

/** @brief Element is added for HLL calculation. */
template <typename KeyType>
auto HyperLogLogPresto<KeyType>::AddElem(KeyType val) -> void {
    hash_t hash = CalculateHash(val);
    
    // 1. Extract the index (first b bits)
    // If hash is 64-bit, shift right by (64 - b)
    uint16_t idx = (hash >> (64 - _b));

    uint64_t search_bits = hash & ((1ULL << (64 - _b)) - 1);

    // count zeros from RIGHT to LEFT
    uint8_t rho = 1;
    bool found = false;

    for (int i = 0; i < (64 - _b); i++) {
      if (search_bits & (1ULL << i)) {
        rho = i + 1;
        found = true;
        break;
      }
    }

    if (!found) {
      rho = (64 - _b) + 1;
    }

  // 3. Get current 7-bit value from split buckets
  uint8_t dense_val = (uint8_t)(dense_bucket_[idx].to_ulong());
  uint8_t overflow_val = 0;
  if (overflow_bucket_.count(idx)) {
    overflow_val = (uint8_t)(overflow_bucket_[idx].to_ulong());
  }
  uint8_t current_register_val = (overflow_val << 4) | dense_val;

  // 4. Update if the new rho is greater
  if (rho > current_register_val) {
    dense_bucket_[idx] = std::bitset<4>(rho & 0xF); // Lower 4 bits
    uint8_t new_overflow = (rho >> 4) & 0x7;       // Upper 3 bits rho higher 3 bit & 111
    if (new_overflow >0) {
      overflow_bucket_[idx] = std::bitset<3>(new_overflow);
    }
  }
}
/** @brief Function to compute cardinality. */
template <typename T>
auto HyperLogLogPresto<T>::ComputeCardinality() -> void {
    int64_t n=_m;
    double sum=0.0;
    for(int j=0;j<n;j++){
      uint8_t dense_val = (uint8_t)(dense_bucket_[j].to_ulong());
      uint8_t overflow_val = 0;
      if (overflow_bucket_.count(j)) {
        overflow_val = (uint8_t)(overflow_bucket_[j].to_ulong());
      }
      uint8_t current_register_val = (overflow_val << 4) | dense_val;
      
      sum+=pow(2,-1*current_register_val);
    }
    cardinality_=CONSTANT*_m*_m;
    cardinality_/=sum;
}
template class HyperLogLogPresto<int64_t>;
template class HyperLogLogPresto<std::string>;
}  // namespace bustub
