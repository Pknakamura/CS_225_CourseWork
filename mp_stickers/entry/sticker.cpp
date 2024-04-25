#include "Image.h"
#include "StickerSheet.h"

#include <iostream>

int main() {
  Image alma; alma.readFromFile("../data/alma.png");
  Image i;    i.readFromFile("../data/i.png");

  StickerSheet sheet(alma);

  sheet.addSticker(i, -42, -225);

  Image render = sheet.render();

  std::cout << render.width() << std::endl;
  std::cout << render.height() << std::endl;

  render.writeToFile("idk.png");
}
