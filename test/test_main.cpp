// test_main.cpp
// Simple test runner - runs all tests and reports results

#include <iostream>

using namespace std;

// Forward declarations - tests defined in other files
void testContractorManager();
void testTaskManager();
void testProjectManager();

int main() {
    int testsRun = 0;
    int testsFailed = 0;

    cout << "\n========================================\n";
    cout << "   HOME RENOVATION SYSTEM - TESTS\n";
    cout << "========================================\n\n";

    try {
        cout << "Running Contractor Manager Tests...\n";
        testContractorManager();
        testsRun++;
    } catch (const char* error) {
        cout << "FAILED: " << error << "\n";
        testsFailed++;
    }

    try {
        cout << "\nRunning Task Manager Tests...\n";
        testTaskManager();
        testsRun++;
    } catch (const char* error) {
        cout << "FAILED: " << error << "\n";
        testsFailed++;
    }

    try {
        cout << "\nRunning Project Manager Tests...\n";
        testProjectManager();
        testsRun++;
    } catch (const char* error) {
        cout << "FAILED: " << error << "\n";
        testsFailed++;
    }

    cout << "\n========================================\n";
    cout << "Test Results: " << (testsRun - testsFailed) << "/" << testsRun << " passed\n";
    cout << "========================================\n\n";

    return testsFailed > 0 ? 1 : 0;
}
