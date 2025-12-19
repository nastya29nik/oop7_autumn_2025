#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <memory>
#include <atomic>

#include "npc.h"

namespace dungeon {

struct Event {
    std::shared_ptr<NPC> at;
    std::shared_ptr<NPC> def;
};

class Queue {
private:
    std::queue<Event> q;
    std::mutex m_q;
    std::condition_variable cv_q;

public:
    void Push(const Event& event);

    bool Pop(Event& event, const std::atomic<bool>& is_game_over);

    void WakeUp();
};

} // namespace dungeon