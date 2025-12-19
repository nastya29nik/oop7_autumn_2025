#pragma once
#include "npc.h"

namespace dungeon {

class Squirrel : public NPC {
public:
    Squirrel(int x, int y, std::string name);

    void Accept(NPCVisitor& visitor) override;

    void Print() const override;
};

} // namespace dungeon