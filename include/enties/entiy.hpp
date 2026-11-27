#pragma once

#include <string>
namespace enties
{

using hp_t = unsigned int;
class Entiy
{

  public:
    virtual void attack(Entiy &other);
    inline hp_t get_hp() const
    {
        return hp;
    }
    inline void set_hp(hp_t new_hp)
    {
        hp = new_hp;
    }
    virtual const std::string &get_name() const = 0;

  protected:
    /**@brief returns a moddifier for the hit chance of the opponent.
     */
    virtual float can_hit_modifier() const;
    virtual hp_t get_damage() const = 0;
    Entiy(hp_t hp);

  private:
    hp_t hp;
};

} // namespace enties
