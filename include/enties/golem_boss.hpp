#pragma once
#include "enties/entiy.hpp"

#include <string>

namespace enties
{

// The boss guarding the abandoned mines. Slow, tanky and hits hard.
class GolemBoss : public Entiy
{
  public:
    GolemBoss();

    const std::string &get_name() const override;

  protected:
    hp_t get_damage() const override;
    float can_hit_modifier() const override;
};

} // namespace enties
