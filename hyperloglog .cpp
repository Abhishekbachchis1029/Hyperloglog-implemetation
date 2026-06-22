//===----------------------------------------------------------------------===//
//
//                         BusTub
//
// hyperloglog.cpp
//
//===----------------------------------------------------------------------===//

#include "primer/hyperloglog.h"

namespace bustub {

/** @brief Parameterized constructor. */
template <typename KeyType>
HyperLogLog<KeyType>::HyperLogLog(int16_t n_bits) : cardinality_(0) {
  if(n_bits<0){
    b_=0;
  }
  else if(n_bits>20){
    n_bits=20;
  }
  else{
    b_=n_bits;
  }
  m_=(1ULL)<<b_;
  register_.assign(m_,0);//this initilaises m_ register with 0
}

/**
 * @brief Function that computes binary.
 *
 * @param[in] hash
 * @returns binary of a given hash
 */
template <typename KeyType>
auto HyperLogLog<KeyType>::ComputeBinary(const hash_t &hash) const -> std::bitset<BITSET_CAPACITY> {
  /** @TODO(student) Implement this function! */
  std::bitset<BITSET_CAPACITY> b(hash);
  return b;
}

/**
 * @brief Function that computes leading zeros.
 *
 * @param[in] bset - binary values of a given bitset
 * @returns leading zeros of given binary set
 */
template <typename KeyType>
auto HyperLogLog<KeyType>::PositionOfLeftmostOne(const std::bitset<BITSET_CAPACITY> &bset) const -> uint64_t {
  /** @TODO(student) Implement this function! */
  uint64_t leading_zero=0;
  for (int i = BITSET_CAPACITY - 1-b_; i >= 0; i--) {
      if (bset[i] == 1) {
          break;
      }
      leading_zero++;
  }
  return leading_zero + 1;
}

/**
 * @brief Adds a value into the HyperLogLog.
 *
 * @param[in] val - value that's added into hyperloglog
 */
template <typename KeyType>
auto HyperLogLog<KeyType>::AddElem(KeyType val) -> void {
  /** @TODO(student) Implement this function! */
  hash_t hash_val=CalculateHash(val);
  const std::bitset<BITSET_CAPACITY>b_rep=ComputeBinary(hash_val);
  const uint64_t lpos=PositionOfLeftmostOne(b_rep);
  uint64_t ind=0;
  for(int i=0;i<b_;i++){
    if(b_rep[BITSET_CAPACITY-i-1]){
      ind|=(1ULL << (b_ - i - 1));
    }
  }
  register_[ind]=std::max(register_[ind],(uint8_t)lpos);
}

/**
 * @brief Function that computes cardinality.
 */
template <typename KeyType>
auto HyperLogLog<KeyType>::ComputeCardinality() -> void {
  /** @TODO(student) Implement this function! */
  uint64_t n=m_;
  double sum=0.0;
  for(size_t i=0;i<n;i++){
    sum+=pow(2.0,-register_[i]);
  }
  cardinality_=(CONSTANT*m_*m_)/sum;
}

template class HyperLogLog<int64_t>;
template class HyperLogLog<std::string>;

}  // namespace bustub
