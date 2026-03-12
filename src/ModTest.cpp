#include <ModManager.h>

int main() {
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
}