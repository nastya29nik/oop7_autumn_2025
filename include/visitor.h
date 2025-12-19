#pragma once

namespace dungeon {

class Knight;
class SlaveTrader;
class Squirrel;

class NPCVisitor {
public:
    virtual ~NPCVisitor() = default;

    virtual void Visit(Knight& knight) = 0;

    virtual void Visit(SlaveTrader& slave_trader) = 0;
    
    virtual void Visit(Squirrel& squirrel) = 0;
};

} // namespace dungeon