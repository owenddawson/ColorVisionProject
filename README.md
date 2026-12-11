# RGB Color Comparison Tool

## Description

This program reads a palette of colors from a file and compares every unique pair using a red-green color-vision model. Each pair's distinguishability is reported as High Risk, Caution, or Safe.

Colors can be written in a text file (one color per line) as comma-separated RGB values (each channel can be an integer or decimal from 0 to 255) or as hex codes (e.g. #FF7F0E). Hex codes are also read from JSON lists and from the fill and stroke colors of an SVG. Repeated colors are only compared once.

Each color is simulated for protanopia and deuteranopia using the Machado (2009) model, and the pair is rated by whichever of the two makes the colors harder to tell apart.

At least two colors are required.

## Developer

Owen Dawson

## Example

To compile the program use the command:

```bash
g++ main.cpp color.cpp -o main
```

to run the program use the command:

```bash
./main
```

Here is an example of the program running with palette.txt:

```text
Enter the palette file name (.txt, .json, or .svg):
palette.txt
Compared (3) colors.

High Risk (1)
  Color 2 vs Color 3 (7.1%)

Caution (1)
  Color 1 vs Color 2 (12.27%)

Safe (1)
  Color 1 vs Color 3 (27.41%)
```

## Sources

- Machado, G. M., Oliveira, M. M., & Fernandes, L. A. F. (2009). A physiologically-based model for simulation of color vision deficiency. *IEEE Transactions on Visualization and Computer Graphics, 15*(6), 1291-1298.
