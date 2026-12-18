#include <iostream>
#include <string>
#include <memory>
#include <utility>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <exception>

#include "Controllers/UserController.h"
#include "Controllers/VehicleController.h"
#include "Controllers/PermitController.h"
#include "Controllers/ParkingController.h"
#include "Controllers/ViolationController.h"

#include "Repositories/PermitRepository.h"
#include "Models/Student.h"
#include "Models/Staff.h"
#include "Models/UniversityMember.h"
#include "Models/Vehicle.h"
#include "Models/ParkingZone.h"
#include "Models/Violation.h"
#include "Views/ConsoleView.h"

// Read a complete line so names and other text may contain spaces.
std::string readText(const std::string& prompt)
{
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

// Read an integer and reject invalid input.
int readNumber(const std::string& prompt)
{
    std::string input;

    while (true)
    {
        std::cout << prompt;

        if (!std::getline(std::cin, input))
        {
            std::cout << "\nInput stream closed. Exiting.\n";
            std::exit(0);
        }

        try
        {
            std::size_t position = 0;
            const int number = std::stoi(input, &position);

            if (position == input.size())
                return number;
        }
        catch (const std::exception&)
        {
        }

        std::cout << "Invalid number. Please try again.\n";
    }
}

// Convert YYYY-MM-DD into a time value used by the permit controller.
std::time_t readDate(const std::string& prompt)
{
    while (true)
    {
        const std::string input = readText(prompt + " (YYYY-MM-DD): ");
        std::tm date{};
        std::istringstream stream(input);

        stream >> std::get_time(&date, "%Y-%m-%d");

        if (!stream.fail() &&
            stream.peek() == std::char_traits<char>::eof())
        {
            date.tm_hour = 23;
            date.tm_min = 59;
            date.tm_sec = 59;
            date.tm_isdst = -1;

            const std::time_t result = std::mktime(&date);

            if (result != static_cast<std::time_t>(-1))
                return result;
        }

        std::cout << "Invalid date. Use YYYY-MM-DD.\n";
    }
}

std::string currentDateTime()
{
    const std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);

    std::ostringstream output;

    if (local)
        output << std::put_time(local, "%Y-%m-%d %H:%M:%S");

    return output.str();
}

// ============================================================
// USER MANAGEMENT
// ============================================================

void displayUser(const User& user)
{
    std::cout << "\n-----------------------------\n"
              << "User ID: " << user.getUserId() << '\n'
              << "Name: " << user.getName() << '\n'
              << "Email: " << user.getEmail() << '\n'
              << "Phone: " << user.getPhoneNumber() << '\n'
              << "Role: " << user.getRole() << '\n'
              << "Status: "
              << (user.getIsActive() ? "Active" : "Inactive") << '\n';

    if (const auto* student = dynamic_cast<const Student*>(&user))
    {
        std::cout << "University ID: " << student->getUniversityId() << '\n'
                  << "Department: " << student->getDepartment() << '\n'
                  << "Major: " << student->getMajor() << '\n'
                  << "Level: " << student->getLevel() << '\n';
    }
    else if (const auto* staff = dynamic_cast<const Staff*>(&user))
    {
        std::cout << "University ID: " << staff->getUniversityId() << '\n'
                  << "Department: " << staff->getDepartment() << '\n'
                  << "Position: " << staff->getPosition() << '\n';
    }

    std::cout << "-----------------------------\n";
}

void addStudent(UserController& controller)
{
    std::cout << "\n========== REGISTER STUDENT ==========\n";

    const std::string id = readText("User ID: ");
    const std::string name = readText("Name: ");
    const std::string email = readText("Email: ");
    const std::string phone = readText("Phone: ");
    const std::string password = readText("Password: ");
    const std::string universityId = readText("University ID: ");
    const std::string department = readText("Department: ");
    const std::string major = readText("Major: ");
    const int level = readNumber("Academic level: ");

    std::unique_ptr<User> student = std::make_unique<Student>(
        id, name, email, phone, password,
        universityId, department, major, level);

    std::cout << (controller.addUser(std::move(student))
        ? "Student registered successfully.\n"
        : "Registration failed. User ID or email may already exist.\n");
}

