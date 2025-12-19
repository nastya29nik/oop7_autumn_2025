#include <iostream>
#include <utility>
#include "squirrel.h"

namespace dungeon {

Squirrel::Squirrel(int x, int y, std::string name)
    : NPC(NpcType::Squirrel, x, y, std::move(name), 5, 5) {}

void Squirrel::Accept(NPCVisitor& visitor) {
    visitor.Visit(*this);
}

void Squirrel::Print() const {
    std::cout << "Squirrel: " << name << " at (" << x << ", " << y << ")" << std::endl;
}

} // namespace dungeon