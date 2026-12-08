<div align="center">

# 🔮 Module 10 — The Future of Application Development with AI

### 📦 Inventory Manager — Future of My Application Plan

[![Module](https://img.shields.io/badge/Module-10-4C8BF5?style=for-the-badge)](./)
[![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Project](https://img.shields.io/badge/Project-Inventory%20Manager-2ea44f?style=for-the-badge)](#)
[![AI](https://img.shields.io/badge/AI-Future%20Development-purple?style=for-the-badge)](#)
[![Human](https://img.shields.io/badge/Human-Oversight-orange?style=for-the-badge)](#)
[![Status](https://img.shields.io/badge/Status-Complete-success?style=for-the-badge)](#)

**Author:** [John Saldivar](https://github.com/johnsaldivar)

**Build → Test → Improve → Connect**

</div>

---

# 📖 Overview

Module 10 explores how artificial intelligence may change application development
and the responsibilities of software developers over the next several years.

For this assignment, I imagined the **Inventory Manager five years from now** and
created a short **Future of My Application Plan**.

The plan identifies:

```text
3 tasks AI could help automate
2 tasks human developers should remain responsible for
```

The module also includes a small C++ prototype that displays the plan and the
future development workflow provided in the course material.

The goal is not to replace developers with AI. The goal is to show how AI can
assist with repetitive analysis and development work while human developers
remain responsible for architecture, verification, security, and important
technical decisions.

---

# ✅ Assignment Requirements

The Module 10 assignment asks the student to:

1. Imagine the application five years from now.
2. Identify three tasks AI could help automate.
3. Identify two tasks where human developers should remain responsible.
4. Create a short **Future of My Application** plan.
5. Explain why each responsibility belongs with AI assistance or human developers.

This project directly addresses each requirement.

| Assignment Requirement | Inventory Manager Implementation |
|---|---|
| Imagine application five years from now | Future Inventory Manager vision |
| Three AI-assisted tasks | Forecasting, natural-language assistance, testing/monitoring |
| Two human-owned tasks | Security/permissions and architecture/final verification |
| Short future plan | Documented in this README and `main.cpp` |
| Explain why | Each task includes a reason |
| Connect to current application | Builds on Modules 7, 8, 9, Midway, and 12 |
| Use starter workflow | All eight workflow steps included |

---

# 🚀 Five-Year Vision

Five years from now, the Inventory Manager could become a larger intelligent
inventory platform instead of only a command-line application.

A future version could combine:

- Persistent business data
- Historical sales information
- Supplier information
- Inventory trends
- AI-assisted forecasting
- Natural-language interaction
- Automated testing and monitoring
- Role-based access control
- Human review of important decisions
- High-performance C++ processing

A possible future architecture could look like this:

```text
                         FUTURE INVENTORY MANAGER
                                   │
                  ┌────────────────┼────────────────┐
                  │                │                │
                  ▼                ▼                ▼
              User App         C++ Core         Data Storage
                  │                │                │
                  │                ▼                │
                  │        Inventory Processing     │
                  │                │                │
                  └───────────────►│◄───────────────┘
                                   │
                                   ▼
                             AI Assistance
                                   │
                 ┌─────────────────┼─────────────────┐
                 │                 │                 │
                 ▼                 ▼                 ▼
             Forecasting      NL Search         Testing /
                                               Monitoring
                                   │
                                   ▼
                              Human Review
                                   │
                                   ▼
                           Approved Action
```

---

# 🤖 Three Tasks AI Could Help Automate

## 1. Demand Forecasting & Restock Recommendations

A future AI system could analyze:

```text
Historical Sales
Current Inventory
Seasonal Demand
Supplier Lead Times
Product Popularity
Previous Restock Activity
```

The system could then estimate which Products are likely to run low and suggest
when they should be reordered.

### Why AI Is Useful Here

Forecasting involves identifying patterns across large amounts of data.

AI could assist by continuously analyzing more information than a user would
reasonably inspect manually.

Instead of only using simple quantity rules such as:

```text
Quantity <= 2 → CRITICAL
```

as demonstrated in Module 9, a future system could consider trends over time.

Example:

```text
Product: Brake Pads
Current Quantity: 12
Average Weekly Sales: 8
Supplier Lead Time: 10 Days

AI Forecast:
Stock may fall below the preferred level within 9 days.

Recommendation:
Consider placing an order this week.
```

The AI should provide a recommendation rather than automatically purchasing
inventory without authorization.

---

## 2. Natural-Language Inventory Search & Summaries

A future Inventory Manager could allow the user to ask normal questions instead
of navigating only through numbered menus.

Examples:

```text
"Which products are running low?"

"Show me products that have not been restocked recently."

"Summarize today's inventory problems."

"Which products need the most attention?"
```

AI could interpret the request, retrieve the appropriate information, and
produce a clear response.

### Why AI Is Useful Here

Natural-language systems are useful when users do not know the exact commands,
field names, or search syntax required by an application.

The feature could make the Inventory Manager easier for non-technical users.

The underlying C++ application would still remain responsible for retrieving
and validating the actual inventory data.

---

## 3. Automated Testing, Anomaly Detection & Maintenance Assistance

AI could assist developers by monitoring the application and helping identify
possible problems.

Examples include:

- Generate additional test cases
- Suggest edge cases
- Identify unusual inventory changes
- Detect unexpected program behavior
- Explain compiler errors
- Help investigate failed tests
- Compare expected and actual results
- Suggest documentation updates
- Identify areas that may need refactoring

### Why AI Is Useful Here

Testing and maintenance involve many repetitive tasks.

AI could help developers explore more test cases and identify patterns that
might otherwise be overlooked.

For example:

```text
Expected Quantity: 20
New Quantity: 20,000

AI Monitoring Result:
This change is significantly larger than normal inventory updates.
Please review before accepting it.
```

The final decision should still belong to a developer or authorized user.

---

# 👨‍💻 Two Tasks Human Developers Should Remain Responsible For

## 1. Security, Privacy, Permissions & Sensitive Changes

Human developers should remain responsible for security decisions involving:

- User permissions
- Authentication
- Sensitive data
- Access control
- Credential management
- Security policies
- Approval of high-impact actions

The Inventory Manager already introduced role-based permissions in Module 7:

```text
Admin
 ├── View
 ├── Search
 ├── Add
 └── Delete

Regular User
 ├── View
 ├── Search
 ├── Add       ❌
 └── Delete    ❌
```

### Why Humans Should Remain Responsible

Security decisions require accountability and careful judgment.

An AI assistant may help identify security problems, but developers should decide
what users are allowed to do and verify that those restrictions are correctly
implemented.

For example, AI should not independently decide that a Regular User should gain
Admin permission.

---

## 2. System Architecture, Business Rules & Final Verification

Human developers should remain responsible for deciding:

- What problem the application solves
- How major components interact
- Which data can be trusted
- Which actions require approval
- What business rules must be enforced
- Whether generated code is correct
- Whether AI output should be accepted
- When the application is safe to release

### Why Humans Should Remain Responsible

AI can generate suggestions, code, tests, and explanations, but it does not
remove the developer's responsibility for the finished system.

The developer must understand the requirements and verify the result.

A future workflow should therefore be:

```text
AI Suggestion
     │
     ▼
Developer Review
     │
     ▼
Testing
     │
     ▼
Security / Correctness Review
     │
     ▼
Human Approval
     │
     ▼
Deploy
```

---

# 📋 Future of My Application Plan

| Area | Responsibility | Future Use | Why |
|---|---|---|---|
| Demand forecasting | AI-assisted | Predict restock needs | AI can analyze large amounts of historical and current data |
| Natural-language search | AI-assisted | Allow conversational inventory questions | Makes the application easier to use |
| Testing & anomaly detection | AI-assisted | Generate tests and identify unusual behavior | Reduces repetitive work and helps find problems |
| Security & permissions | Human developer | Define and verify access rules | Requires accountability and careful judgment |
| Architecture & final verification | Human developer | Design, review, test, and approve the system | Developers remain responsible for correctness |

---

# 🔄 Future Development Workflow

The course provides the following future development workflow:

```text
1. Define the problem
        │
        ▼
2. Design the application
        │
        ▼
3. Ask AI for implementation ideas
        │
        ▼
4. Write / generate code
        │
        ▼
5. Test the code
        │
        ▼
6. Review security and correctness
        │
        ▼
7. Improve the design
        │
        ▼
8. Deploy and monitor
```

This workflow treats AI as part of the development process instead of the final
decision maker.

---

# 🧠 Developer Responsibility

The role of a developer may change as AI tools become more capable, but important
engineering responsibilities remain.

A developer still needs to:

```text
Understand the Problem
        │
        ▼
Design the System
        │
        ▼
Evaluate AI Suggestions
        │
        ▼
Understand the Code
        │
        ▼
Test the Result
        │
        ▼
Review Security
        │
        ▼
Verify Correctness
        │
        ▼
Make the Final Decision
```

AI may accelerate parts of software development, but developers remain responsible
for the quality of the final application.

---

# 🔗 Connection to the Inventory Manager

Module 10 connects directly to concepts already implemented throughout the
course.

```text
Module 07
Roles & Permissions
        │
        ▼
Module 08
Input Validation
        │
        ▼
Module 09
AI Restock Recommendation Prototype
        │
        ▼
Module 10
Future AI Development Plan
        │
        ▼
Module 11
Application Showcase
        │
        ▼
Module 12
C++ Performance & AI
```

Module 9 demonstrates what an AI-oriented feature could look like today.

Module 10 asks how AI could expand the application in the future and where humans
should remain responsible.

Module 12 demonstrates why C++ may remain valuable underneath larger AI systems
when performance matters.

Together, these modules show three different perspectives:

```text
Module 09 → AI as an application feature
Module 10 → AI as part of future development
Module 12 → C++ as a performance layer for AI systems
```

---

# 💻 C++ Prototype

Although the Module 10 assignment is primarily a development plan, this folder
also contains a small C++ prototype.

The prototype displays:

- Three AI-assisted tasks
- Two human-owned responsibilities
- An explanation for each
- The eight-step future development workflow

The task information is represented with:

```cpp
struct FutureTask
{
    std::string title;
    std::string owner;
    std::string reason;
};
```

The program stores the plans inside `std::vector<FutureTask>` collections and
uses functions to display them.

This keeps the Module connected to the C++ application-development workflow used
throughout the course.

---

# 📁 Module Files

```text
Module10-Future-of-AI/
├── README.md
└── main.cpp
```

### `README.md`

Contains the complete **Future of My Application** plan and assignment mapping.

### `main.cpp`

Contains the small C++ Future Development Plan prototype.

---

# 🧪 Testing

The C++ prototype was compiled with warnings enabled and tested.

## Build Tests

- [x] `main.cpp` compiles successfully
- [x] Program starts normally
- [x] Three AI-assisted tasks display
- [x] Two human responsibilities display
- [x] Explanation displays for every task
- [x] Eight-step development workflow displays
- [x] Program exits normally

---

# ✅ Module 10 Checklist

- [x] Application imagined five years into the future
- [x] Three AI-assisted tasks identified
- [x] Demand forecasting explained
- [x] Natural-language search explained
- [x] Automated testing / anomaly detection explained
- [x] Two human developer responsibilities identified
- [x] Security and permissions responsibility explained
- [x] Architecture and final verification responsibility explained
- [x] Reasons provided for all five responsibilities
- [x] Future of My Application plan created
- [x] Course development workflow included
- [x] Module connected to existing Inventory Manager
- [x] Small C++ prototype created
- [x] Prototype compiled successfully
- [x] Prototype tested successfully
- [x] Final test completed in student development environment
- [x] Module 10 files uploaded to GitHub
- [x] Module 10 completed in repository

---

# 🎉 Module 10 Status

```text
Module:                  10
Topic:                   The Future of Application Development with AI
Project:                 Future of My Application Plan

Three AI Tasks:          Documented
Two Human Tasks:         Documented
Five-Year Vision:        Complete
Eight-Step Workflow:     Included
C++ Prototype:           Complete

Build:                   Successful
Testing:                 Passed
Final Student Test:      Passed
GitHub Upload:           Complete
Status:                  ✅ Complete
```

---

# ▶️ Building & Running

Compile the prototype:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o future_application_plan
```

### Windows

```bash
future_application_plan.exe
```

### macOS / Linux

```bash
./future_application_plan
```

---

# 🖥️ Example Output

```text
=============================================
 INVENTORY MANAGER - FUTURE DEVELOPMENT PLAN
=============================================

Three Tasks AI Could Help Automate
----------------------------------
1. Demand forecasting and automatic restock recommendations
   Responsibility: AI-assisted

2. Natural-language inventory search and automatic summaries
   Responsibility: AI-assisted

3. Automated testing, anomaly detection, and maintenance assistance
   Responsibility: AI-assisted

Two Tasks Human Developers Should Keep
--------------------------------------
1. Security, privacy, permissions, and approval of sensitive changes
   Responsibility: Human developer

2. System architecture, business rules, and final verification
   Responsibility: Human developer
```

---

# 🎯 Big Picture

The future of application development is not simply:

```text
Developer → AI → Finished Application
```

A safer and more realistic workflow is:

```text
Problem
   │
   ▼
Human Design
   │
   ▼
AI Assistance
   │
   ▼
Implementation
   │
   ▼
Testing
   │
   ▼
Human Verification
   │
   ▼
Security Review
   │
   ▼
Deployment
   │
   ▼
Monitoring & Improvement
```

AI can help developers work faster, explore alternatives, and automate repetitive
work. Human developers remain responsible for understanding the problem, designing
the system, protecting users and data, and deciding whether the final product is
correct and safe.

---

# 🔗 Links

**Developer**  
[John Saldivar](https://github.com/johnsaldivar)

**Course Repository**  
[CPlusPlus-Application-Design](https://github.com/johnsaldivar/CPlusPlus-Application-Design)

**Previous Module**  
[Module 09 — Using AI to Expand Your Application](../Module09-AI-Application/)

**Next Module**  
[Module 11 — Showcase Your Application](../Module11-Application-Showcase/)

---

<div align="center">

## 📦 Inventory Manager

### Module 10 — The Future of Application Development with AI

**Future of My Application Plan**

**John Saldivar**

![C++](https://img.shields.io/badge/C%2B%2B-Future%20Application-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![AI](https://img.shields.io/badge/AI-Assisted%20Development-purple?style=for-the-badge)
![Human](https://img.shields.io/badge/Human-Verification-orange?style=for-the-badge)
![Plan](https://img.shields.io/badge/Future%20Plan-Complete-blue?style=for-the-badge)
![Status](https://img.shields.io/badge/Module-Complete-success?style=for-the-badge)

**Build → Test → Improve → Connect**

</div>
