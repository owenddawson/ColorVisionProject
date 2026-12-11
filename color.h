//Authored by: Owen Dawson
#ifndef COLOR_H
#define COLOR_H

const double MAX_CHANNEL = 255;

class color {
public:
  color(double red, double green, double blue);

  double getRed() const;
  double getGreen() const;
  double getBlue() const;
  color simulate(const double matrix[3][3]) const;

private:
  double r;
  double g;
  double b;
};

#endif
