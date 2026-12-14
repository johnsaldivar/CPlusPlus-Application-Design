<div align="center">

# 🤖 Module 14 — C++ & AI Agents

### 📦 Inventory Manager — Inventory Operations AI Agent

[![Module](https://img.shields.io/badge/Module-14-4C8BF5?style=for-the-badge)](./)
[![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Industry](https://img.shields.io/badge/Industry-Business%20%2F%20Inventory-success?style=for-the-badge)](#)
[![Agent](https://img.shields.io/badge/AI%20Agent-Inventory%20Operations-purple?style=for-the-badge)](#)
[![Oversight](https://img.shields.io/badge/Human%20Approval-Required-orange?style=for-the-badge)
![Status](https://img.shields.io/badge/Module-Complete-success?style=for-the-badge)](#)
[![Status](https://img.shields.io/badge/Status-Complete-success?style=for-the-badge)](#)

**Author:** [John Saldivar](https://github.com/johnsaldivar)

**Build → Test → Improve → Connect**

</div>

---

# 📖 Overview

Module 14 explores **AI agents** and how C++ can participate in an agent-based
system.

An AI agent can interpret a goal, inspect available data, choose tools or
operations, take safe actions, check results, and ask a human for approval when
appropriate.

For this assignment, the selected industry is:

> **Business / Inventory Operations**

The Inventory Manager is expanded with a prototype:

> **Inventory Operations AI Agent**

The agent can inspect inventory, identify low-stock Products, calculate a
proposed reorder quantity, estimate cost, and prepare a recommendation.

The agent can perform safe analytical work automatically, but it must stop and
ask a human before an action would spend money or permanently change inventory.

---

# ✅ Assignment Requirements

| Assignment Requirement | Inventory Operations AI Agent |
|---|---|
| Choose one industry | Business / Inventory Operations |
| Explain the agent goal | Monitor stock and prepare safe restock proposals |
| Explain information access | SKU, Product name, quantity, reorder point, target stock, unit price |
| Explain available tools | Inventory lookup, low-stock scanner, reorder calculator, cost calculator |
| Explain agent actions | Read, analyze, calculate, recommend |
| Explain human approval | Required before spending or changing inventory |
| Demonstrate agent loop | Goal → Data → Tool → Action → Result → Human |
| Connect to C++ | Classes, vectors, structures, functions, control flow |

---

# 🏢 Selected Industry

## Business / Inventory Operations

Inventory management is a good fit for an AI agent because businesses may need
to continually answer questions such as:

```text
Which Products are running low?
How many units should be reordered?
What would the reorder cost?
Which Products need attention first?
Should the proposed action actually be approved?
```

An agent can automate repetitive analysis while leaving financial and permanent
business decisions under human control.

---

# 🎯 Agent Goal

The Inventory Operations AI Agent has one primary goal:

> **Review inventory levels and prepare safe restock recommendations without
> making sensitive business decisions on its own.**

The agent can automatically:

```text
Inspect Inventory
       │
       ▼
Find Low Stock
       │
       ▼
Calculate Reorder Quantity
       │
       ▼
Estimate Cost
       │
       ▼
Prepare Recommendation
```

The agent must then stop before performing a sensitive action.

---

# 📊 Information the Agent Can Access

For each Product, the agent can read:

```text
SKU
Product Name
Current Quantity
Reorder Point
Target Stock Level
Unit Price
```

Example:

```text
SKU:             1001
Product:         Brake Pads
Current Qty:     2
Reorder Point:   5
Target Stock:    15
Unit Price:      $39.99
```

---

# 🧰 Tools the Agent Can Use

## Inventory Lookup

Finds a Product by SKU.

```cpp
Product* findBySku(int sku);
```

## Low-Stock Scanner

Returns Products at or below their configured reorder point.

```cpp
std::vector<const Product*> getLowStockProducts() const;
```

## Restock Quantity Calculator

```text
Recommended Order = Target Stock - Current Quantity
```

Example:

```text
Target Stock:        15
Current Quantity:     2
Recommended Order:   13
```

## Estimated-Cost Calculator

```text
Estimated Cost = Recommended Order × Unit Price
```

For Brake Pads:

```text
13 × $39.99 = $519.87
```

## Human Approval Prompt

Before a sensitive action occurs:

```text
Approve simulated restock for this Product? (y/n):
```

---

# ✅ Actions the Agent Can Take Automatically

The agent may perform these low-risk actions without approval:

- Read inventory information
- Search Products
- Identify low-stock Products
- Calculate reorder quantities
- Estimate proposed purchase costs
- Explain why a Product needs attention
- Prepare a restock recommendation

These actions do not spend money or permanently change external business data.

---

# 🛑 Actions Requiring Human Approval

The agent must stop before:

- Placing or simulating a purchase order
- Changing inventory quantities
- Spending company money
- Overriding business rules
- Performing a high-impact action

The prototype demonstrates this approval boundary directly.

```text
Agent Proposal
     │
     ▼
Sensitive Action?
     │
 ┌───┴───┐
 │       │
No      Yes
 │       │
 ▼       ▼
Continue Ask Human
          │
     ┌────┴────┐
     │         │
  Approve     Deny
     │         │
     ▼         ▼
 Simulate      Stop
  Action      No Change
```

---

# 👤 Why Human Approval Matters

An agent could receive incomplete or incorrect information. Inventory decisions
may also depend on supplier problems, budgets, seasonal demand, duplicate data,
or changing business priorities.

For that reason, the agent does not receive unlimited authority.

A human remains responsible for decisions with financial or permanent
consequences.

---

# 🔄 Seven-Step Agent Loop

The prototype follows the starter-code flow from Module 14.

## 1. Receive Goal

```text
Review inventory and prepare a safe restock recommendation.
```

## 2. Understand Request

The agent interprets the goal as:

```text
Find low stock
Calculate a reorder proposal
Prepare a recommendation
```

## 3. Check Available Data

The agent reads inventory records, target levels, reorder points, and prices.

## 4. Choose a Tool / Action

The agent chooses an appropriate tool such as the low-stock scanner or restock
calculator.

## 5. Execute a Safe Action

Example:

```text
Product: Brake Pads
Current Quantity: 2
Proposed Order Quantity: 13
Estimated Cost: $519.87
```

No inventory data changes during this step.

## 6. Check Result

The agent determines whether continuing would spend money or change inventory.

## 7. Continue or Ask a Human

The agent pauses and requests approval before the sensitive action.

---

# 🧠 AgentProposal Structure

The analysis result is stored separately from the final action.

```cpp
struct AgentProposal
{
    int sku = 0;
    std::string productName;
    int currentQuantity = 0;
    int recommendedOrderQuantity = 0;
    double estimatedCost = 0.0;
    std::string reason;
    bool requiresHumanApproval = true;
};
```

This separation is important because a recommendation should not automatically
become an action.

---

# 🤖 InventoryAgent Class

Agent behavior is isolated inside its own class.

```cpp
class InventoryAgent
{
private:
    InventorySystem& inventory;

    int chooseOrderQuantity(
        const Product& product
    ) const;

    AgentProposal createProposal(
        const Product& product
    ) const;

public:
    explicit InventoryAgent(
        InventorySystem& inventory
    );

    void showDesign() const;
    void analyzeInventory() const;
    void runGoal(const std::string& goal);
};
```

This keeps agent logic separate from inventory storage.

---

# 📦 Product Class

The Product class stores the data needed by the agent.

```cpp
class Product
{
private:
    int sku;
    std::string name;
    int quantity;
    int reorderPoint;
    int targetStock;
    double unitPrice;
};
```

---

# 🗃️ InventorySystem

The sample inventory contains:

```text
1001 — Brake Pads       — Qty 2
1002 — Oil Filter       — Qty 12
1005 — Air Filter       — Qty 4
1010 — Spark Plugs      — Qty 15
1015 — Engine Cleaner   — Qty 3
```

This provides both healthy and low-stock conditions for the agent.

---

# 🧪 Example Agent Analysis

The prototype identifies Brake Pads as low stock:

```text
SKU: 1001
Product: Brake Pads
Current Quantity: 2
Recommended Order: 13
Estimated Cost: $519.87
Reason: Current quantity is at or below the configured reorder point.
Human Approval Required: YES
```

It also identifies low stock for Air Filter and Engine Cleaner.

---

# 👨‍⚖️ Human Approval — Denied

```text
Approve simulated restock for this Product? (y/n): n

Human did not approve the action.
No inventory data changed.
```

The agent respects the human decision and stops.

---

# ✅ Human Approval — Approved

```text
Approve simulated restock for this Product? (y/n): y

HUMAN APPROVAL RECEIVED.
Simulation completed: inventory quantity was updated.
No real purchase order was sent.
```

For Brake Pads:

```text
Before: 2
Order:  13
After:  15
```

---

# ⚠️ Prototype Safety

This classroom prototype does **not**:

- Contact a real supplier
- Place a real purchase order
- Spend real money
- Connect to a payment system
- Call a live AI model
- Modify an external database

The approved action only simulates a restock by updating the Product quantity
in program memory.

---

# 🖥️ Application Menu

```text
============================================================
                    MODULE 14 MENU
============================================================
1. View Inventory
2. View AI Agent Design
3. Run Agent Inventory Analysis
4. Run Agent Goal / Human Approval Demo
5. Exit
```

### Option 1 — View Inventory

Displays SKU, Product, quantity, reorder point, target stock, and price.

### Option 2 — View AI Agent Design

Displays the industry, goal, accessible information, tools, actions, and human
approval requirements.

### Option 3 — Run Agent Inventory Analysis

Scans every Product and displays low-stock recommendations without changing
inventory data.

### Option 4 — Run Agent Goal / Human Approval Demo

Runs the complete agent loop and demonstrates human oversight.

### Option 5 — Exit

Closes the program normally.

---

# 🏗️ Application Architecture

```text
                       INVENTORY MANAGER
                              │
                 ┌────────────┴────────────┐
                 │                         │
                 ▼                         ▼
          InventorySystem             User Interface
                 │
                 ▼
              Product
                 │
                 ▼
           InventoryAgent
                 │
       ┌─────────┼─────────┐
       │         │         │
       ▼         ▼         ▼
   Scan Data   Calculate  Estimate
   Low Stock   Restock     Cost
       │         │         │
       └─────────┴─────────┘
                 │
                 ▼
           AgentProposal
                 │
                 ▼
          Sensitive Action?
                 │
           ┌─────┴─────┐
           │           │
          No          Yes
           │           │
           ▼           ▼
       Continue    Human Approval
                       │
                 ┌─────┴─────┐
                 │           │
                 ▼           ▼
              Approve       Deny
                 │           │
                 ▼           ▼
             Simulate       Stop
```

---

# 🔗 Connection to Previous Modules

```text
Module 02
Menus & Control Flow
        │
        ▼
Module 03
Variables & Strings
        │
        ▼
Module 05
Functions & Headers
        │
        ▼
Module 06
Classes & Objects
        │
        ▼
Module 07
Permissions & Searching
        │
        ▼
Module 08
Input Validation
        │
        ▼
Module 09
AI Recommendation Feature
        │
        ▼
Module 10
Future AI Development Plan
        │
        ▼
Module 12
C++ Performance in AI
        │
        ▼
Module 14
AI Agent + Human Oversight
```

Module 9 demonstrated:

```text
Data → AI-style Analysis → Recommendation
```

Module 14 expands this into:

```text
Goal → Data → Tool → Proposal → Risk Check → Human / Action
```

---

# 🧩 C++ Concepts Demonstrated

- `main()`
- Strings
- Functions
- Classes
- Objects
- Encapsulation
- Structures
- References
- Pointers
- `std::vector`
- Loops
- `switch/case`
- Conditional logic
- Input validation
- Multi-file application design
- Human-in-the-loop workflow
- Application architecture

---

# 📁 Module Files

```text
Module14-AI-Agents/
│
├── README.md
├── main.cpp
├── Product.h
├── Product.cpp
├── InventorySystem.h
├── InventorySystem.cpp
├── InventoryAgent.h
└── InventoryAgent.cpp
```

---

# 🧪 Testing

The exact Module 14 source was compiled with warnings enabled and tested.

## Build Tests

- [x] `main.cpp` compiles
- [x] `Product.cpp` compiles
- [x] `InventorySystem.cpp` compiles
- [x] `InventoryAgent.cpp` compiles
- [x] Multi-file program links successfully

## Menu Tests

- [x] Inventory displays successfully
- [x] Agent design displays successfully
- [x] Inventory analysis runs successfully
- [x] Agent goal demo runs successfully
- [x] Exit closes normally
- [x] Nonnumeric menu input is rejected
- [x] User can retry invalid input

## Agent Tests

- [x] Agent receives a goal
- [x] Agent interprets the request
- [x] Agent checks available data
- [x] Agent chooses a tool/action
- [x] Agent prepares a restock proposal
- [x] Agent calculates estimated cost
- [x] Agent checks the result
- [x] Agent identifies a sensitive action
- [x] Agent asks a human for approval
- [x] Denied action leaves inventory unchanged
- [x] Approved action updates simulated inventory
- [x] No real purchase order is created

---

# ✅ Module 14 Checklist

- [x] Industry selected
- [x] Business / Inventory Operations documented
- [x] AI agent designed
- [x] Agent goal documented
- [x] Accessible information documented
- [x] Agent tools documented
- [x] Safe agent actions documented
- [x] Human-approval actions documented
- [x] Human oversight explained
- [x] Seven-step agent loop implemented
- [x] `AgentProposal` structure created
- [x] `InventoryAgent` class created
- [x] Inventory data connected to agent
- [x] Low-stock scanner implemented
- [x] Restock calculator implemented
- [x] Cost estimation implemented
- [x] Human approval prompt implemented
- [x] Denied-action path tested
- [x] Approved-action path tested
- [x] Invalid menu input tested
- [x] Program compiled successfully
- [x] Final test completed in student development environment
- [x] Module 14 files uploaded to GitHub
- [x] Module 14 completed in repository

---

# 🎉 Module 14 Status

```text
Module:                  14
Topic:                   C++ & AI Agents
Industry:                Business / Inventory Operations
Agent:                   Inventory Operations AI Agent

Agent Goal:              Complete
Information Access:      Documented
Tools:                   Documented
Safe Actions:            Implemented
Human Approval:          Implemented
Seven-Step Agent Loop:   Implemented

Denied Path:             Passed
Approved Path:           Passed
Invalid Input Testing:   Passed
Build:                   Successful
Final Student Test:      Passed
GitHub Upload:           Complete
Status:                  ✅ Complete
```

---

# ▶️ Building & Running

Compile all implementation files:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic \
main.cpp Product.cpp InventorySystem.cpp InventoryAgent.cpp \
-o inventory_agent
```

### macOS / Linux

```bash
./inventory_agent
```

### Windows

```bash
inventory_agent.exe
```

---

# 🧪 Recommended Final Test

Run:

```text
1
2
3
4
n
4
y
1
abc
5
```

This verifies inventory display, agent design, agent analysis, denied approval,
approved approval, the updated quantity, invalid-input handling, and normal exit.

---

# 🚀 Future Improvements

A future Inventory Operations Agent could connect to:

- A persistent inventory database
- Supplier APIs
- Purchase-order systems
- Historical sales data
- A live AI model
- Demand forecasting
- Product lead-time data
- Budget limits
- Notifications
- Audit logs
- Multi-user approval workflows

A future production architecture could look like:

```text
Business Goal
      │
      ▼
AI Model / Agent
      │
      ▼
Inventory Database
      │
      ├── Product Data
      ├── Sales History
      └── Supplier Data
      │
      ▼
Agent Chooses Tool
      │
      ▼
Prepare Action
      │
      ▼
Policy / Risk Check
      │
      ├── Safe → Execute
      │
      └── Sensitive → Human Approval
```

---

# 🧠 Responsible Agent Design

A safer agent design follows these principles:

```text
Least Privilege
      │
      ▼
Read Only When Possible
      │
      ▼
Validate Data
      │
      ▼
Validate Agent Result
      │
      ▼
Check Business Rules
      │
      ▼
Require Approval for Sensitive Actions
      │
      ▼
Log Actions
      │
      ▼
Human Remains Accountable
```

The goal is not to remove people from the system. The goal is to automate
repetitive work while preserving appropriate oversight.

---

# 🔗 Links

**Developer**  
[John Saldivar](https://github.com/johnsaldivar)

**Course Repository**  
[CPlusPlus-Application-Design](https://github.com/johnsaldivar/CPlusPlus-Application-Design)

**Previous Module**  
[Module 13 — C++ Careers & Build Your Mini Project](../Module13-Careers-Mini-Project/)

**Next Module**  
[Module 15](../Module15-Resources/)

---

<div align="center">

## 📦 Inventory Manager

### Module 14 — C++ & AI Agents

**Inventory Operations AI Agent**

**John Saldivar**

![C++](https://img.shields.io/badge/C%2B%2B-Agent%20Prototype-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Agent](https://img.shields.io/badge/AI%20Agent-Goal%20%2B%20Tools-purple?style=for-the-badge)
![Oversight](https://img.shields.io/badge/Human%20Approval-Required-orange?style=for-the-badge)
![Status](https://img.shields.io/badge/Module-Complete-success?style=for-the-badge)

**Build → Test → Improve → Connect**

</div>
