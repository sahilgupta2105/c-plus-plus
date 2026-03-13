#include <iostream>
#include <string>
#include <vector>

#include "vector.h"

struct Small {
  int x;
};

struct Medium {
  int data[32];
};

struct Large {
  std::string s;
};

struct Tracker {
  Tracker() {
    if (track)
      std::cout << "Tracker::ctor\n";

    some_random_data_ = new int[size_];
  };
  Tracker(Tracker &other) {
    if (track)
      std::cout << "Tracker::copy_ctor\n";

    some_random_data_ = new int[size_];
    for (int i = 0; i < size_; i++) {
      some_random_data_[i] = other.some_random_data_[i];
    }
  };
  Tracker(Tracker &&other) {
    if (track)
      std::cout << "Tracker::move_ctor\n";
    some_random_data_ = other.some_random_data_;
    other.some_random_data_ = nullptr;
  };
  ~Tracker() {
    if (track)
      std::cout << "Tracker::dtor\n";

    if (some_random_data_ != nullptr)
      delete[] some_random_data_;
  };

  Tracker &operator=(Tracker &other) {
    if (track)
      std::cout << "Tracker::copy_assign\n";

    for (int i = 0; i < size_; i++) {
      some_random_data_[i] = other.some_random_data_[i];
    }
    return *this;
  };

  Tracker &operator=(Tracker &&other) {
    if (track)
      std::cout << "Tracker::move_assign\n";

    some_random_data_ = other.some_random_data_;
    other.some_random_data_ = nullptr;

    return *this;
  };

private:
  int *some_random_data_;
  int size_ = 1e6; // 4MB
  bool track = false;
};

void profile_tracker() {
  PROFILE_SCOPE("Tracker profiling");
  MyVector<Tracker> vec;
  for (int i = 0; i < 1e3; i++)
    vec.push_back(Tracker());

  std::cout << vec.size() << std::endl;
}

void profile_growth_factor() {
  for (double growth_factor : std::array<double, 3>{1.25, 1.5, 2}) {
    std::cout << "Growth factor: " << growth_factor << std::endl;
    for (int n_iter = 1e6; n_iter < 1e7; n_iter *= 10) {
      std::cout << "n_iter: " << n_iter << std::endl;

      {
        PROFILE_SCOPE("Small");
        MyVector<Small> vec(growth_factor);
        for (int i = 0; i < n_iter; i++)
          vec.push_back(Small());
      }

      {
        PROFILE_SCOPE("Medium");
        MyVector<Medium> vec(growth_factor);
        for (int i = 0; i < n_iter; i++)
          vec.push_back(Medium());
      }

      {
        PROFILE_SCOPE("Large");
        MyVector<Large> vec(growth_factor);
        for (int i = 0; i < n_iter; i++)
          vec.push_back(Large{std::string(200, 'x')});
      }
    }
  }
}

int main() {
  MyVector<int> vec;
  std::vector<int> std_vec;
  {
    PROFILE_SCOPE("std::vector");
    for (int i = 0; i < 10e7; i++)
      std_vec.push_back(i);
  }

  {
    PROFILE_SCOPE("MyVector");
    for (int i = 0; i < 10e7; i++)
      vec.push_back(i);
  }

  std::vector<int> std_vec1;
  std_vec1.reserve(10e7);
  {
    PROFILE_SCOPE("std::vector with reserve");
    for (int i = 0; i < 10e7; i++)
      std_vec1.push_back(i);
  }

  MyVector<int> vec2(1.25);
  {
    PROFILE_SCOPE("MyVector with growth factor 1.25");
    for (int i = 0; i < 10e7; i++)
      vec2.push_back(i);
  }

  MyVector<int> vec3(1.5);
  {
    PROFILE_SCOPE("MyVector with growth factor 1.5");
    for (int i = 0; i < 10e7; i++)
      vec3.push_back(i);
  }

  // profile_tracker();
  // profile_growth_factor();

  return 0;
}