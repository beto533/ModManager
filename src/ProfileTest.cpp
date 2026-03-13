#include "gtest/gtest.h"
#include "Profile.h"
#include "ProfileManager.h"
#include <filesystem>

using namespace std;

class ProfileTest : public ::testing::Test {
    protected:
        string testDir = "data/profiles/";

        void SetUp() override {
            filesystem::create_directories(testDir);
        }

        void TearDown() override {
            filesystem::remove_all("data");
        }
};

// START OF constructor TESTS

TEST_F(ProfileTest, ProfileCreatesFile) {
    Game game{"Minecraft", "1.20"};
    Profile profile("TestProfile", game);

    string expectedFile = "data/profiles/Minecraft::TestProfile.json";

    EXPECT_TRUE(filesystem::exists(expectedFile));
}

// TEST_F(ProfileTest, ProfileUsesExistingFile) {
//     Game game{"Minecraft", "1.20"};

//     {
//         Profile profile("TestProfile", game);
//         Mod mod{"Optifine", "1.0", {"Forge"}};
//         profile.addMod(mod);
//     }
    
//     Profile profile("TestProfile", game);
//     vector<Mod> mods = profile.getMods();

//     EXPECT_EQ(mods.size(), 1);
//     EXPECT_EQ(mods[0].name, "Optifine");
// }

// END OF constructor TESTS

// START OF getName TEST

TEST_F(ProfileTest, getNameWorks) {
    Game game{"Skyrim", "1.0"};
    
    Profile profile("ProfileTest", game);
    Profile profile2("ProfileTest100", game);
    Profile profile3("Profile", game);
    Profile profile4("proFile", game);

    EXPECT_EQ(profile.getName(), "ProfileTest");
    EXPECT_EQ(profile2.getName(), "ProfileTest100");
    EXPECT_EQ(profile3.getName(), "Profile");
    EXPECT_EQ(profile4.getName(), "proFile");
}

// END OF getGame TEST

// START OF addMod TESTS

TEST_F(ProfileTest, addModToProfile) {
    Game game{"Minecraft", "1.20"};
    Profile profile("ProfileTest", game);
    Mod mod{"Optifine", "1.0", {"Forge"}};

    profile.addMod(mod);
    vector<Mod> mods = profile.getMods();

    EXPECT_EQ(mods.size(), 1);
    EXPECT_EQ(mods[0].name, "Optifine");
}

TEST_F(ProfileTest, addModToProfileMultiple) {
    Game game{"Minecraft", "1.20"};
    Profile profile("ProfileTest", game);
    Mod mod{"Optifine", "1.0", {"Forge"}};
    Mod mod2{"BetterTools", "2.0", {"Forge"}};

    profile.addMod(mod);
    profile.addMod(mod2);
    vector<Mod> mods = profile.getMods();

    EXPECT_EQ(mods.size(), 2);
    EXPECT_EQ(mods[0].name, "Optifine");
    EXPECT_EQ(mods[1].name, "BetterTools");
}

// END OF addMod TESTS

// START OF removeMod TESTS

TEST_F(ProfileTest, removeModRemovesFromProfile) {
    Game game{"Minecraft", "1.20"};
    Profile profile("ProfileTest", game);
    Mod mod{"Optifine", "1.0", {"Forge"}};

    profile.addMod(mod);
    profile.removeMod(mod);
    vector<Mod> mods = profile.getMods();

    EXPECT_EQ(mods.size(), 0);
}

TEST_F(ProfileTest, removeModNoMod) {
    Game game{"Minecraft", "1.20"};
    Profile profile("ProfileTest", game);
    Mod mod{"NA", "1.0", {}};

    profile.removeMod(mod);
    vector<Mod> mods = profile.getMods();

    EXPECT_EQ(mods.size(), 0);
}

