#pragma once
#include "enties/entiy.hpp"

#include <iostream>
#include <string>

namespace enties
{

struct Weapon
{
    std::string name;
    hp_t damage;
    int max_condtion;
    int current_condtion;
    float weight;
};
std::ostream &operator<<(std::ostream &output, Weapon weapon);

// These are all the basic weapons for the game. These are the weapons you will be able to pick from at the start of the
// game.
namespace basic_weapons
{
constexpr Weapon SWORD = {"sword", 12, 10, 10, 0.5f};
constexpr Weapon PISTOL = {"pistol", 6, 100, 100, 0.05f};
constexpr Weapon KNIFE = {"knife", 4, 5, 100, 0.01f};

} // namespace basic_weapons
class Player : public Entiy
{
  public:
    Player(std::string name, Weapon weapon);

    const std::string &get_name() const override
    {
        return name;
    };

    void attack(Entiy &other) override;

  protected:
    std::string name;
    Weapon weapon;

    hp_t get_damage() const override
    {
        return weapon.damage;
    }
    float can_hit_modifier() const override;
};
} // namespace enties
