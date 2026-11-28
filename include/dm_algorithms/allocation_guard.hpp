#pragma once

#include <memory>

namespace dm_algorithms {

template <class Alloc> class _AllocationGuard {
private:
  using _alloc_traits = std::allocator_traits<Alloc>;

public:
  using allocator_type = Alloc;
  using pointer = _alloc_traits::pointer;
  using size_type = _alloc_traits::size_type;

private:
  const size_type _n;
  pointer _ptr;
  allocator_type &_alloc;

public:
  explicit _AllocationGuard(allocator_type &allocator, size_type n)
      : _alloc(allocator), _n(n), _ptr(_alloc_traits::allocate(_alloc, _n)) {}

  _AllocationGuard(const _AllocationGuard &) = delete;
  _AllocationGuard &operator=(const _AllocationGuard &) = delete;

  _AllocationGuard(_AllocationGuard &&other) = delete;
  _AllocationGuard &operator=(_AllocationGuard &&) = delete;

  ~_AllocationGuard() {
    if (_ptr != nullptr) {
      _alloc_traits::deallocate(_alloc, _ptr, _n);
    }
  }

  pointer release() {
    pointer tmp = _ptr;
    _ptr = nullptr;
    return tmp;
  }

  pointer get() { return _ptr; }
};

}; // namespace dm_algorithms
