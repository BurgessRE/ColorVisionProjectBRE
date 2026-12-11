// Author: Ethan R. Burgess

#include "color.h"
#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <array>

using namespace std;

const int RGB_CHANNEL_MAX = 255;

// Returns a success check on receiving the colors, pass-by-reference allows for transferring the colors as well.
// Deliverable 3 updates this to accept both hex and rgb for multiple colors in the same file, meaning only one file is accepted and should contain all colors used.
bool inputColor(string filename, vector<Color>& colors, int& duplicates);
//Auxiliary, converts for input color
vector<int> hexToRgb(string hex);
// calculates the differences so they may be assigned to the differences vector.
vector<int> absoluteDifference(array<int, 3> color1rgb, array<int, 3> color2rgb);
// Runs compatibility checks and records the conflicts
void checkCompatibility(vector<Color>& colors, int cbType, double sensitivity);
// Prints colors and their conflicts
void printColor(Color color);

int main() {
  double sensitivity;
  // Colorblindness type
  int cbType;
  // Indicates that the colors from the file were successfully pulled
  bool fileAccessed = false;
  // Pulls colors from the file
  vector<Color> colors;
  // Number of duplicates that were filtered
  int duplicates = 0;
  //Used to mark the most incompatible color
  int leastCompatible = 0;

  // This is setup to have user enter two as I wanted to maintain 1 as a valid input even if it would not be of much value, it effectively necessitates monochrome.
  cout << "Hello, please specify the color blindness sensitivity percentage setting.\nFor more information enter 2\n";
  cin >> sensitivity;

  while (sensitivity >= 1 || sensitivity <= 0) {
    cout << "This setting sets a percentage threshold for Red, Green, and Blue that will flag a poor visibility warning.\n";
    cout << "Please enter a percent as a decimal, we recommend a minimum of 0.07.\n";
    cin >> sensitivity;
  }

  cout << "Color sensitivity set to " << sensitivity * 100 << "%\n";

  do {
    cout << "What color blindness type are we testing for?\n 1 - Red-Green or Green-Red\n 2 - Blue-Yellow\n";
    cin >> cbType;
  } while (cbType != 1 && cbType != 2);

  cout << "Now we'll read the colors from a file, a mix of RGB and hex is allowed.\n" <<
    "Please ensure all colors are on their own line, RGB is in the RRR GGG BBB format, and hex is in the format of #abcdef or abcdef.\n";

  do {
    // File to be accessed
    string filename;
    cout << "Input the file name for your color list\n";
    cin >> filename;
    fileAccessed = inputColor(filename, colors, duplicates);
    if (!fileAccessed) {
      cout << "Couldn't read " << filename << " please try again.\n";
    }

  } while (!fileAccessed);

  cout << colors.size() << " unique colors read\n";
  if (duplicates > 0) {
    cout << duplicates << " duplicate colors filtered out.\n";
  }

  if (cbType == 1) {
    cout << "In order to test compatibility for Red-Green color-blindness we will only examine the Blue Axis:\n";
  }
  else {
    cout << "In order to test compatibility for Blue-Yellow color-blindness we will only examine the Red and Green Axes:\n";
  }

  checkCompatibility(colors, cbType, sensitivity);
  for (Color color : colors) {
    printColor(color);
  }
  for (size_t i = 1; i < colors.size(); i++) {
    if (colors[i].getConflicts() > colors[leastCompatible].getConflicts()) {
      leastCompatible = i;
    }
  }

  if (colors[leastCompatible].getConflicts() > 0) {
    cout << "Most incompatible color: \n";
    printColor(colors[leastCompatible]);

    // Removes the worst, least compatible, color and recalculates incompatibilities if it were removed
    colors.erase(colors.begin() + leastCompatible);
    for (size_t index = 0; index < colors.size(); index++) {
      colors[index].resetConflicts();
    }
    cout << "Rerunning the check without it: \n";
    checkCompatibility(colors, cbType, sensitivity);

    for (Color color : colors) {
      printColor(color);
    }
  }
  else {
    cout << "\nNo incompatibilities found.\n";
  }
  return 0;
}

