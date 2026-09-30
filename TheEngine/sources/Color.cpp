#include "Color.h"
homer::Color::Color(uchar red, uchar green, uchar blue, uchar alpha) :
	red(red),
	green(green),
	blue(blue),
	alpha(alpha) {
}

const homer::Color& homer::Color::Black = homer::Color(0, 0, 0);
const homer::Color& homer::Color::White = homer::Color(255, 255, 255);
const homer::Color& homer::Color::Red = homer::Color(255, 0, 0);
const homer::Color& homer::Color::Green = homer::Color(0, 255, 0);
const homer::Color& homer::Color::Blue = homer::Color(0, 0, 255);