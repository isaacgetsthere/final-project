#include "enties/entiy.hpp"
#include "game_functions.hpp"
#include <cstdlib>
#include <iostream>

namespace enties
{
Entiy::Entiy(hp_t hp) : hp(hp)
{
}
void Entiy::attack(Entiy &other)
{
    float hit_chance_roll = game::rand_float() - other.can_hit_modifier();

    if (hit_chance_roll < 0.5f)
    {
        std::cout << get_name() << " Failed to attack " << other.get_name() << std::endl;
        return;
    }

    other.hp -= get_damage();
    std::cout << get_name() << " attacked " << other.get_name() << " doing " << get_damage() << " damage." << std::endl;
}

float Entiy::can_hit_modifier() const
{
    return 0.0f;
}

} // namespace enties
