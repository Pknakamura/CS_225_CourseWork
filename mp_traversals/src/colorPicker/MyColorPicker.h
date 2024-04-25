#pragma once

#include "ColorPicker.h"
#include "cs225/HSLAPixel.h"
#include "../Point.h"
#include "cs225/PNG.h"

using namespace cs225;

/**
 * A color picker class using your own color picking algorithm
 */
class MyColorPicker : public ColorPicker {
public:
  MyColorPicker(const PNG& img, int scale);
  HSLAPixel getColor(unsigned x, unsigned y);

private:
  const PNG& img_;
  int scale_;
};
