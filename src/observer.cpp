#include <iostream>
#include <mutex>
#include "npc.h"
#include "observer.h"

extern std::mutex m_cout;

namespace dungeon {

void TextObserver::Kill(const NPC& attacker, const NPC& defender) {
    std::lock_guard<std::mutex> lock(m_cout);
    std::cout << "Event: " << attacker.GetName() << " killed " << defender.GetName() << std::endl;
}

FileObserver::FileObserver() {
    file.open("log.txt");
}

FileObserver::~FileObserver() {
    if (file.is_open()) {
        file.close();
    }
}

void FileObserver::Kill(const NPC& attacker, const NPC& defender) {
    if (file.is_open()) {
        file << "Event: " << attacker.GetName() << " killed " << defender.GetName() << std::endl;
    }
}

} // namespace dungeon