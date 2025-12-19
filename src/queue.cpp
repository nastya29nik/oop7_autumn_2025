#include "queue.h"

namespace dungeon {

void Queue::Push(const Event& event) {
    std::lock_guard<std::mutex> lock(m_q);
    q.push(event);
    cv_q.notify_one();
}

bool Queue::Pop(Event& event, const std::atomic<bool>& is_game_over) {
    std::unique_lock<std::mutex> lock(m_q);
    cv_q.wait(lock, [this, &is_game_over]() { 
        return !q.empty() || is_game_over; 
    });
    if (q.empty()) {
        return false;
    }
    event = q.front();
    q.pop();
    return true;
}

void Queue::WakeUp() {
    cv_q.notify_all();
}

} // namespace dungeon