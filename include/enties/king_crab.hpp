#pragma once
#include "enties/entiy.hpp"

#include <string>

namespace enties
{

// The boss you meet on the island. Its shell makes it harder to land a hit on.
class KingCrab : public Entiy
{
  public:
    KingCrab();

    const std::string &get_name() const override;

  protected:
    hp_t get_damage() const override;
    float can_hit_modifier() const override;
};

} // namespace enties