void addStaff(UserController& controller)
{
    std::cout << "\n========== REGISTER STAFF ==========\n";

    const std::string id = readText("User ID: ");
    const std::string name = readText("Name: ");
    const std::string email = readText("Email: ");
    const std::string phone = readText("Phone: ");
    const std::string password = readText("Password: ");
    const std::string universityId = readText("University ID: ");
    const std::string department = readText("Department: ");
    const std::string position = readText("Position: ");

    std::unique_ptr<User> staff = std::make_unique<Staff>(
        id, name, email, phone, password,
        universityId, department, position);

    std::cout << (controller.addUser(std::move(staff))
        ? "Staff registered successfully.\n"
        : "Registration failed. User ID or email may already exist.\n");
}

void listUsers(const UserController& controller)
{
    const auto& users = controller.getAllUsers();

    std::cout << "\n========== REGISTERED USERS =========="
              << "\nTotal users: " << users.size() << '\n';

    if (users.empty())
    {
        std::cout << "No users registered yet.\n";
        return;
    }

    for (const auto& user : users)
    {
        if (user)
            displayUser(*user);
    }
}

void searchUser(const UserController& controller)
{
    const std::string id = readText("User ID to search: ");
    const User* user = controller.findUserById(id);

    if (user)
        displayUser(*user);
    else
        std::cout << "User not found.\n";
}

void changeUserStatus(UserController& controller)
{
    const std::string id = readText("User ID: ");
    User* user = controller.findUserById(id);

    if (!user)
    {
        std::cout << "User not found.\n";
        return;
    }

    if (user->getIsActive())
    {
        controller.deactivateUser(id);
        std::cout << "User deactivated.\n";
    }
    else
    {
        controller.activateUser(id);
        std::cout << "User activated.\n";
    }
}

void deleteUser(UserController& controller)
{
    const std::string id = readText("User ID to remove: ");

    std::cout << (controller.removeUser(id)
        ? "User removed.\n"
        : "User not found.\n");
}

void userManagementMenu(UserController& controller)
{
    int choice;

    do
    {
        std::cout << "\n========== USER MANAGEMENT ==========\n"
                  << "1. Register Student\n"
                  << "2. Register Staff\n"
                  << "3. Display All Users\n"
                  << "4. Search User by ID\n"
                  << "5. Activate / Deactivate User\n"
                  << "6. Remove User\n"
                  << "7. Back\n";

        choice = readNumber("Choose an option: ");

        switch (choice)
        {
            case 1:
                addStudent(controller);
                break;

            case 2:
                addStaff(controller);
                break;

            case 3:
                listUsers(controller);
                break;

            case 4:
                searchUser(controller);
                break;

            case 5:
                changeUserStatus(controller);
                break;

            case 6:
                deleteUser(controller);
                break;

            case 7:
                break;

            default:
                std::cout << "Invalid choice.\n";
        }

    } while (choice != 7);
}

// ============================================================
// VEHICLE MANAGEMENT
// ============================================================

void displayVehicle(const Vehicle& vehicle)
{
    std::cout << "Plate: " << vehicle.getPlateNumber()
              << " | Model: " << vehicle.getModel()
              << " | Color: " << vehicle.getColor()
              << " | Status: "
              << (vehicle.getIsActive() ? "Active" : "Inactive")
              << " | Violations: "
              << vehicle.getViolationCount() << '\n';
}

