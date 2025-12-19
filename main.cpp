#include <algorithm>
#include <atomic>
#include <chrono>
#include <random>
#include <shared_mutex>
#include <thread>
#include <vector>
#include <iostream>
#include <iomanip>

#include "factory.h"
#include "fight.h"
#include "npc.h"
#include "observer.h"
#include "queue.h"

using namespace dungeon;

const int WIDTH = 100;
const int HEIGHT = 100;
const int NPCS = 50;
const int TIME = 30;

std::vector<std::shared_ptr<NPC>> npcs;
std::shared_mutex m_npcs;
std::mutex m_cout;
std::atomic<bool> game_over(false);
Queue events; 

int Random() {
    static std::mt19937 gen(std::random_device{}());
    static std::uniform_int_distribution<> dis(1, 6);
    return dis(gen);
}

void PrintMap() {
    const int GRID_W = 20;
    const int GRID_H = 20;
    const float SCALE_X = (float)WIDTH / GRID_W;
    const float SCALE_Y = (float)HEIGHT / GRID_H;
    std::vector<std::string> grid(GRID_H, std::string(GRID_W, '.'));
    {
        std::shared_lock<std::shared_mutex> lock(m_npcs);

        for (const auto& npc : npcs) {
            if (npc->IsAlive()) {
                int gx = std::min((int)(npc->GetX() / SCALE_X), GRID_W - 1);
                int gy = std::min((int)(npc->GetY() / SCALE_Y), GRID_H - 1);

                char sym = '?';
                switch (npc->GetType()) {
                    case NpcType::Knight: sym = 'K'; break;
                    case NpcType::SlaveTrader: sym = 'T'; break;
                    case NpcType::Squirrel: sym = 'S'; break;
                    default: sym = '?';
                }
                grid[gy][gx] = sym;
            }
        }
    }
    std::lock_guard<std::mutex> lock(m_cout);
    std::cout << "\n--- MAP ---\n";
    for (const auto& row : grid) {
        std::cout << row << std::endl;
    }
    std::cout << "----------------\n";
}

void MovementThread() {
    while (!game_over) {
        {
            std::unique_lock<std::shared_mutex> lock(m_npcs);

            for (auto& npc : npcs) {
                if (npc->IsAlive()) {
                    npc->Move(WIDTH, HEIGHT);
                }
            }

            for (auto& attacker : npcs) {
                if (!attacker->IsAlive()) continue;

                for (auto& defender : npcs) {
                    if (attacker == defender) continue;
                    if (!defender->IsAlive()) continue;

                    if (attacker->IsClose(*defender)) {
                        FightVisitor v(*attacker);
                        defender->Accept(v);

                        if (v.Victory()) {
                            events.Push({attacker, defender});
                        }
                    }
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}

void FightThread() {
    while (!game_over) {
        Event event;
        if (events.Pop(event, game_over)) {
            if (!event.at->IsAlive() || !event.def->IsAlive()) {
                continue;
            }
            int attack_score = Random();
            int defense_score = Random();
            {
                std::lock_guard<std::mutex> lock(m_cout);
                std::cout << "Fight: " << event.at->GetName() 
                          << " (" << attack_score << ") vs " 
                          << event.def->GetName() 
                          << " (" << defense_score << ")" << std::endl;
            }
            if (attack_score > defense_score) {
                event.def->Die();
                event.at->Notify(*event.def, true);
            }
        }
    }
}

int main() {
    std::srand(std::time(nullptr));
    auto textObserver = std::make_shared<TextObserver>();
    auto fileObserver = std::make_shared<FileObserver>();
    std::cout << "Generating " << NPCS << " NPCs" << std::endl;
    for (int i = 0; i < NPCS; ++i) {
        int type_id = std::rand() % 3 + 1;
        int x = std::rand() % WIDTH;
        int y = std::rand() % HEIGHT;
        std::string name = "NPC_" + std::to_string(i);
        auto npc = NPCFactory::CreateNPC(static_cast<NpcType>(type_id), x, y, name);
        if (npc) {
            npc->Attach(textObserver);
            npc->Attach(fileObserver);
            npcs.push_back(npc);
        }
    }
    std::thread move_th(MovementThread);
    std::thread fight_th(FightThread);
    auto start_time = std::chrono::steady_clock::now();
    while (!game_over) {
        PrintMap();
        std::this_thread::sleep_for(std::chrono::seconds(1));
        auto current_time = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(current_time - start_time).count();
        if (elapsed >= TIME) {
            game_over = true;
            events.WakeUp();
        }
    }

    if (move_th.joinable()) move_th.join();
    if (fight_th.joinable()) fight_th.join();
    std::cout << "\nSURVIVORS\n";
    for (const auto& npc : npcs) {
        if (npc->IsAlive()) {
            npc->Print();
        }
    }

    return 0;
}