TEST_F(ProfileTest, removeModRemovesOneFromMultiple) {
    Game game{"Minecraft", "1.20"};
    Profile profile("ProfileTest", game);
    Mod mod{"Optifine", "1.0", {"Forge"}};
    Mod mod2{"BetterTools", "2.0", {"Forge"}};

    profile.addMod(mod);
    profile.addMod(mod2);
    profile.removeMod(mod);
    vector<Mod> mods = profile.getMods();

    EXPECT_EQ(mods.size(), 1);
    EXPECT_EQ(mods[0].name, "BetterTools");
}

// END OF removeMod TESTS

// START OF getGameName TEST

TEST_F(ProfileTest, getGameNameWorks) {
    Game game{"Skyrim", "1.0"};
    Game game2{"Minecraft", "1.20"};
    Game game3{"Terraria", "1.4"};
    
    Profile profile("ProfileTest", game);
    Profile profile2("ProfileTest100", game2);
    Profile profile3("Profile", game3);

    EXPECT_EQ(profile.getGameName(), "Skyrim");
    EXPECT_EQ(profile2.getGameName(), "Minecraft");
    EXPECT_EQ(profile3.getGameName(), "Terraria");
}

// END OF getGameName TEST

/*

    START OF PROFILEMANAGER TESTS

*/

class ProfileManagerTest : public ::testing::Test {
    protected:
        string testDB = "test_userDB.json";
        string profilesDirectory = "data/profiles";

        void SetUp() override {
            filesystem::create_directories(profilesDirectory);

            ofstream file(testDB);
            file << R"({
                "games": {}
            })";
            file.close();
        }

        void TearDown() override {
            filesystem::remove(testDB);
            filesystem::remove_all("data");
        }
};

// START OF createProfile TESTS

TEST_F(ProfileManagerTest, CreateProfileAddsProfile) {
    ProfileManager manager(testDB);
    Game game{"Minecraft", "1.20"};

    Profile* p = manager.createProfile("ProfileTest", game);

    vector<Profile*> profiles = manager.listProfiles();

    EXPECT_EQ(profiles.size(), 1);
    EXPECT_EQ(profiles[0]->getName(), "ProfileTest");
}

TEST_F(ProfileManagerTest, CreateProfileAddsMultipleProfiles) {
    ProfileManager manager(testDB);
    Game game{"Minecraft", "1.20"};

    Profile* p = manager.createProfile("ProfileTest", game);
    Profile* p2 = manager.createProfile("TestProfile", game);

    vector<Profile*> profiles = manager.listProfiles();

    EXPECT_EQ(profiles.size(), 2);
    EXPECT_EQ(profiles[0]->getName(), "ProfileTest");
    EXPECT_EQ(profiles[1]->getName(), "TestProfile");
}

// END OF createProfile TESTS

// START OF listProfilesByGameName TESTS

TEST_F(ProfileManagerTest, ListProfilesByGameName) {
    ProfileManager manager(testDB);

    Game minecraft{"Minecraft", ""};
    Game skyrim{"Skyrim", ""};

    manager.createProfile("MCProfile", minecraft);
    manager.createProfile("SkyrimProfile", skyrim);

    vector<Profile*> minecraftProfiles = manager.listProfilesByGameName("Minecraft");

    EXPECT_EQ(minecraftProfiles.size(), 1);
    EXPECT_EQ(minecraftProfiles[0]->getName(), "MCProfile");
}

TEST_F(ProfileManagerTest, ListProfilesByGameNameMultipleProfiles) {
    ProfileManager manager(testDB);

    Game minecraft{"Minecraft", ""};
    Game skyrim{"Skyrim", ""};

    manager.createProfile("MCProfile", minecraft);
    manager.createProfile("MCProfile#2", minecraft);
    manager.createProfile("SkyrimProfile", skyrim);

    vector<Profile*> minecraftProfiles = manager.listProfilesByGameName("Minecraft");

    EXPECT_EQ(minecraftProfiles.size(), 2);
    EXPECT_EQ(minecraftProfiles[0]->getName(), "MCProfile");
    EXPECT_EQ(minecraftProfiles[1]->getName(), "MCProfile#2");
}

// END OF listProfilesByGameName TESTS

// START OF switchProfile TESTS

