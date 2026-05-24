/* utility functions */
#pragma once

#include <SFML/Graphics.hpp>

/* Colour type — backed by sf::Color for SFML rendering */
using colour_t = sf::Color;

/* Convenience wrapper: existing call sites rgb(r,g,b) keep compiling unchanged.
   Values are already in the 0–255 range that sf::Color expects, so no
   RGB565 bit-packing is performed. */
inline sf::Color rgb(sf::Uint8 r, sf::Uint8 g, sf::Uint8 b)
{
    return sf::Color(r, g, b);
}

/* Named colour constants.
   C++17 inline variables — a single definition is shared across all
   translation units that include this header. */
inline const sf::Color WHITE  = sf::Color::White;
inline const sf::Color BLACK  = sf::Color::Black;
inline const sf::Color RED    = sf::Color::Red;
inline const sf::Color GREEN  = sf::Color::Green;
inline const sf::Color BLUE   = sf::Color::Blue;
inline const sf::Color YELLOW = sf::Color::Yellow;

/* some numerical helper functions */
float norm(float value, float min, float max);
float lerp(float min, float max, float value);
float map(float value, float lower, float upper, float min, float max);

int randrange(int from, int to);

float dist(coordinate_t p1, coordinate_t p2);

extern const float pi;
float radians(float degrees);
