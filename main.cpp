#include "vector.h"
#include <iostream>

int main() {
  Vector<int> vec;
  vec.push_back(2);
  vec.push_back(3);
  vec.push_back(3);
  vec.push_back(3);

  std::cout << vec.size() << std::endl;
}