#include "gtest/gtest.h"
#include "ModManager.h"

using namespace std;

/*int main() {
    cout << "Running ModManager tests..." << endl;

    ModManager manager("data/GlobalDB.json");
    manager.changeGame("TestGame");

    json initialDB = manager.getGlobalDB();
    initialDB["TestGame"] = json::array();
    manager.saveGlobalDB(initialDB);

    // Test 1: Add a new valid mod
    Mod mod1({"Test Mod", "1.0.0", {"Dependency1", "Dependency2"}});

    try {
        manager.addMod(mod1);
        cout << "Test 1 Passed: Added Test Mod successfully" << endl;
    }
    
    catch (const exception& e) {
        cout << "Test 1 Failed: " << e.what() << endl;
    }

    // Test 2: Add the same mod again (should fail)
    try {
        manager.addMod(mod1);
        cout << "Test 2 Failed: Duplicate mod added!" << endl;
    }
    
    catch (const exception& e) {
        cout << "Test 2 Passed: " << e.what() << endl;
    }

    // Test 3: Add another mod
    Mod mod2({"New Mod", "1.1.0", {"Dependency3"}});

    try {
        manager.addMod(mod2);
        cout << "Test 3 Passed: Added New Mod successfully" << endl;
    }
    
    catch (const exception& e) {
        cout << "Test 3 Failed: " << e.what() << endl;
    }

    // Test 4: List mods
    cout << "\nListing all mods after addition:" << endl;
    manager.listMods();

    // Test 5: Remove a mod
    try {
        manager.removeMod(mod1);
        cout << "Test 5 Passed: Removed Test Mod successfully" << endl;
    }
    
    catch (const exception& e) {
        cout << "Test 5 Failed: " << e.what() << endl;
    }

    // Test 6: Remove a non-existent mod (should fail)
    try {
        manager.removeMod(mod1);
        cout << "Test 6 Failed: Removed a non-existent mod!" << endl;
    }
    
    catch (const exception& e) {
        cout << "Test 6 Passed: " << e.what() << endl;
    }

    // Test 7: List mods after removal
    cout << "\nListing all mods after removal:" << endl;
    manager.listMods();

    // Test 8: Add an invalid mod (empty version, should throw)
    try {
        Mod invalidMod({"Invalid Mod", "", {}});
        manager.addMod(invalidMod);
        cout << "Test 8 Failed: Added invalid mod!" << endl;
    }
    
    catch (const exception& e) {
        cout << "Test 8 Passed: " << e.what() << endl;
    }

    return 0;
}*/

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