// Tests colors against each other counting conflicts
void checkCompatibility(vector<Color>& colors, int cbType, double sensitivity) {
  for (size_t index = 0; index < colors.size(); index++) {
    for (size_t subIndex = index + 1; subIndex < colors.size(); subIndex++) {
      vector<int> differences;
      bool compatible = false;
      differences = absoluteDifference(colors[index].getRGB(), colors[subIndex].getRGB());
      // Tests R-G CB
      if (cbType == 1) {
        compatible = (differences[2] >= RGB_CHANNEL_MAX * sensitivity);
      }
      else {
        compatible = (((differences[0] + differences[1])/2.0) >= RGB_CHANNEL_MAX * sensitivity);
      }
      if (!compatible) {
        colors[index].addConflict();
        colors[subIndex].addConflict();
        cout << "Not Compatible: " << colors[index].getHex() << " and " << colors[subIndex].getHex() << endl;
      }
    }
  }
}

// Prints a color in RGB and Hex along with its conflict count
void printColor(Color color) {
  array<int, 3> rgb = color.getRGB();
  cout << "Color RGB: " << rgb[0] << " " << rgb[1] << " " << rgb[2] << endl;
  cout << " |-> Hex: " << color.getHex() << "\n";
  cout << " |-> Incompatibilities: " << color.getConflicts() << endl;
}

// Handles inputting of colors through files
bool inputColor(string filename, vector<Color>& colors, int& duplicates) {
  ifstream file;

  file.open(filename);

  if (file.is_open()) {
    string line;

    while (getline(file, line)) {
      for (int i = line.size() - 1; i >= 0; i--) {
        if (line[i] == '#') {
          line.erase(i, 1);
        }
      }
      // Skips blank lines
      if (line.size() > 0) {
        int r = 0;
        int g = 0;
        int b = 0; 
        bool readColor = true;
        int spaces = 0;
        
        for (size_t i = 0; i < line.size(); i++) {
          if (line[i] == ' ') {
            spaces += 1;
          }
        }
        // Identifies RRR GGG BBB
        if (spaces == 2) {
          int firstSpace = 0;
          int secondSpace = 0;
          firstSpace = line.find(' ');
          secondSpace = line.find(' ', firstSpace + 1);
          r = stoi(line.substr(0, firstSpace));
          g = stoi(line.substr(firstSpace + 1, secondSpace - firstSpace - 1));
          b = stoi(line.substr(secondSpace + 1));
        }
        else if (spaces == 0) {
          vector<int> rgb = hexToRgb(line);
          r = rgb[0];
          g = rgb[1];
          b = rgb[2];
        }
        else {
          readColor = false;
          cout << "Skipping unreadable line: " << line << endl;
        }
        if (readColor) {
          Color newColor(r, g, b);
          bool dup = false;
          colors.push_back(newColor);
          // Checking for duplicates
          for (size_t index = 0; index + 1 < colors.size(); index++) {
            if (colors[index] == newColor) {
              dup = true;
            }
          }
          if (dup) {
            colors.pop_back();
            duplicates++;
          }
        }
      }
    }
  }
  return !colors.empty();
}

// Auxiliary function for inputColor designed to convert from hex
vector<int> hexToRgb(string hex) {
  int r = 0;
  int g = 0;
  int b = 0;

  r = stoi(hex.substr(0, 2), 0, 16);
  g = stoi(hex.substr(2, 2), 0, 16);
  b = stoi(hex.substr(4, 2), 0, 16);

  return {r, g, b};
}

// Calculates the differences
vector<int> absoluteDifference(array<int, 3> color1rgb, array<int, 3> color2rgb) {
  vector<int> difference;
  for (int i = 0; i < 3; i++) {
    if (color1rgb[i] > color2rgb[i]) {
      difference.push_back(color1rgb[i] - color2rgb[i]);
    }
    else {
      difference.push_back(color2rgb[i] - color1rgb[i]);
    }
  }
  return difference;
}