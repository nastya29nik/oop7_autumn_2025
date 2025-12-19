#include <cmath>
#include <iostream>
#include <utility>
#include <cstdlib>
#include <ctime>

#include "npc.h"

namespace dungeon {

NPC::NPC(NpcType t, int _x, int _y, std::string _name, int move_dist, int attack_dist)
    : name(std::move(_name)), type(t), x(_x), y(_y), alive(true), move_distance(move_dist), attack_distance(attack_dist) {}

void NPC::Attach(std::shared_ptr<FightObserver> observer) {
    observers.push_back(observer);
}

void NPC::Notify(const NPC& defender, bool win) {
    if (win) {
        for (auto& observer : observers) {
            observer->Kill(*this, defender);
        }
    }
}

bool NPC::IsClose(const NPC& other) const {
    return std::pow(x - other.x, 2) + std::pow(y - other.y, 2) <= std::pow(attack_distance, 2);
}

void NPC::Save(std::ostream& os) const {
    os << static_cast<int>(type) << " " << x << " " << y << " " << name << std::endl;
}

void NPC::Move(int max_x, int max_y) {
    int move_x = (std::rand() % (2 * move_distance + 1)) - move_distance;
    int move_y = (std::rand() % (2 * move_distance + 1)) - move_distance;
    x += move_x;
    y += move_y;
    if (x < 0) {
        x = 0;
    }
    if (x >= max_x) {
        x = max_x - 1;
    }
    if (y < 0) {
        y = 0;
    }
    if (y >= max_y) {
        y = max_y - 1;
    }
}

std::string NPC::GetName() const { return name; }

NpcType NPC::GetType() const { return type; }

int NPC::GetX() const { return x; }

int NPC::GetY() const { return y; }

bool NPC::IsAlive() const { return alive; }

void NPC::Die() { alive = false; }

} // namespace dungeon