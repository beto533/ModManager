#include "gtest/gtest.h"
#include "ModManager.h"

using namespace std;

const string testFile = "data/test_mods.json";

class ModManagerTest : public ::testing::Test {
    protected:
        void SetUp() override {
            filesystem::remove(testFile);
        }

        void TearDown() override {
            filesystem::remove(testFile);
        }
};

// START OF constructor TEST

TEST_F(ModManagerTest, ConstructorCreatesDBFile) {
    ModManager manager(testFile);

    EXPECT_TRUE(filesystem::exists(testFile));
}

// END OF constructor TEST

// START OF getGlobalDB TESTS

TEST_F(ModManagerTest, getGlobalDBReturnsEmptyFirst) {
    ModManager manager(testFile);

    json database = manager.getGlobalDB();

    EXPECT_TRUE(database.empty());
}

// END OF getGlobalDB TESTS

// START OF addMod TESTS

TEST_F(ModManagerTest, addModSuccess) {
    ModManager manager(testFile);
    manager.changeGame("Minecraft");

    Mod mod{"Optifine", "1.0", {"Dependency 1"}};

    manager.addMod(mod);

    json database = manager.getGlobalDB();

    EXPECT_TRUE(database.contains("Minecraft"));
    EXPECT_EQ(database["Minecraft"].size(), 1);
}

TEST_F(ModManagerTest, addModFailModStruct) {
    ModManager manager(testFile);
    manager.changeGame("Minecraft");

    Mod mod{"Optifine", "1.0", {}};
    EXPECT_THROW(manager.addMod(mod), runtime_error);
}

TEST_F(ModManagerTest, addModDuplicateFail) {
    ModManager manager(testFile);
    manager.changeGame("Minecraft");

    Mod mod{"Optifine", "1.0", {"Dependency 1"}};

    manager.addMod(mod);

    Mod mod2{"Optifine", "1.0", {"Dependency 1"}};

    EXPECT_THROW(manager.addMod(mod2), runtime_error);
}

// END OF addMod TESTS

// START OF listMods TESTS

TEST_F(ModManagerTest, listModsReturnsEmpty) {
    ModManager manager(testFile);
    manager.changeGame("Minecraft");

    vector<Mod> mods = manager.listMods();

    EXPECT_TRUE(mods.empty());
}

TEST_F(ModManagerTest, listModsReturnsOneMod) {
    ModManager manager(testFile);
    manager.changeGame("Minecraft");

    Mod mod{"Optifine", "1.0", {"Depedency 1"}};
    manager.addMod(mod);

    vector<Mod> mods = manager.listMods();

    EXPECT_EQ(mods.size(), 1);
    EXPECT_EQ(mods[0].name, "Optifine");
}

TEST_F(ModManagerTest, listModsReturnsMultipleMods) {
    ModManager manager(testFile);
    manager.changeGame("Minecraft");

    Mod mod{"Optifine", "1.0", {"Depedency 1"}};
    manager.addMod(mod);

    Mod mod2{"BetterTools", "1.0", {"n/a"}};
    manager.addMod(mod2);

    vector<Mod> mods = manager.listMods();

    EXPECT_EQ(mods.size(), 2);
    EXPECT_EQ(mods[0].name, "Optifine");
    EXPECT_EQ(mods[1].name, "BetterTools");
}

// END OF listMods TESTS

// START OF removeMod TESTS

TEST_F(ModManagerTest, removeModSuccess) {
    ModManager manager(testFile);
    manager.changeGame("Minecraft");

    Mod mod{"Optifine", "1.0", {"Dependency 1"}};

    manager.addMod(mod);
    manager.removeMod(mod);

    vector<Mod> mods = manager.listMods();

    EXPECT_EQ(mods.size(), 0);
}

TEST_F(ModManagerTest, removeModFailModStruct) {
    ModManager manager(testFile);
    manager.changeGame("Minecraft");

    Mod mod{"Optifine", "1.0", {}};
    EXPECT_THROW(manager.removeMod(mod), runtime_error);
}

TEST_F(ModManagerTest, removeModNoGame) {
    ModManager manager(testFile);
    manager.changeGame("Minecraft");

    Mod mod{"Optifine", "1.0", {"Dependency 1"}};

    EXPECT_THROW(manager.removeMod(mod), runtime_error);
}

// END OF removeMod TESTS

// START OF changeGame TESTS

TEST_F(ModManagerTest, changeGameCreatesSeparateModLists) {
    ModManager manager(testFile);

    manager.changeGame("Minecraft");
    Mod mod{"Optifine", "1.0", {"Dependency 1"}};

    manager.addMod(mod);

    vector<Mod> minecraftMods = manager.listMods();

    manager.changeGame("Terraria");

    vector<Mod> terrariaMods = manager.listMods();

    EXPECT_EQ(minecraftMods.size(), 1);
    EXPECT_EQ(terrariaMods.size(), 0);
}

TEST_F(ModManagerTest, databaseFilePersists) {
    {
        ModManager manager(testFile);
        manager.changeGame("Minecraft");

        Mod mod{"Optifine", "1.0", {"Dependency 1"}};
        manager.addMod(mod);
    }
    
    ModManager manager(testFile);
    manager.changeGame("Minecraft");
    vector<Mod> mods = manager.listMods();

    EXPECT_EQ(mods.size(), 1);
    EXPECT_EQ(mods[0].name, "Optifine");
}

// END OF changeGame TESTS