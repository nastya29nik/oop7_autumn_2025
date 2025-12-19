#include <gtest/gtest.h>
#include <memory>
#include <atomic>
#include <thread>

#include "factory.h"
#include "fight.h"
#include "knight.h"
#include "slave_trader.h"
#include "squirrel.h"
#include "npc.h"
#include "queue.h" 

using namespace dungeon;

TEST(FactoryTest, CreateNPCs) {
    auto k = NPCFactory::CreateNPC(NpcType::Knight, 10, 10, "Arthur");
    ASSERT_NE(k, nullptr);
    EXPECT_EQ(k->GetType(), NpcType::Knight);

    auto s = NPCFactory::CreateNPC(NpcType::SlaveTrader, 20, 20, "Trader");
    ASSERT_NE(s, nullptr);
    EXPECT_EQ(s->GetType(), NpcType::SlaveTrader);

    auto sq = NPCFactory::CreateNPC(NpcType::Squirrel, 30, 30, "Chip");
    ASSERT_NE(sq, nullptr);
    EXPECT_EQ(sq->GetType(), NpcType::Squirrel);
}

TEST(FightTest, KnightVsSlaveTrader) {
    Knight k(0, 0, "Lancelot");
    SlaveTrader s(5, 5, "Bandit");
    FightVisitor v(k);
    s.Accept(v);
    EXPECT_TRUE(v.Victory());
}

TEST(FightTest, SlaveTraderVsKnight) {
    SlaveTrader s(0, 0, "Bandit");
    Knight k(5, 5, "Lancelot");
    FightVisitor v(s);
    k.Accept(v);
    EXPECT_FALSE(v.Victory());
}

TEST(FightTest, SlaveTraderVsSquirrel) {
    SlaveTrader s(0, 0, "Bandit");
    Squirrel sq(3, 3, "Dale");
    FightVisitor v(s);
    sq.Accept(v);
    EXPECT_TRUE(v.Victory());
}

TEST(FightTest, SquirrelVsSlaveTrader) {
    Squirrel sq(0, 0, "Dale");
    SlaveTrader s(3, 3, "Bandit");
    FightVisitor v(sq);
    s.Accept(v);
    EXPECT_FALSE(v.Victory());
}

TEST(FightTest, SquirrelVsSquirrel) {
    Squirrel sq1(0, 0, "Chip");
    Squirrel sq2(1, 1, "Dale");
    FightVisitor v(sq1);
    sq2.Accept(v);
    EXPECT_TRUE(v.Victory());
}

TEST(DistanceTest, IsClose) {
    Knight k(0, 0, "K");
    
    SlaveTrader s_close(10, 0, "S1"); 
    SlaveTrader s_far(11, 0, "S2");

    EXPECT_TRUE(k.IsClose(s_close)); 
    EXPECT_FALSE(k.IsClose(s_far));
}

TEST(QueueTest, PushAndPop) {
    Queue q;
    std::atomic<bool> stop{false};
    
    auto k = std::make_shared<Knight>(0, 0, "K");
    auto s = std::make_shared<SlaveTrader>(0, 0, "S");
    
    q.Push({k, s});
    
    Event e;
    bool result = q.Pop(e, stop);
    
    EXPECT_TRUE(result);
    EXPECT_EQ(e.at, k);
    EXPECT_EQ(e.def, s);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}