#pragma once
#include "npc.h"

namespace dungeon {

class SlaveTrader : public NPC {
public:
    SlaveTrader(int x, int y, std::string name);

    void Accept(NPCVisitor& visitor) override;

    void Print() const override;
};

} // namespace dungeon