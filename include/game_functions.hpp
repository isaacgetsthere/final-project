#pragma once

#include <string>

namespace game
{

void clear_screen();

float rand_float();

// Prints text one character at a time for a typewriter effect.
void print_typed(const std::string &text);

// Shows the weapon menu and returns the weapon the player picked.
std::string choose_weapon();

// Prints the flavour text for the weapon the player picked.
void show_weapon_choice(const std::string &weapon);

// Shows the area menu and sends the player to the area they picked.
void choose_area(const std::string &weapon);

// The individual areas.
void abandoned_mines();
void the_island();
void creeky_cave();
void nothing_area(const std::string &weapon);

} // namespace game
