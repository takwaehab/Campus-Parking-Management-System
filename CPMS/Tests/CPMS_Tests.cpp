
#include <iostream>
#include <memory>
#include <string>

#include "Controllers/UserController.h"
#include "Controllers/VehicleController.h"

#include "Models/User.h"
#include "Models/Student.h"
#include "Models/UniversityMember.h"
#include "Models/Vehicle.h"

int passedTests = 0;
int failedTests = 0;

// Counts and displays automated test results.
void check(bool condition, const std::string& testName)
{
    if (condition)
    {
        std::cout << "[PASS] " << testName << '\n';
        ++passedTests;
    }
    else
    {
        std::cout << "[FAIL] " << testName << '\n';
        ++failedTests;
    }
}

// Creates a test student with unique information.
std::unique_ptr<User> createTestStudent(
    const std::string& id,
    const std::string& email)
{
    return std::make_unique<Student>(
        id,
        "Test Student",
        email,
        "01000000000",
        "test123",
        "CU001",
        "Computing",
        "Cybersecurity",
        2
    );
}

// ============================================================
// USER CONTROLLER TESTS
// ============================================================

void testUserController()
{
    std::cout << "\n========== USER CONTROLLER TESTS ==========\n";

    UserController users;

    // Create a student and keep a pointer for authentication tests.
    auto student = createTestStudent("S001", "s001@test.com");
    Student* studentPtr = dynamic_cast<Student*>(student.get());

    bool added = users.addUser(std::move(student));

    check(added, "Register a new student");

    check(studentPtr != nullptr, "Retrieve the registered student");

    // Test finding users.
    User* foundUser = users.findUserById("S001");

    check(foundUser != nullptr, "Find an existing user");

    check(
        users.findUserById("S999") == nullptr,
        "Search for a nonexistent user"
    );

    // Test duplicate user IDs.
    bool duplicateAdded = users.addUser(
        createTestStudent("S001", "another@test.com")
    );

    check(!duplicateAdded, "Reject duplicate user ID");

    // Test successful authentication.
    check(
        users.authenticate("s001@test.com", "test123") == studentPtr,
        "Authenticate with correct email and password"
    );

    // Test incorrect password.
    check(
        users.authenticate("s001@test.com", "wrong") == nullptr,
        "Reject incorrect password"
    );

    // Test user role.
    check(
        studentPtr != nullptr && studentPtr->getRole() == "Student",
        "Identify the student's role"
    );

    // Test user deactivation.
    bool deactivated = users.deactivateUser("S001");

    foundUser = users.findUserById("S001");

    check(
        deactivated && foundUser != nullptr &&
        !foundUser->getIsActive(),
        "Deactivate an existing user"
    );

    // A deactivated user must not be able to log in.
    check(
        users.authenticate("s001@test.com", "test123") == nullptr,
        "Prevent a deactivated user from authenticating"
    );

    // Test reactivation.
    bool activated = users.activateUser("S001");

    foundUser = users.findUserById("S001");

    check(
        activated && foundUser != nullptr &&
        foundUser->getIsActive(),
        "Activate an inactive user"
    );

    // Test activation of a nonexistent user.
    check(
        !users.activateUser("S999"),
        "Reject activation of a nonexistent user"
    );

    // Test user removal.
    bool removed = users.removeUser("S001");

    check(
        removed && users.findUserById("S001") == nullptr,
        "Remove an existing user"
    );
}

// ============================================================
// VEHICLE CONTROLLER TESTS
// ============================================================

void testVehicleController()
{
    std::cout << "\n========== VEHICLE CONTROLLER TESTS ==========\n";

    UserController users;
    VehicleController vehicles;

    // Create and register a test student.
    users.addUser(
        createTestStudent("S002", "s002@test.com")
    );

    User* user = users.findUserById("S002");

    auto* owner = dynamic_cast<UniversityMember*>(user);

    check(owner != nullptr, "Retrieve a university member");

    if (owner == nullptr)
        return;

    // Test registering the first vehicle.
    Vehicle vehicle1("ABC123", "Toyota Corolla", "White");

    check(
        vehicles.registerVehicle(*owner, vehicle1),
        "Register the first vehicle"
    );

    // Test finding an existing vehicle.
    check(
        vehicles.findVehicleByPlate("ABC123") != nullptr,
        "Find an existing vehicle"
    );

    // Test searching for a nonexistent vehicle.
    check(
        vehicles.findVehicleByPlate("XXX999") == nullptr,
        "Search for a nonexistent vehicle"
    );

    // Test duplicate plate rejection.
    Vehicle duplicateVehicle("ABC123", "Honda Civic", "Black");

    check(
        !vehicles.registerVehicle(*owner, duplicateVehicle),
        "Reject duplicate vehicle plate"
    );

    // Test registering the second vehicle.
    Vehicle vehicle2("DEF456", "Hyundai Elantra", "Silver");

    check(
        vehicles.registerVehicle(*owner, vehicle2),
        "Register the second vehicle"
    );

    // Test registering the third vehicle.
    Vehicle vehicle3("GHI789", "Kia Sportage", "Blue");

    check(
        vehicles.registerVehicle(*owner, vehicle3),
        "Register the third vehicle"
    );

    // Test the maximum vehicle limit.
    Vehicle vehicle4("JKL012", "Nissan Sunny", "Red");

    check(
        !vehicles.registerVehicle(*owner, vehicle4),
        "Reject a fourth vehicle"
    );

    // Test total vehicle count.
    check(
        vehicles.getVehicleCount() == 3,
        "Check total registered vehicle count"
    );

    // Test retrieving a member's vehicles.
    const auto memberVehicles =
        vehicles.getVehiclesForMember("S002");

    check(
        memberVehicles.size() == 3,
        "Retrieve all vehicles belonging to a member"
    );

    // Test vehicle deactivation.
    bool deactivated = vehicles.deactivateVehicle("ABC123");

    const Vehicle* foundVehicle =
        vehicles.findVehicleByPlate("ABC123");

    check(
        deactivated && foundVehicle != nullptr &&
        !foundVehicle->getIsActive(),
        "Deactivate an existing vehicle"
    );

    // Test deactivation of a nonexistent vehicle.
    check(
        !vehicles.deactivateVehicle("XXX999"),
        "Reject deactivation of a nonexistent vehicle"
    );
}

// ============================================================
// TEST PROGRAM ENTRY POINT
// ============================================================

int main()
{
    std::cout << "\n====================================\n"
              << "       CPMS AUTOMATED TESTING\n"
              << "====================================\n";

    testUserController();
    testVehicleController();

    std::cout << "\n====================================\n"
              << "             TEST SUMMARY\n"
              << "====================================\n";

    std::cout << "Passed tests: " << passedTests << '\n';
    std::cout << "Failed tests: " << failedTests << '\n';

    std::cout << "Total tests: "
              << passedTests + failedTests << '\n';

    if (failedTests == 0)
        std::cout << "\nALL TESTS PASSED!\n";
    else
        std::cout << "\nSOME TESTS FAILED. CHECK THE OUTPUT.\n";

    return failedTests == 0 ? 0 : 1;
}
