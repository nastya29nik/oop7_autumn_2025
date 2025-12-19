#pragma once

#include <fstream>
#include <memory>

namespace dungeon {

class NPC;

class FightObserver {
public:
    virtual ~FightObserver() = default;

    virtual void Kill(const NPC& attacker, const NPC& defender) = 0;
};

class TextObserver : public FightObserver {
public:
    void Kill(const NPC& attacker, const NPC& defender) override;
};

class FileObserver : public FightObserver {
public:
    FileObserver();

    ~FileObserver();

    void Kill(const NPC& attacker, const NPC& defender) override;
    
private:
    std::ofstream file;
};

} // namespace dungeon