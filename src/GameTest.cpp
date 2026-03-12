#include "gtest/gtest.h"
#include "GameStorage.h"
#include <filesystem>

using namespace std;

const string testFile = "./data/games.json";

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