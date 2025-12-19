#include "fight.h"
#include "knight.h"
#include "slave_trader.h"
#include "squirrel.h"

namespace dungeon {

FightVisitor::FightVisitor(const NPC& attacker)
    : attacker(attacker), victory(false) {}

bool FightVisitor::Victory() const {
    return victory;
}

void FightVisitor::Visit(Knight& knight) {
    victory = false;
}

void FightVisitor::Visit(SlaveTrader& slave_trader) {
    if (attacker.GetType() == NpcType::Knight) {
        victory = true;
    }
}

void FightVisitor::Visit(Squirrel& squirrel) {
    if (attacker.GetType() == NpcType::SlaveTrader || attacker.GetType() == NpcType::Squirrel) {
        victory = true;
    }
}

} // namespace dungeon