TEST_F(ProfileManagerTest, SwitchProfileChangesCurrentProfile) {
    ProfileManager manager(testDB);
    Game game{"Minecraft", "1.20"};

    Profile* p1 = manager.createProfile("Profile1", game);
    Profile* p2 = manager.createProfile("Profile2", game);

    manager.switchProfile(p2);

    manager.addMod({"Optifine","1.0",{"Forge"}});

    EXPECT_EQ(p2->getMods().size(), 1);
}

TEST_F(ProfileManagerTest, SwitchProfileMultipleMods) {
    ProfileManager manager(testDB);
    Game game{"Minecraft", "1.20"};

    Profile* p1 = manager.createProfile("Profile1", game);
    Profile* p2 = manager.createProfile("Profile2", game);

    manager.switchProfile(p2);

    manager.addMod({"Optifine","1.0",{"Forge"}});
    manager.addMod({"BetterTools","2.0",{"Forge"}});

    EXPECT_EQ(p2->getMods().size(), 2);
}

TEST_F(ProfileManagerTest, SwitchProfileNoMods) {
    ProfileManager manager(testDB);
    Game game{"Minecraft", "1.20"};

    Profile* p1 = manager.createProfile("Profile1", game);
    Profile* p2 = manager.createProfile("Profile2", game);

    manager.switchProfile(p2);

    EXPECT_EQ(p2->getMods().size(), 0);
}

// END OF switchProfile TESTS

// START OF deleteProfile TESTS

TEST_F(ProfileManagerTest, DeleteProfileRemovesFromList) {
    ProfileManager manager(testDB);
    Game game{"Minecraft", "1.20"};

    manager.createProfile("Profile1", game);
    manager.deleteProfile();

    vector<Profile*> profiles = manager.listProfiles();

    EXPECT_EQ(profiles.size(), 0);
}

TEST_F(ProfileManagerTest, DeleteProfileRemovesMultiple) {
    ProfileManager manager(testDB);
    Game game{"Minecraft", "1.20"};

    manager.createProfile("Profile1", game);
    manager.createProfile("Profile2", game);
    manager.createProfile("Profile3", game);
    manager.createProfile("Profile4", game);
    manager.deleteProfile();

    vector<Profile*> profiles = manager.listProfiles();

    EXPECT_EQ(profiles.size(), 3);
}

TEST_F(ProfileManagerTest, DeleteProfileCurrentProfileOnly) {
    ProfileManager manager(testDB);
    Game game{"Minecraft", "1.20"};

    Profile* p1 = manager.createProfile("Profile1", game);
    Profile* p2 = manager.createProfile("Profile2", game);
    Profile* p3 = manager.createProfile("Profile3", game);

    manager.switchProfile(p2);
    manager.deleteProfile();

    vector<Profile*> profiles = manager.listProfiles();

    EXPECT_EQ(profiles.size(), 2);
    EXPECT_EQ(profiles[1]->getName(), "Profile3");
}

TEST_F(ProfileManagerTest, DeleteProfileNoProfile) {
    ProfileManager manager(testDB);
    manager.deleteProfile();

    EXPECT_TRUE(manager.listProfiles().empty());
}

// END OF deleteProfile TESTS

// START OF add/remove TESTS

TEST_F(ProfileManagerTest, AddModThroughCurrentProfile) {
    ProfileManager manager(testDB);
    Game game{"Minecraft", "1.20"};

    manager.createProfile("Profile1", game);

    Mod mod{"Optifine","1.0",{"Forge"}};
    manager.addMod(mod);

    vector<Profile*> profiles = manager.listProfiles();

    EXPECT_EQ(profiles[0]->getMods().size(), 1);
}

TEST_F(ProfileManagerTest, RemoveModThroughCurrentProfile) {
    ProfileManager manager(testDB);
    Game game{"Minecraft", ""};

    manager.createProfile("Profile1", game);

    Mod mod{"Optifine","1.0",{"Forge"}};

    manager.addMod(mod);
    manager.removeMod(mod);

    EXPECT_EQ(manager.listProfiles()[0]->getMods().size(), 0);
}