//Authored by: Owen Dawson
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "color.h"

enum class colorRating { HIGHRISK, CAUTION, SAFE };

struct pairResult {
  std::size_t color1;
  std::size_t color2;
  double distinguishability;
  colorRating rating;
};

/*
  Max distance is black to white, the diagonal of the RGB cube: 255 * sqrt(3). Dividing by it
  gives a 0-100% scale. Each row of the Machado matrices adds up to 1, which leaves black and
  white unchanged, so the same max applies to the modeled distance.
*/
const double MAX_DISTANCE = MAX_CHANNEL * std::sqrt(3.0);
const double PERCENT = 100;
/*
  Thresholds (8% and 16%) were tested on the Okabe-Ito and Matplotlib tab10 palettes.
*/
const double RISK_THRESHOLD = 8;
const double CAUTION_THRESHOLD = 16;
/*
  Protanopia and deuteranopia simulation matrices (severity 1.0) from Machado, Oliveira, and
  Fernandes (2009), "A Physiologically-based Model for Simulation of Color Vision Deficiency."
*/
const double PROTANOPIA[3][3] = {
  {0.152286, 1.052583, -0.204868},
  {0.114503, 0.786281, 0.099216},
  {-0.003882, -0.048116, 1.051998}
};
const double DEUTERANOPIA[3][3] = {
  {0.367322, 0.860646, -0.227968},
  {0.280085, 0.672501, 0.047413},
  {-0.011820, 0.042940, 0.968881}
};
const std::size_t HEX_LENGTH = 6;
const int HEX_PAIR = 2;
const int HEX_BASE = 16;

std::vector<color> readPalette(std::string fileName);
void readHexColors(std::string line, std::vector<color>& colors);
void readRgbColor(std::string line, std::vector<color>& colors);
void addColor(color newColor, std::vector<color>& colors);
double distance(color color1, color color2);
colorRating rateDistinguishability(double distinguishability);
std::vector<pairResult> comparePalette(const std::vector<color>& colors);
std::string getRatingName(colorRating rating);
void printResults(colorRating rating, const std::vector<pairResult>& results);

int main() {
  std::string fileName;
  std::vector<color> colors;
  std::vector<pairResult> results;

  std::cout << "Enter the palette file name (.txt, .json, or .svg):\n";
  std::getline(std::cin, fileName);

  colors = readPalette(fileName);

  if (colors.size() < 2) {
    std::cout << "Please input at least 2 colors to compare.\n";
    return 1;
  }

  results = comparePalette(colors);

  std::cout << "Compared (" << colors.size() << ") colors.\n\n";
  printResults(colorRating::HIGHRISK, results);
  printResults(colorRating::CAUTION, results);
  printResults(colorRating::SAFE, results);

  return 0;
}

std::vector<color> readPalette(std::string fileName) {
  std::vector<color> colors;
  std::ifstream paletteFile(fileName);
  std::string line;

  if (!paletteFile) {
    std::cout << "Could not open " << fileName << ".\n";
    return colors;
  }

  while (std::getline(paletteFile, line)) {
    if (line.find('#') != std::string::npos) {
      readHexColors(line, colors);
    } else {
      readRgbColor(line, colors);
    }
  }

  return colors;
}

void readHexColors(std::string line, std::vector<color>& colors) {
  std::size_t hashIndex = line.find('#');

  while (hashIndex != std::string::npos) {
    const std::string hex = line.substr(hashIndex + 1, HEX_LENGTH);

    if (hex.size() == HEX_LENGTH &&
        hex.find_first_not_of("0123456789abcdefABCDEF") == std::string::npos) {
      addColor(
        color(
          std::stoi(hex.substr(0, HEX_PAIR), nullptr, HEX_BASE),
          std::stoi(hex.substr(HEX_PAIR, HEX_PAIR), nullptr, HEX_BASE),
          std::stoi(hex.substr(HEX_PAIR * 2, HEX_PAIR), nullptr, HEX_BASE)
        ),
        colors
      );
    }

    hashIndex = line.find('#', hashIndex + 1);
  }
}

void readRgbColor(std::string line, std::vector<color>& colors) {
  std::istringstream lineStream(line);
  double r;
  double g;
  double b;
  char firstComma;
  char secondComma;

  if (!(lineStream >> r >> firstComma >> g >> secondComma >> b)) {
    return;
  }

  lineStream >> std::ws;

  if (firstComma != ',' || secondComma != ',' || !lineStream.eof()) {
    std::cout << "Skipped \"" << line << "\": RGB values must be comma separated.\n";
  } else if (
    r < 0 || r > MAX_CHANNEL || g < 0 || g > MAX_CHANNEL || b < 0 || b > MAX_CHANNEL
  ) {
    std::cout << "Skipped \"" << line << "\": RGB values must be between 0 and 255.\n";
  } else {
    addColor(color(r, g, b), colors);
  }
}

void addColor(color newColor, std::vector<color>& colors) {
  for (color existingColor : colors) {
    if (existingColor.getRed() == newColor.getRed() &&
        existingColor.getGreen() == newColor.getGreen() &&
        existingColor.getBlue() == newColor.getBlue()) {
      return;
    }
  }

  colors.push_back(newColor);
}

double distance(color color1, color color2) {
  const double redDifference = color1.getRed() - color2.getRed();
  const double greenDifference = color1.getGreen() - color2.getGreen();
  const double blueDifference = color1.getBlue() - color2.getBlue();

  return std::sqrt(
    redDifference * redDifference +
    greenDifference * greenDifference +
    blueDifference * blueDifference
  );
}

colorRating rateDistinguishability(double distinguishability) {
  if (distinguishability < RISK_THRESHOLD) {
    return colorRating::HIGHRISK;
  } else if (distinguishability < CAUTION_THRESHOLD) {
    return colorRating::CAUTION;
  }

  return colorRating::SAFE;
}

std::vector<pairResult> comparePalette(const std::vector<color>& colors) {
  std::vector<pairResult> results;

  for (std::size_t index1 = 0; index1 < colors.size(); index1++) {
    for (std::size_t index2 = index1 + 1; index2 < colors.size(); index2++) {
      const double protanDistance = distance(
        colors[index1].simulate(PROTANOPIA), colors[index2].simulate(PROTANOPIA)
      );
      const double deutanDistance = distance(
        colors[index1].simulate(DEUTERANOPIA), colors[index2].simulate(DEUTERANOPIA)
      );
      const double modeledDistance = std::min(protanDistance, deutanDistance);
      const double distinguishability = (modeledDistance / MAX_DISTANCE) * PERCENT;

      results.push_back(
        {index1, index2, distinguishability, rateDistinguishability(distinguishability)}
      );
    }
  }

  return results;
}

std::string getRatingName(colorRating rating) {
  switch (rating) {
    case colorRating::HIGHRISK: {
      return "High Risk";
    }
    case colorRating::CAUTION: {
      return "Caution";
    }
    case colorRating::SAFE: {
      return "Safe";
    }
  }

  return "";
}

void printResults(colorRating rating, const std::vector<pairResult>& results) {
  int count = 0;

  for (pairResult result : results) {
    if (result.rating == rating) {
      count++;
    }
  }

  if (count <= 0) {
    return;
  }

  std::cout << getRatingName(rating) << " (" << count << ")\n";
  for (pairResult result : results) {
    if (result.rating == rating) {
      std::cout << "  Color " << result.color1 + 1 << " vs Color " << result.color2 + 1
                << " (" << std::round(result.distinguishability * PERCENT) / PERCENT << "%)\n";
    }
  }
  std::cout << "\n";
}
