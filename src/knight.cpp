#include <iostream>
#include <utility>

#include "knight.h"

namespace dungeon {

Knight::Knight(int x, int y, std::string name)
    : NPC(NpcType::Knight, x, y, std::move(name), 30, 10) {}

void Knight::Accept(NPCVisitor& visitor) {
    visitor.Visit(*this);
}

void Knight::Print() const {
    std::cout << "Knight: " << name << " at (" << x << ", " << y << ")" << std::endl;
}

} // namespace dungeon