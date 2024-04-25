
#include "cs225/PNG.h"
#include "FloodFilledImage.h"
#include "Animation.h"

#include "ImageTraversal.h"

#include "colorPicker/RainbowColorPicker.h"
#include "colorPicker/GradientColorPicker.h"
#include "colorPicker/GridColorPicker.h"
#include "colorPicker/SolidColorPicker.h"
#include "colorPicker/MyColorPicker.h"

using namespace cs225;

int main() {
  PNG png; png.readFromFile("../data/pacman.png");

  FloodFilledImage image(png);
  
  Traversals::ImageTraversal left_eye(png, Point(47, 82), 0.2, {
    Traversals::dfs_add, Traversals::dfs_pop, Traversals::dfs_peek
  });
  RainbowColorPicker rainbow(0.5);

  image.addFloodFill(left_eye, rainbow);

  Traversals::ImageTraversal right_eye(png, Point(108, 92), 0.2, {
    Traversals::bfs_add, Traversals::bfs_pop, Traversals::bfs_peek
  });
  PNG fill; fill.readFromFile("../data/i.png");
  MyColorPicker mine(fill,15);

  image.addFloodFill(right_eye, mine);

  Animation animation = image.animate(6);
  
  PNG lastFrame = animation.getFrame( animation.frameCount() - 1 );
  lastFrame.writeToFile("myFloodFill.png");
  animation.write("myFloodFill.gif");


  return 0;
}
