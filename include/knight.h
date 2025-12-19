#pragma once
#include "npc.h"

namespace dungeon {

class Knight : public NPC {
public:
    Knight(int x, int y, std::string name);

    void Accept(NPCVisitor& visitor) override;

    void Print() const override;
};

} // namespace dungeon