void registerVehicleMenu(
    UserController& users,
    VehicleController& vehicles)
{
    const std::string ownerId = readText("Owner's User ID: ");

    User* user = users.findUserById(ownerId);
    auto* owner = dynamic_cast<UniversityMember*>(user);

    if (!owner)
    {
        std::cout << "University member not found. "
                  << "Register a student or staff member first.\n";
        return;
    }

    const std::string plate = readText("Vehicle plate number: ");
    const std::string model = readText("Vehicle model: ");
    const std::string color = readText("Vehicle color: ");

    const Vehicle vehicle(plate, model, color);

    if (vehicles.registerVehicle(*owner, vehicle))
        std::cout << "Vehicle registered successfully.\n";
    else
        std::cout << "Registration failed. Check owner status, "
                  << "plate uniqueness, and the 3-vehicle limit.\n";
}

void listMemberVehicles(
    UserController& users,
    const VehicleController& vehicles)
{
    const std::string ownerId = readText("Owner's User ID: ");

    const User* user = users.findUserById(ownerId);

    if (!user || !dynamic_cast<const UniversityMember*>(user))
    {
        std::cout << "University member not found.\n";
        return;
    }

    const auto owned = vehicles.getVehiclesForMember(ownerId);

    std::cout << "Vehicles registered: " << owned.size() << '\n';

    for (const Vehicle* vehicle : owned)
    {
        if (vehicle)
            displayVehicle(*vehicle);
    }
}

void vehicleManagementMenu(
    UserController& users,
    VehicleController& vehicles)
{
    int choice;

    do
    {
        std::cout << "\n========== VEHICLE MANAGEMENT ==========\n"
                  << "1. Register Vehicle\n"
                  << "2. List Member's Vehicles\n"
                  << "3. Search Vehicle by Plate\n"
                  << "4. Deactivate Vehicle\n"
                  << "5. Back\n";

        choice = readNumber("Choose an option: ");

        switch (choice)
        {
            case 1:
                registerVehicleMenu(users, vehicles);
                break;

            case 2:
                listMemberVehicles(users, vehicles);
                break;

            case 3:
            {
                const std::string plate = readText("Plate number: ");
                const Vehicle* vehicle =
                    vehicles.findVehicleByPlate(plate);

                if (vehicle)
                    displayVehicle(*vehicle);
                else
                    std::cout << "Vehicle not found.\n";

                break;
            }

            case 4:
            {
                const std::string plate =
                    readText("Plate number to deactivate: ");

                std::cout << (vehicles.deactivateVehicle(plate)
                    ? "Vehicle deactivated.\n"
                    : "Vehicle not found.\n");

                break;
            }

            case 5:
                break;

            default:
                std::cout << "Invalid choice.\n";
        }

    } while (choice != 5);
}

// ============================================================
// PERMIT MANAGEMENT
// ============================================================

void displayPermits(const PermitController& permits)
{
    const auto& all = permits.getAll();

    std::cout << "\n========== PERMITS ==========\n";

    if (all.empty())
    {
        std::cout << "No permits found.\n";
        return;
    }

    for (const auto& permit : all)
    {
        if (!permit)
            continue;

        std::cout << "ID: " << permit->getId()
                  << " | Type: " << permit->getType()
                  << " | Plate: " << permit->getPlate()
                  << " | Semester: " << permit->getSemester()
                  << " | Status: "
                  << toString(permit->getStatus()) << '\n';
    }
}

