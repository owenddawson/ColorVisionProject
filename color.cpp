//Authored by: Owen Dawson
#include "color.h"

#include <algorithm>

double clampChannel(double value);

color::color(double red, double green, double blue) {
  r = red;
  g = green;
  b = blue;
}

double color::getRed() const {
  return r;
}

double color::getGreen() const {
  return g;
}

double color::getBlue() const {
  return b;
}

color color::simulate(const double matrix[3][3]) const {
  const double newR = matrix[0][0] * r + matrix[0][1] * g + matrix[0][2] * b;
  const double newG = matrix[1][0] * r + matrix[1][1] * g + matrix[1][2] * b;
  const double newB = matrix[2][0] * r + matrix[2][1] * g + matrix[2][2] * b;

  return color(clampChannel(newR), clampChannel(newG), clampChannel(newB));
}

double clampChannel(double value) {
  return std::min(std::max(value, 0.0), MAX_CHANNEL);
}
