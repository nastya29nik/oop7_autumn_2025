#pragma once

#include "npc.h"
#include "visitor.h"

namespace dungeon {

class Knight;
class SlaveTrader;
class Squirrel;

class FightVisitor : public NPCVisitor {
public:
    FightVisitor(const NPC& attacker);

    bool Victory() const;

    void Visit(Knight& knight) override;

    void Visit(SlaveTrader& slave_trader) override;
    
    void Visit(Squirrel& squirrel) override;

private:
    const NPC& attacker;
    bool victory;
};

} // namespace dungeon