#ifndef COLOR_H
#define COLOR_H

#include <array>
#include <string>

// Private: and Public: are not code blocks but for formatting I'm treating them as such for consistency and legibility. 
class Color {
  private:
    int m_conflicts;
    int m_red;
    int m_green;
    int m_blue;
    std::string m_hex;

  public:
    Color();
    Color(int r, int g, int b);

    // Assigns the RGB Values
    void setRGB(int r, int g, int b);

    // Color Type & Hex handling
    std::array<int, 3> getRGB();
    std::string getHex();
    std::string toHex();

    // Conflict Tracking
    void addConflict();
    int getConflicts();
    void resetConflicts();

    // Checks if a new color is the same as another
    bool operator ==(Color other);
};

#endif