void permitManagementMenu(
    PermitController& permits,
    const VehicleController& vehicles)
{
    int choice;

    do
    {
        std::cout << "\n========== PERMIT MANAGEMENT ==========\n"
                  << "1. Apply for Member Permit\n"
                  << "2. Review Application\n"
                  << "3. Renew Permit\n"
                  << "4. Request Visitor Permit\n"
                  << "5. List Permits\n"
                  << "6. Refresh Expired Permits\n"
                  << "7. Back\n";

        choice = readNumber("Choose an option: ");

        switch (choice)
        {
            case 1:
            {
                const std::string plate =
                    readText("Registered vehicle plate: ");

                const Vehicle* vehicle =
                    vehicles.findVehicleByPlate(plate);

                if (!vehicle || !vehicle->getIsActive())
                {
                    std::cout << "No active registered vehicle found "
                              << "with that plate.\n";
                    break;
                }

                const std::string semester =
                    readText("Semester label (e.g. Fall 2026): ");

                const std::time_t expiry =
                    readDate("Semester end date");

                const Result result =
                    permits.applyForPermit(plate, semester, expiry);

                std::cout << result.message;

                if (!result.id.empty())
                    std::cout << " Permit ID: " << result.id;

                std::cout << '\n';
                break;
            }

            case 2:
            {
                const std::string id = readText("Permit ID: ");

                const int decision =
                    readNumber("1. Approve  2. Reject: ");

                if (decision != 1 && decision != 2)
                {
                    std::cout << "Invalid decision.\n";
                    break;
                }

                const Result result = permits.reviewApplication(
                    id, decision == 1, std::time(nullptr));

                std::cout << result.message << '\n';
                break;
            }

            case 3:
            {
                const std::string id =
                    readText("Existing permit ID: ");

                const std::string semester =
                    readText("New semester label: ");

                const std::time_t expiry =
                    readDate("New semester end date");

                const Result result =
                    permits.renewPermit(id, semester, expiry);

                std::cout << result.message << '\n';
                break;
            }

            case 4:
            {
                const std::string plate =
                    readText("Visitor vehicle plate: ");

                const std::string name =
                    readText("Visitor full name: ");

                const std::string visitorId =
                    readText("Visitor ID number: ");

                const Result result =
                    permits.requestVisitorPermit(
                        plate, name, visitorId);

                std::cout << result.message;

                if (!result.id.empty())
                    std::cout << " Permit ID: " << result.id;

                std::cout << '\n';
                break;
            }

            case 5:
                displayPermits(permits);
                break;

            case 6:
                std::cout << "Expired permits updated: "
                          << permits.refreshAll(std::time(nullptr))
                          << '\n';
                break;

            case 7:
                break;

            default:
                std::cout << "Invalid choice.\n";
        }

    } while (choice != 7);
}

// ============================================================
// PARKING MANAGEMENT
// ============================================================

void parkingManagementMenu(
    ParkingController& parking,
    PermitController& permits,
    const ConsoleView& view)
{
    int choice;

    do
    {
        std::cout << "\n========== PARKING MANAGEMENT ==========\n"
                  << "1. Add Parking Space\n"
                  << "2. Park Vehicle\n"
                  << "3. Vehicle Exit\n"
                  << "4. Show Parking Status\n"
                  << "5. Back\n";

        choice = readNumber("Choose an option: ");

        switch (choice)
        {
            case 1:
            {
                const std::string id =
                    readText("New parking-space ID: ");

                std::cout << (parking.addSpace(id)
                    ? "Parking space added.\n"
                    : "Space ID already exists.\n");

                break;
            }

            case 2:
            {
                const std::string plate =
                    readText("Vehicle plate: ");

                const std::string space =
                    readText("Parking-space ID: ");

                const bool validPermit =
                    permits.hasValidPermit(
                        plate, std::time(nullptr));

                if (parking.parkInSpace(space, validPermit))
                    std::cout << "Vehicle parked successfully.\n";
                else
                    std::cout << "Parking denied. Check the permit "
                              << "and ensure the space is free.\n";

                break;
            }

            case 3:
            {
                const std::string space =
                    readText("Parking-space ID: ");

                std::cout << (parking.vehicleExit(space)
                    ? "Vehicle exit recorded.\n"
                    : "Space is not occupied or was not found.\n");

                break;
            }

            case 4:
                view.showParking(parking);
                break;

            case 5:
                break;

            default:
                std::cout << "Invalid choice.\n";
        }

    } while (choice != 5);
}

// ============================================================
// VIOLATION MANAGEMENT
// ============================================================

