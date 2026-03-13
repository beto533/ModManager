#include "gtest/gtest.h"
#include "GameStorage.h"
#include <filesystem>

using namespace std;

const string testFile = "data/games.json";

class GameStorageTest : public ::testing::Test {
    protected:
        void SetUp() override {
            filesystem::remove(testFile);
        }

        void TearDown() override {
            filesystem::remove(testFile);
        }
};

// START OF registerGame TESTS

TEST_F(GameStorageTest, RegisterGameWorks) {
    GameStorage storage(testFile);
    Game game{"Minecraft", "1.20"};
    storage.registerGame(game);

    EXPECT_TRUE(storage.gameExists("Minecraft"));
}

TEST_F(GameStorageTest, DuplicateRegisterGame) {
    GameStorage storage(testFile);
    Game game{"Minecraft", "1.20"};
    storage.registerGame(game);

    EXPECT_THROW(storage.registerGame(game), runtime_error);
}

TEST_F(GameStorageTest, DuplicateRegisterGameUPPERCASE) {
    GameStorage storage(testFile);
    Game game{"Minecraft", "1.20"};
    storage.registerGame(game);

    Game game2{"MINECRAFT", "1.20"};

    EXPECT_THROW(storage.registerGame(game2), runtime_error);
}

TEST_F(GameStorageTest, DuplicateRegisterGameLOWERCASE) {
    GameStorage storage(testFile);
    Game game{"Minecraft", "1.20"};
    storage.registerGame(game);

    Game game2{"minecraft", "1.20"};

    EXPECT_THROW(storage.registerGame(game2), runtime_error);
}

// END OF registerGame TESTS

// START OF removeGame TESTS

TEST_F(GameStorageTest, RemoveGameWorksExactName) {
    GameStorage storage(testFile);
    Game game{"Minecraft", "1.20"};
    storage.registerGame(game);

    storage.removeGame("Minecraft");
    EXPECT_FALSE(storage.gameExists("Minecraft"));
}

TEST_F(GameStorageTest, RemoveGameWorksLowercaseName) {
    GameStorage storage(testFile);
    Game game{"Minecraft", "1.20"};
    storage.registerGame(game);

    storage.removeGame("minecraft");
    EXPECT_FALSE(storage.gameExists("Minecraft"));
}

TEST_F(GameStorageTest, RemoveGameWorksUppercaseName) {
    GameStorage storage(testFile);
    Game game{"Minecraft", "1.20"};
    storage.registerGame(game);

    storage.removeGame("MINECRAFT");
    EXPECT_FALSE(storage.gameExists("Minecraft"));
}

TEST_F(GameStorageTest, RemoveGameNoGame) {
    GameStorage storage(testFile);
    EXPECT_THROW(storage.removeGame("Minecraft"), runtime_error);
}

// END OF removeGame TESTS

// START OF getGame TESTS

TEST_F(GameStorageTest, GetGameWorksSameName) {
    GameStorage storage(testFile);
    Game game{"Terraria", "1.4"};
    storage.registerGame(game);

    const Game& found = storage.getGame("Terraria");
    
    EXPECT_EQ(found.name, "Terraria");
    EXPECT_EQ(found.version, "1.4");
}

TEST_F(GameStorageTest, GetGameWorksLowercaseName) {
    GameStorage storage(testFile);
    Game game{"Terraria", "1.4"};
    storage.registerGame(game);

    const Game& found = storage.getGame("terraria");
    
    EXPECT_EQ(found.name, "Terraria");
    EXPECT_EQ(found.version, "1.4");
}

TEST_F(GameStorageTest, GetGameWorksUppercaseName) {
    GameStorage storage(testFile);
    Game game{"Terraria", "1.4"};
    storage.registerGame(game);

    const Game& found = storage.getGame("TeRRaRIA");
    
    EXPECT_EQ(found.name, "Terraria");
    EXPECT_EQ(found.version, "1.4");
}

TEST_F(GameStorageTest, GetGameNoGame) {
    GameStorage storage(testFile);

    EXPECT_THROW(storage.getGame("terraria"), runtime_error);
}

// END OF getGame TESTS

// START OF load/save TEST

TEST_F(GameStorageTest, loadAndSaveSameName) {
    {
        GameStorage storage(testFile);
        Game game{"Terraria", "1.4"};
        storage.registerGame(game);
    }
    
    GameStorage storage(testFile);
    EXPECT_TRUE(storage.gameExists("Terraria"));
}

TEST_F(GameStorageTest, loadAndSaveVariedCaseName) {
    {
        GameStorage storage(testFile);
        Game game{"Terraria", "1.4"};
        storage.registerGame(game);
    }
    
    GameStorage storage(testFile);
    EXPECT_TRUE(storage.gameExists("teRrAriA"));
}

// END OF load/save TEST
