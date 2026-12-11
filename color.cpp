#include "color.h"

using namespace std;

Color::Color() {
  m_conflicts = 0;
  m_red = 0;
  m_green = 0;
  m_blue = 0;
  m_hex = "000000";
}

// Construct
Color::Color(int r, int g, int b) {
  m_conflicts = 0;
  setRGB(r, g, b);
}
// Sets Color Values
void Color::setRGB(int r, int g, int b) {
  m_red = r;
  m_green = g;
  m_blue = b;
  m_hex = toHex();
}
// Retrieve Color Types
array<int, 3> Color::getRGB() {
  array<int, 3> RGB = {m_red,m_green,m_blue};
  return RGB;
}
string Color::getHex() {
  return m_hex;
}

// Converts rgb to hex
string Color::toHex() {
  string digits = "0123456789ABCDEF";
  string hex = "";
  hex += digits[m_red / 16];
  hex += digits[m_red % 16];
  hex += digits[m_green / 16];
  hex += digits[m_green % 16];
  hex += digits[m_blue / 16];
  hex += digits[m_blue % 16];
  return hex;
}

// Conflicts
void Color::addConflict() {
  m_conflicts++;
}

int Color::getConflicts() {
  return m_conflicts;
}

void Color::resetConflicts() {
  m_conflicts = 0;
}

bool Color::operator == (Color other) {
  return (m_red == other.m_red && m_green == other.m_green && m_blue == other.m_blue);
}