void violationManagementMenu(
    ViolationController& violations,
    VehicleController& vehicles,
    const ConsoleView& view)
{
    int choice;

    do
    {
        std::cout << "\n========== VIOLATION MANAGEMENT ==========\n"
                  << "1. Record Violation\n"
                  << "2. Approve Violation\n"
                  << "3. Reject Violation\n"
                  << "4. Confirm Fine Payment\n"
                  << "5. Show Violations\n"
                  << "6. Check Outstanding Fines\n"
                  << "7. Back\n";

        choice = readNumber("Choose an option: ");

        switch (choice)
        {
            case 1:
            {
                const std::string plate =
                    readText("Registered vehicle plate: ");

                const Vehicle* vehicle =
                    vehicles.findVehicleByPlate(plate);

                if (!vehicle)
                {
                    std::cout << "Vehicle not found.\n";
                    break;
                }

                const std::string id =
                    readText("New violation ID: ");

                const std::string type =
                    readText("Violation type: ");

                const std::string location =
                    readText("Location: ");

                const Violation violation(
                    id, *vehicle, type, location, currentDateTime());

                std::cout << (violations.recordViolation(violation)
                    ? "Violation recorded as Pending.\n"
                    : "Violation ID already exists.\n");

                break;
            }

            case 2:
            {
                const std::string id =
                    readText("Violation ID to approve: ");

                std::cout << (violations.approveViolation(id)
                    ? "Violation approved and fine issued.\n"
                    : "Could not approve violation. "
                      "Check its ID/status.\n");

                break;
            }

            case 3:
            {
                const std::string id =
                    readText("Violation ID to reject: ");

                std::cout << (violations.rejectViolation(id)
                    ? "Violation rejected.\n"
                    : "Could not reject violation. "
                      "Check its ID/status.\n");

                break;
            }

            case 4:
            {
                const std::string id =
                    readText("Violation ID: ");

                const int confirmed =
                    readNumber(
                        "Was payment externally confirmed? "
                        "(1 yes / 0 no): ");

                if (confirmed != 0 && confirmed != 1)
                {
                    std::cout << "Enter 1 or 0.\n";
                    break;
                }

                std::cout << (violations.confirmPayment(
                    id, confirmed == 1)
                    ? "Payment marked as paid.\n"
                    : "Payment was not confirmed or violation "
                      "is not approved.\n");

                break;
            }

            case 5:
                view.showViolations(violations);
                break;

            case 6:
            {
                const std::string plate =
                    readText("Vehicle plate: ");

                std::cout << "Outstanding fines: "
                          << violations.outstandingFines(plate)
                          << " EGP\n";

                break;
            }

            case 7:
                break;

            default:
                std::cout << "Invalid choice.\n";
        }

    } while (choice != 7);
}

// ============================================================
// MAIN
// ============================================================

int main()
{
    UserController userController;
    VehicleController vehicleController;

    CsvPermitRepository permitRepository("Data/permits.csv");
    PermitController permitController(permitRepository);

    ParkingZone mainZone("Z-01", "Main Campus Zone");
    ParkingController parkingController(mainZone);

    ViolationController violationController;
    ConsoleView view;

    std::cout << "\n====================================\n"
              << "  CAMPUS PARKING MANAGEMENT SYSTEM\n"
              << "====================================\n"
              << "System initialized successfully.\n";

    int choice;

    do
    {
        std::cout << "\n========== CPMS MAIN MENU ==========\n"
                  << "1. User Management\n"
                  << "2. Vehicle Management\n"
                  << "3. Permit Management\n"
                  << "4. Parking Management\n"
                  << "5. Violation Management\n"
                  << "6. Exit\n";

        choice = readNumber("Choose an option: ");

        switch (choice)
        {
            case 1:
                userManagementMenu(userController);
                break;

            case 2:
                vehicleManagementMenu(
                    userController, vehicleController);
                break;

            case 3:
                permitManagementMenu(
                    permitController, vehicleController);
                break;

            case 4:
                parkingManagementMenu(
                    parkingController, permitController, view);
                break;

            case 5:
                violationManagementMenu(
                    violationController, vehicleController, view);
                break;

            case 6:
                std::cout << "Exiting CPMS. Goodbye!\n";
                break;

            default:
                std::cout << "Invalid choice.\n";
        }

    } while (choice != 6);

    return 0;
}