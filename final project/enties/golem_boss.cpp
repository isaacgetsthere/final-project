#include "enties/golem_boss.hpp"

namespace enties
{
constexpr hp_t GOLEM_BOSS_HP = 150;
constexpr hp_t GOLEM_BOSS_DAMAGE = 14;
// The rocky body of the golem makes it harder for the opponent to land a hit.
constexpr float GOLEM_BOSS_ROCK_MODIFIER = 0.2f;

GolemBoss::GolemBoss() : Entiy(GOLEM_BOSS_HP)
{
}

const std::string &GolemBoss::get_name() const
{
    static const std::string name = "Golem Boss";
    return name;
}

hp_t GolemBoss::get_damage() const
{
    return GOLEM_BOSS_DAMAGE;
}

float GolemBoss::can_hit_modifier() const
{
    return GOLEM_BOSS_ROCK_MODIFIER;
}

} // namespace enties
