#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "cs225/PNG.h"
#include "cs225/HSLAPixel.h"

#include "List.h"

int main() {
  List<int> list1;
  for (int i = 1; i <= 9; i += 1)
      list1.insertBack(i);
  
  std::cout << (*((list1.end())--)) << std::endl;

  return 0;
}
