#include "enties/player.hpp"
#include "enties/entiy.hpp"
#include "game_functions.hpp"
namespace enties
{
constexpr hp_t DEFAULT_PLAYER_STARTING_HP = 100;
constexpr hp_t LOW_HEALTH = DEFAULT_PLAYER_STARTING_HP / 4;
constexpr float GRANTED_HIT_CHACNCE = -1.0f;

Player::Player(std::string name, Weapon weapon) : name(name), weapon(weapon), Entiy(100)
{
}

void Player::attack(Entiy &other)
{
    if (weapon.current_condtion < 0)
    {
        std::cout << "As you prepare to attack you relaize your " << weapon.name << " is broken and can not attack."
                  << std::endl;
        return;
    }
    Entiy::attack(other);

    float weapon_degrade_chance = game::rand_float();
    if (weapon_degrade_chance < 0.5f)
    {
        return;
    }

    std::cout << "Your " << weapon.name << " was damaged when you attacked" << std::endl;
}

float Player::can_hit_modifier() const
{
    if (get_hp() <= LOW_HEALTH)
    {
        std::cout << "You are too weak to dodge incoming attacks" << std::endl;
        return GRANTED_HIT_CHACNCE;
    }

    // the weight of the weapon is the added weight that slows you down.
    return -1 * weapon.weight;
}

} // namespace enties
