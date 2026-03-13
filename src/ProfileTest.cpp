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

// START OF constructor TEST

TEST_F(ProfileTest, ProfileCreatesFile) {
    Game game{"Minecraft", "1.20"};
    Profile profile("TestProfile", game);

    string expectedFile = "data/profiles/Minecraft::TestProfile.json";

    EXPECT_TRUE(filesystem::exists(expectedFile));
}

// END OF constructor TEST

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