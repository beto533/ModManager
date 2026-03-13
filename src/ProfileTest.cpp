#include "gtest/gtest.h"
#include "Profile.h"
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