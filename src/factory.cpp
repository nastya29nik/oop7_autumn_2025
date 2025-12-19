#include "factory.h"
#include "exception.h"
#include "knight.h"
#include "slave_trader.h"
#include "squirrel.h"

namespace dungeon {

std::shared_ptr<NPC> NPCFactory::CreateNPC(NpcType type, int x, int y, const std::string& name) {
    switch (type) {
        case NpcType::Knight: return std::make_shared<Knight>(x, y, name);
        case NpcType::SlaveTrader: return std::make_shared<SlaveTrader>(x, y, name);
        case NpcType::Squirrel: return std::make_shared<Squirrel>(x, y, name);
        case NpcType::Unknown: break;
    }
    throw exept::DungeonExcept("Unknown NPC type");
}

std::shared_ptr<NPC> NPCFactory::CreateFromStream(std::istream& is) {
    int type_int;
    int x, y;
    std::string name;
    if (is >> type_int >> x >> y >> name) {
        return CreateNPC(static_cast<NpcType>(type_int), x, y, name);
    }
    return nullptr;
}

} // namespace dungeon