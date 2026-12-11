# Color Conversion and Color-Blindness Compatibility Check

## Description

**version 3.0**

The program has been updated to use a class to describe characteristics of every color individually. This assists in flexible color palette sizes. Due to the added flexibility using a vector of objects grants only one file is now inputted containing all colors within it. The file input accepts both 6-digit Hex and sRGB in the same document. Some minor input verification is present but users should still make sure their files match the format of the provided examples.

The program displays initial results and reruns with the most incompatible color removed. This is done to provide users an idea of if it was a singular color in their color space causing issues.


**version 2.0**

The program has been updated to utilize functions rather than nested if and switch statements. This will help future scalability of the program. Additionally the program has been moved towards using files as inputs rather than user command line cin statements.


**version 1.0**

The program takes hex or rgb values and calculates colorblind distinguishable between two colors for red-green, green-red, and blue-yellow sever colorblindness.


## Developer

Ethan R. Burgess

## Example

To run the program, give the following commands:

```
g++ --std=c++11 *.cpp -o cvp
./cvp
```

Here is an example of the program running:

```
Hello, please specify the color blindness sensitivity percentage setting.
For more information enter 2
2
This setting sets a percentage threshold for Red, Green, and Blue that will flag a poor visibility warning.
Please enter a percent as a decimal, we recommend a minimum of 0.07.
.07
Color sensitivity set to 7%
What color blindness type are we testing for?
 1 - Red-Green or Green-Red
 2 - Blue-Yellow
1
Now we'll read the colors from a file, a mix of RGB and hex is allowed.
Please ensure all colors are on their own line, RGB is in the RRR GGG BBB format, and hex is in the format of #abcdef or abcdef.
Input the file name for your color list
medium.txt
4 unique colors read
1 duplicate colors filtered out.
In order to test compatibility for Red-Green color-blindness we will only examine the Blue Axis:
Not Compatible: FF0000 and 00FF00
Not Compatible: FF0000 and FFFF00
Not Compatible: 00FF00 and FFFF00
Color RGB: 255 0 0
 |-> Hex: FF0000
 |-> Incompatibilities: 2
Color RGB: 0 255 0
 |-> Hex: 00FF00
 |-> Incompatibilities: 2
Color RGB: 0 0 255
 |-> Hex: 0000FF
 |-> Incompatibilities: 0
Color RGB: 255 255 0
 |-> Hex: FFFF00
 |-> Incompatibilities: 2
Most incompatible color: 
Color RGB: 255 0 0
 |-> Hex: FF0000
 |-> Incompatibilities: 2
Rerunning the check without it: 
Not Compatible: 00FF00 and FFFF00
Color RGB: 0 255 0
 |-> Hex: 00FF00
 |-> Incompatibilities: 1
Color RGB: 0 0 255
 |-> Hex: 0000FF
 |-> Incompatibilities: 0
Color RGB: 255 255 0
 |-> Hex: FFFF00
 |-> Incompatibilities: 1
```
