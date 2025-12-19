#include <iostream>
#include <utility>
#include "slave_trader.h"

namespace dungeon {

SlaveTrader::SlaveTrader(int x, int y, std::string name)
    : NPC(NpcType::SlaveTrader, x, y, std::move(name), 10, 10) {}

void SlaveTrader::Accept(NPCVisitor& visitor) {
    visitor.Visit(*this);
}

void SlaveTrader::Print() const {
    std::cout << "SlaveTrader: " << name << " at (" << x << ", " << y << ")" << std::endl;
}

} // namespace dungeon