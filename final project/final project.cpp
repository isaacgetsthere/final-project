#include "game_functions.hpp"
#include <cstdlib>
#include <string>

int main()
{
    game::clear_screen();
    const std::string weapon = game::choose_weapon();
    game::show_weapon_choice(weapon);
    game::choose_area(weapon);

    return 0;
}
