#include "enties/king_crab.hpp"

namespace enties
{
constexpr hp_t KING_CRAB_HP = 60;
constexpr hp_t KING_CRAB_DAMAGE = 8;
// The shell of the crab makes it harder for the opponent to land a hit.
constexpr float KING_CRAB_SHELL_MODIFIER = 0.15f;

KingCrab::KingCrab() : Entiy(KING_CRAB_HP)
{
}

const std::string &KingCrab::get_name() const
{
    static const std::string name = "King Crab";
    return name;
}

hp_t KingCrab::get_damage() const
{
    return KING_CRAB_DAMAGE;
}

float KingCrab::can_hit_modifier() const
{
    return KING_CRAB_SHELL_MODIFIER;
}

} // namespace enties
