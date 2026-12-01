<div align="center">

# 🚗 Module 13 — C++ Careers & Build Your Mini Project

### Vehicle Maintenance Tracker

[![Module](https://img.shields.io/badge/Module-13-4C8BF5?style=for-the-badge)](./)
[![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Project](https://img.shields.io/badge/Mini%20Project-Vehicle%20Maintenance%20Tracker-2ea44f?style=for-the-badge)](#)
[![Search](https://img.shields.io/badge/Search-Binary%20%2B%20Keyword-orange?style=for-the-badge)](#)
[![Storage](https://img.shields.io/badge/Storage-Text%20File-purple?style=for-the-badge)](#)
[![Status](https://img.shields.io/badge/Status-Complete-success?style=for-the-badge)](#)

**Author:** [John Saldivar](https://github.com/johnsaldivar)

**Build → Test → Improve → Connect**

</div>

---

# 📖 Overview

Module 13 combines multiple C++ concepts from the course into one functioning
mini application.

For this assignment, I created a **Vehicle Maintenance Tracker**. The program
stores service records for vehicles, searches the records, validates user
input, saves information to a text file, and calculates whether a maintenance
item is **OK**, **DUE SOON**, or **OVERDUE** based on mileage.

The mini project is separate from the main Inventory Manager, but it reuses the
same software-design skills developed throughout the course.

---

# ✅ Assignment Requirements

The assignment requires a mini C++ application that:

- Uses at least four course topics
- Includes data storage
- Uses functions
- Includes input validation
- Includes a search feature
- Provides a clear user experience
- Documents which course modules were used

The completed Vehicle Maintenance Tracker meets each requirement.

| Assignment Requirement | Implementation |
|---|---|
| Mini C++ application | Vehicle Maintenance Tracker |
| At least four course topics | Uses concepts from Modules 02, 03, 05, 06, 07, 08, and the Midway Project |
| Data storage | `std::vector<MaintenanceRecord>` + `data/maintenance.txt` |
| Functions | Menu, add-record, display, search, save/load, validation functions |
| Input validation | `InputValidator` class |
| Search feature | Binary search by maintenance ID + keyword search |
| Clear user experience | Numbered menu, specific prompts, useful errors, formatted records |
| Document modules used | README + in-program `Show Course Modules Used` screen |

---

# 🚗 Mini Project — Vehicle Maintenance Tracker

The application helps a user keep track of routine vehicle maintenance.

Each record stores:

```text
Maintenance ID
Vehicle
Service Name
Mileage When Service Was Completed
Current Vehicle Mileage
Service Interval
Next Due Mileage
Miles Remaining
Maintenance Status
```

Example:

```text
ID:             1003
Vehicle:        2017 Toyota Camry
Service:        Brake Inspection
Current:        160200 miles
Next Due:       160000 miles
Miles Remaining: -200
Status:         OVERDUE
```

---

# ⭐ Original Feature — Maintenance Status

The application calculates the next service mileage:

```cpp
nextDueMileage = serviceMileage + intervalMiles;
```

It then compares the next due mileage with the vehicle's current mileage.

```text
Remaining <= 0 miles      → OVERDUE
Remaining <= 500 miles    → DUE SOON
Remaining > 500 miles     → OK
```

Example:

```text
Service completed:  60,000 miles
Service interval:    5,000 miles
Next due:           65,000 miles
Current mileage:    64,550 miles
Remaining:             450 miles
Status:              DUE SOON
```

This gives the application an original feature beyond basic record storage.

---

# 🖥️ Main Menu

```text
=============================================
                  MAIN MENU
=============================================
1. View Maintenance Records
2. Search by Maintenance ID
3. Search by Vehicle / Service
4. Add Maintenance Record
5. Update Current Mileage
6. Save Data
7. Show Course Modules Used
8. Exit
```

---

# 📦 Data Storage

The application uses two types of storage.

## In-Memory Storage

Records are stored in:

```cpp
std::vector<MaintenanceRecord> records;
```

The vector allows the application to manage multiple records while the program
is running.

## Long-Term Storage

Records are saved to:

```text
data/maintenance.txt
```

Each line uses a pipe-delimited format:

```text
ID|Vehicle|Service|ServiceMileage|CurrentMileage|IntervalMiles
```

Example:

```text
1001|2019 Ford Fusion|Engine Oil|59500|62250|5000
1002|2017 Toyota Camry|Engine Oil|157500|160200|5000
```

The application loads this file when it starts and saves changes before exit.

---

# 💾 File I/O

The tracker uses:

```cpp
std::ifstream
std::ofstream
std::getline()
```

Application flow:

```text
Program Starts
      │
      ▼
Open maintenance.txt
      │
      ▼
Read Stored Records
      │
      ▼
Build MaintenanceRecord Objects
      │
      ▼
Use Application
      │
      ▼
Save Records
      │
      ▼
maintenance.txt Updated
```

If the data file is unavailable, the program can create sample records and save
them to a new file.

---

# 🧱 Classes & Encapsulation

The application uses three main classes.

```text
Vehicle Maintenance Tracker
        │
        ├── MaintenanceRecord
        │       └── Represents one service record
        │
        ├── MaintenanceTracker
        │       └── Stores, searches, displays, loads, and saves records
        │
        └── InputValidator
                └── Protects user input
```

## `MaintenanceRecord`

Private data members include:

```cpp
int id;
std::string vehicle;
std::string service;
int serviceMileage;
int currentMileage;
int intervalMiles;
```

The class also calculates:

- Next due mileage
- Miles remaining
- Maintenance status

## `MaintenanceTracker`

Responsible for:

- Loading records
- Saving records
- Adding records
- Sorted insertion
- Displaying records
- Binary search
- Keyword search
- Updating mileage

## `InputValidator`

Responsible for:

- Whole-number validation
- Numeric range validation
- Required strings
- Empty-field rejection
- Maximum string length
- Retry behavior

---

# 🔍 Search Feature 1 — Binary Search by ID

Maintenance IDs are kept in ascending order.

Example:

```text
1001
1002
1003
1004
1005
```

The application uses:

```cpp
int MaintenanceTracker::binarySearchById(int id) const
```

The algorithm repeatedly checks the middle record and reduces the search range.

```text
Sorted Records
      │
      ▼
Check Middle ID
      │
 ┌────┴────┐
 │         │
Lower     Higher
 │         │
 ▼         ▼
Left      Right
Half      Half
```

Example result:

```text
Enter maintenance ID: 1003

1003   2017 Toyota Camry   Brake Inspection   ...   OVERDUE
```

---

# 🔎 Search Feature 2 — Vehicle / Service Keyword

The user can also search by text.

Examples:

```text
Camry
Fusion
Oil
Brake
```

Searching for:

```text
Camry
```

returns every matching Toyota Camry maintenance record.

The search is case-insensitive and checks both:

```text
Vehicle Name
Service Name
```

---

# ✅ Input Validation

The program rejects invalid data and lets the user try again.

## Invalid Menu Input

```text
Select an option: abc
Invalid input. Please enter a whole number.

Select an option: 9
Invalid range. Enter a value from 1 to 8.
```

## Empty Required Field

```text
Enter vehicle:
Invalid input. This field cannot be empty.
```

## Duplicate ID

```text
Enter new maintenance ID: 1002
That maintenance ID already exists. Try another ID.
```

## Mileage Validation

The current mileage cannot be below the mileage at which the service was
performed.

```text
Mileage when service was completed: 60000
Current vehicle mileage: 59000
Invalid range. Enter a value from 60000 to 1000000.
```

---

# ➕ Adding a Record

The application asks for:

```text
Maintenance ID
Vehicle
Service Name
Service Mileage
Current Mileage
Service Interval
```

Example:

```text
Enter new maintenance ID: 1005
Enter vehicle: 2020 Ford Fusion
Enter service name: Tire Rotation
Mileage when service was completed: 60000
Current vehicle mileage: 62500
Service interval in miles: 5000

Maintenance record added successfully.
```

New IDs are inserted in sorted order so binary search remains valid.

---

# ✏️ Updating Current Mileage

Current mileage can be updated without recreating the maintenance record.

Example:

```text
Enter maintenance ID to update: 1005
Enter current vehicle mileage: 64550

Current mileage updated successfully.
```

The maintenance status changes automatically:

```text
Next Due:       65000
Current:        64550
Remaining:      450
Status:         DUE SOON
```

---

# 📚 Course Modules Used

The assignment asks the project to document which course concepts were used.

This mini project uses more than the required four topics.

| Course Module | Concept Used in Mini Project |
|---|---|
| Module 02 | Menu, loops, `switch/case`, application flow |
| Module 03 | Variables, strings, console input/output |
| Module 05 | Functions, header files, multi-file design |
| Module 06 | Classes, objects, private members, encapsulation |
| Module 07 | Sorted records and binary search |
| Module 08 | Input validation and protected data entry |
| Midway Project | File I/O and persistent `.txt` storage |
| Module 13 | Combined mini application and original feature |

The program also has a menu option that displays this information directly.

---

# 🔗 Connection to the Larger Course Project

The Vehicle Maintenance Tracker is a separate mini application, but its design
is based on lessons learned while developing the Inventory Manager.

```text
Inventory Manager Experience
        │
        ├── Menus
        ├── Classes
        ├── Search
        ├── Validation
        ├── File Storage
        └── Application Organization
                 │
                 ▼
        Vehicle Maintenance Tracker
                 │
                 ├── New problem domain
                 ├── Reused C++ skills
                 └── Original due-status feature
```

This demonstrates that the same programming concepts can be applied to a new
real-world problem rather than only one semester application.

---

# 📁 Project Files

```text
Module13-Careers-Mini-Project/
│
├── README.md
├── main.cpp
├── MaintenanceRecord.h
├── MaintenanceRecord.cpp
├── MaintenanceTracker.h
├── MaintenanceTracker.cpp
├── InputValidator.h
├── InputValidator.cpp
└── data/
    └── maintenance.txt
```

---

# 🔄 Application Architecture

```text
                         main.cpp
                            │
                            ▼
                         Main Menu
                            │
          ┌─────────────────┼──────────────────┐
          │                 │                  │
          ▼                 ▼                  ▼
   InputValidator   MaintenanceTracker   Course Info
                            │
              ┌─────────────┼─────────────┐
              │             │             │
              ▼             ▼             ▼
            Search         Storage       Display
              │             │             │
              ▼             ▼             ▼
        Binary/Keyword  maintenance.txt  Formatted UI
              │
              ▼
      MaintenanceRecord
              │
              ▼
        Mileage Status
```

---

# 🧪 Testing

The source was compiled with warnings enabled:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic \
main.cpp MaintenanceRecord.cpp MaintenanceTracker.cpp InputValidator.cpp \
-o vehicle_maintenance_tracker
```

The following were tested successfully.

## Build & Application Tests

- [x] Multi-file program compiles successfully
- [x] Application starts normally
- [x] Existing text-file records load
- [x] Records display in formatted output
- [x] Program exits normally

## Input Validation Tests

- [x] Nonnumeric menu input rejected
- [x] Out-of-range menu choices rejected
- [x] Empty required strings rejected
- [x] Duplicate maintenance IDs rejected
- [x] Invalid mileage ranges rejected
- [x] User can retry after invalid input

## Search Tests

- [x] Binary search finds an existing ID
- [x] Binary search handles a missing ID
- [x] Vehicle keyword search works
- [x] Service keyword search works
- [x] Keyword search is case-insensitive

## Data Tests

- [x] New record can be added
- [x] New record remains sorted by ID
- [x] Current mileage can be updated
- [x] `OK` status is calculated correctly
- [x] `DUE SOON` status is calculated correctly
- [x] `OVERDUE` status is calculated correctly
- [x] Records save to `maintenance.txt`
- [x] Saved records reload successfully after program restart

---

# ✅ Module 13 Checklist

- [x] Mini C++ application created
- [x] At least four course topics used
- [x] Menu implemented
- [x] Functions implemented
- [x] Data storage implemented
- [x] Long-term text-file storage implemented
- [x] Input validation implemented
- [x] Search feature implemented
- [x] Binary search implemented
- [x] Additional keyword search implemented
- [x] Classes and objects implemented
- [x] Encapsulation implemented
- [x] Clear user interface created
- [x] Original feature implemented
- [x] Course modules documented
- [x] Persistence tested
- [x] Program compiled successfully
- [x] Program tested successfully
- [x] Module 13 files uploaded to GitHub
- [x] Module 13 completed in repository

---

# 🎉 Module 13 Status

```text
Module:                  13
Topic:                   C++ Careers & Build Your Mini Project
Application:             Vehicle Maintenance Tracker

Build:                   Successful
Testing:                 Passed
Invalid Input Testing:   Passed
Binary Search:           Passed
Keyword Search:          Passed
File Persistence:        Passed
Mileage Status Logic:    Passed

GitHub Upload:           Complete
Status:                  ✅ Complete
```

---

# ▶️ Building & Running

From the Module 13 folder:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic \
main.cpp MaintenanceRecord.cpp MaintenanceTracker.cpp InputValidator.cpp \
-o vehicle_maintenance_tracker
```

### macOS / Linux

```bash
./vehicle_maintenance_tracker
```

### Windows

```bash
vehicle_maintenance_tracker.exe
```

The program expects the data file at:

```text
data/maintenance.txt
```

---

# 🎯 Why This Mini Project Matters

The assignment is designed to show that individual programming concepts can be
combined into a complete application.

This project combines:

```text
Control Flow
     +
Functions
     +
Classes
     +
Data Storage
     +
Validation
     +
Searching
     +
File I/O
     +
Original Logic
     │
     ▼
Vehicle Maintenance Tracker
```

The project also provides another portfolio example showing how C++ can solve a
practical data-management problem.

---

# 🚀 Future Improvements

Possible future features include:

- Multiple vehicles with dedicated profiles
- Maintenance cost tracking
- Service dates in addition to mileage
- Reminder notifications
- Sort by due status
- Search by license plate or VIN
- Export maintenance history
- Database-backed storage
- Graphical user interface
- Cloud synchronization
- Predictive maintenance recommendations

---

# 🔗 Links

**Developer**  
[John Saldivar](https://github.com/johnsaldivar)

**Course Repository**  
[CPlusPlus-Application-Design](https://github.com/johnsaldivar/CPlusPlus-Application-Design)

**Previous Completed Module**  
[Module 12 — C++ & AI](../Module12-Cpp-and-AI/)

**Module 13 Folder**  
`Module13-Careers-Mini-Project/`

---

<div align="center">

## 🚗 Vehicle Maintenance Tracker

### Module 13 — C++ Careers & Build Your Mini Project

**John Saldivar**

![C++](https://img.shields.io/badge/C%2B%2B-Mini%20Project-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Storage](https://img.shields.io/badge/Storage-File%20I%2FO-purple?style=for-the-badge)
![Search](https://img.shields.io/badge/Search-Binary%20%2B%20Keyword-orange?style=for-the-badge)
![Validation](https://img.shields.io/badge/Input-Validated-success?style=for-the-badge)
![Status](https://img.shields.io/badge/Module-Complete-success?style=for-the-badge)

**Build → Test → Improve → Connect**

</div>
