#ifndef VECTOR_H
#define VECTOR_H

#include <cstddef>
#include <iostream>

template <typename T> class Vector {
public:
  Vector() : data_(nullptr), size_(0), capacity_(0) {};
  ~Vector() {
    if (data_ != nullptr) {
      delete[] data_;
    }
  };

  // copy ctor
  // copy assignment operator
  // move ctor
  // move assignment operator

  void push_back(T &&value) {
    // if we are at capacity need to expand
    if (size_ == capacity_) {
      T *new_data_ = new T[2 * capacity_];
      for (std::size_t i = 0; i < capacity_; i++) {
        *(new_data_ + i) = *(data_ + i);
      }
      delete data_;
      data_ = new_data_;
    }

    // Q: for rvalue, how to move, and for lvalue how to copy?
    *(data_ + size_) = value;
    size_++;
    std::cout << "Added " << value << std::endl;
  };

  // emplace_back
  // size
  // capacity
  // operator[]

private:
  T *data_;
  std::size_t size_;
  std::size_t capacity_;
};

#endif // VECTOR_H