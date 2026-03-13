#ifndef VECTOR_H
#define VECTOR_H

#include <cmath>
#include <cstddef>
#include <iostream>
#include <memory>

#include "timer.h"

template <typename T> class MyVector {
public:
  MyVector(double growth_factor = 2)
      : data_(nullptr), growth_factor_(growth_factor), size_(0),
        capacity_(0) {};
  ~MyVector() { deallocate(); };

  // copy ctor
  // copy assignment operator
  // move ctor
  // move assignment operator

  void push_back(const T &value) {
    maybe_expand();
    traits::construct(alloc_, data_ + size_, value);
    size_++;
  };

  void push_back(T &&value) {
    maybe_expand();
    traits::construct(alloc_, data_ + size_, std::move(value));
    size_++;
  };

  // emplace_back

  std::size_t size() { return size_; };

  // capacity
  // operator[]

private:
  T *data_;
  double growth_factor_;
  std::size_t size_;
  std::size_t capacity_;
  std::allocator<T> alloc_;
  using traits = std::allocator_traits<decltype(alloc_)>;

  void maybe_expand() {
    if (size_ != capacity_)
      return;

    // PROFILE_SCOPE("MyVector expansion");
    std::size_t new_capacity =
        capacity_ == 0 ? 1 : std::ceil(growth_factor_ * capacity_);

    T *new_data = traits::allocate(alloc_, new_capacity);

    bool move = true;
    for (std::size_t i = 0; i < capacity_; i++) {
      if (move) {
        traits::construct(alloc_, new_data + i, std::move(data_[i]));
      } else {
        traits::construct(alloc_, new_data + i, data_[i]);
      }
    }
    deallocate();

    // std::cout << ">>> Expanded vector from " << capacity_ << " to "
    //           << new_capacity << std::endl;
    data_ = new_data;
    capacity_ = new_capacity;
  }

  void deallocate() {
    if (size_ != 0) {
      for (std::size_t i = 0; i < size_; i++) {
        data_[i].~T();
      }
    }

    if (capacity_ != 0) {
      traits::deallocate(alloc_, data_, capacity_);
    }
  }
};

#endif // VECTOR_H