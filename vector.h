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
    if (size_ == capacity_) {
      std::size_t new_capacity = capacity_ == 0 ? 1 : 2 * capacity_;

      T *new_data_ = new T[new_capacity];
      for (std::size_t i = 0; i < capacity_; i++) {
        *(new_data_ + i) = *(data_ + i);
      }

      if (capacity_ > 0) {
        delete data_;
      }

      std::cout << "Expanded vector from " << capacity_ << " to "
                << new_capacity << std::endl;
      data_ = new_data_;
      capacity_ = new_capacity;
    }

    // Q: for rvalue, how to move, and for lvalue how to copy?
    *(data_ + size_) = value;
    size_++;
    std::cout << "Added " << value << std::endl;
  };

  // emplace_back

  std::size_t size() { return size_; };

  // capacity
  // operator[]

private:
  T *data_;
  std::size_t size_;
  std::size_t capacity_;
};

#endif // VECTOR_H