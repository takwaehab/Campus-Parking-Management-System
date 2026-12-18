# Campus Parking Management System (CPMS)
## Phase 3 – Code Prototype Implementation and Testing

### 1. Project Overview

The Campus Parking Management System (CPMS) is a C++ console-based application developed to manage parking operations within a university campus.

The system provides functionality for managing university users, registering vehicles, processing parking permits, managing parking spaces, and handling parking violations.

This phase focuses on implementing the system prototype using Object-Oriented Programming principles and the Model-View-Controller (MVC) architectural pattern.

### 2. Implemented Features

- **User Management:** Manage user accounts, authenticate users, and activate or deactivate accounts.
- **Vehicle Management:** Register, search, and manage vehicles associated with university members, with a maximum of three vehicles per member.
- **Permit Management:** Handle parking permit applications and manage their statuses.
- **Parking Management:** Manage parking zones and spaces, monitor availability, and handle vehicle parking operations.
- **Violation Management:** Record parking violations and manage related fines.
- **Data Persistence:** Store and retrieve permit information using CSV file storage.

### 3. System Architecture

The project follows the **Model-View-Controller (MVC)** architectural pattern.

| Component | Responsibility |
|---|---|
| Models | Represent system entities and their data. |
| Controllers | Handle application logic and coordinate operations. |
| Views | Provide the console-based user interface. |
| Repositories | Handle data storage and retrieval. |

### 4. Object-Oriented Programming

The implementation applies the following OOP concepts:

- **Encapsulation:** Organizing data and controlling access through class methods.
- **Inheritance:** Reusing common properties and behavior through class hierarchies.
- **Polymorphism:** Supporting different user types through shared interfaces and behavior.
- **Abstraction:** Hiding implementation details and exposing essential functionality.

### 5. Technologies Used

- C++
- C++17
- GCC Compiler (g++)
- Visual Studio Code
- Git and GitHub
- CSV file storage

### 6. Project Structure

```text
CPMS/
│
├── Controllers/
│   ├── UserController.h / .cpp
│   ├── VehicleController.h / .cpp
│   ├── PermitController.h / .cpp
│   ├── ParkingController.h / .cpp
│   └── ViolationController.h / .cpp
│
├── Models/
│   └── System entity classes
│
├── Repositories/
│   └── Data storage and retrieval classes
│
├── Views/
│   └── ConsoleView.h / .cpp
│
├── tests/
│   └── CPMS_Tests.cpp
│
├── main.cpp
├── .gitignore
└── README.md
```

### 7. Requirements

To compile and run the application, the following are required:

- GCC compiler supporting C++17.
- A terminal or command-line interface.
- Visual Studio Code (recommended).

### 8. How to Compile and Run

**Step 1 – Clone the Repository**

```bash
git clone <YOUR_GITHUB_REPOSITORY_URL>
```

**Step 2 – Open the Project**

Open the project folder in Visual Studio Code.

**Step 3 – Compile the Application**

Open the integrated terminal in the project directory and execute:

```bash
g++ -std=c++17 -Wall -Wextra -I . Models/*.cpp Controllers/*.cpp Repositories/*.cpp Views/*.cpp main.cpp -o CPMS.exe
```

**Step 4 – Run the Application**

On Windows, execute:

```powershell
.\CPMS.exe
```

The main system menu will appear in the terminal.

### 9. Automated Testing

The project includes an automated test suite located at:

```text
tests/CPMS_Tests.cpp
```

To compile the tests:

```bash
g++ -std=c++17 -Wall -Wextra -I . Models/*.cpp Controllers/*.cpp Repositories/*.cpp Views/*.cpp tests/CPMS_Tests.cpp -o CPMS_Tests.exe
```

To execute the tests:

```powershell
.\CPMS_Tests.exe
```

The automated tests cover selected user and vehicle management operations, including account authentication, user status management, vehicle registration, duplicate vehicle prevention, and vehicle registration limits.

### 10. Manual Testing

The application is also tested manually by executing its main features through the console interface.

Manual testing covers the available user interactions and system operations to verify that the implemented functionality behaves as expected.

### 11. Phase 3 Submission

**Project:** Campus Parking Management System (CPMS)  
**Course:** Software Engineering  
**Institution:** Cairo University  
**Phase:** Phase 3 – Code Prototype Implementation and Testing  
**Programming Language:** C++