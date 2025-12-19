#pragma once

#include <iostream>
#include <memory>
#include <string>

#include "npc.h"

namespace dungeon {

class NPCFactory {
public:
    static std::shared_ptr<NPC> CreateNPC(NpcType type, int x, int y, const std::string& name);
    
    static std::shared_ptr<NPC> CreateFromStream(std::istream& is);
};

} // namespace dungeon