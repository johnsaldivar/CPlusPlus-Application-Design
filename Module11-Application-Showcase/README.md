<div align="center">

# 🎤 Module 11 — Showcase Your Application

### 📦 Inventory Manager — Application Showcase

[![Module](https://img.shields.io/badge/Module-11-4C8BF5?style=for-the-badge)](./)
[![Presentation](https://img.shields.io/badge/Presentation-9%20Slides-purple?style=for-the-badge)](#)
[![Project](https://img.shields.io/badge/Project-Inventory%20Manager-2ea44f?style=for-the-badge)](#)
[![Format](https://img.shields.io/badge/Format-PowerPoint%20%2F%20Google%20Slides-orange?style=for-the-badge)](#)
[![Status](https://img.shields.io/badge/Status-Complete-success?style=for-the-badge)](#)

**Author:** [John Saldivar](https://github.com/johnsaldivar)

**Build → Test → Improve → Connect**

</div>

---

# 📖 Overview

Module 11 focuses on communicating the application rather than adding another
C++ feature.

The assignment requires a **6–10 slide presentation** that explains:

- The problem
- The target user
- Application features
- Screenshots
- Data flow
- A short How to Use guide
- Challenges
- Future improvements

For this module, I created a **9-slide Inventory Manager showcase** that tells
the story of the semester project from the user's problem through the current
C++ architecture, AI-oriented features, performance work, and future plans.

---

# ✅ Assignment Requirements

| Assignment Requirement | Presentation Slide |
|---|---|
| 6–10 slides | ✅ 9 slides |
| Application name | Slide 1 |
| Problem | Slide 2 |
| Target user | Slide 2 |
| Key application features | Slide 3 |
| Data flow | Slide 4 |
| Screenshots | Slide 5 |
| How to use the application | Slide 6 |
| C++ features used | Slide 7 |
| Challenges and lessons learned | Slide 8 |
| Future improvements | Slide 9 |
| Explain what makes the project unique | Slides 1, 3, and 9 |

---

# 🖥️ Presentation File

```text
Inventory-Manager-Showcase.pptx
```

The PowerPoint file can be:

- Opened directly in Microsoft PowerPoint
- Uploaded to Google Drive and opened in Google Slides
- Imported into Canva

The deck uses a 16:9 widescreen layout.

---

# 📑 Slide Outline

## Slide 1 — Application Name

**Inventory Manager — Application Showcase**

Introduces:

- Application name
- Course
- Developer name
- High-level project story

The opening slide explains that the application grew from basic control flow
into a modular C++ system with validation, persistence, role-based access,
AI-oriented recommendations, and performance analysis.

---

## Slide 2 — Problem & Target User

Explains the problem:

- Inventory records can become scattered or duplicated
- Bad user input can damage data quality
- Manual searching becomes inefficient
- Data should remain available after the program closes

Target users include:

- Small businesses
- Shops
- Warehouses
- Student projects
- Admin users
- Regular read/search users

---

## Slide 3 — Key Features

Organizes the application into four main feature groups:

### Core Inventory

- Add records
- View records
- Delete records
- Track SKU, quantity, and price

### Search & Safety

- Sorted records
- Binary search
- Input validation
- Duplicate protection

### Security & Storage

- Admin role
- Regular User role
- Persistent text-file storage
- Dynamic memory in the Midway Project

### AI & Performance

- AI-style restock recommendations
- Validated recommendation output
- High-speed restock-risk scoring
- 250,000-record benchmark

---

## Slide 4 — How the Data Flows

The presentation shows this simplified architecture:

```text
User Request
     │
     ▼
Validation
     │
     ▼
Authorization
     │
     ▼
Inventory System
     │
     ▼
Search / AI / Performance Processing
     │
     ▼
Display / Save Result
```

The slide also shows the persistent data path:

```text
inventory.txt
     ⇅
InventorySystem
     ⇅
Product Objects
     ⇅
Search / AI / Performance
```

---

## Slide 5 — Screenshots

The presentation contains real output from tested application builds.

Screenshots demonstrate:

- Inventory display and binary search
- AI Restock Recommendation Assistant
- 250,000-record C++ performance benchmark

These show the application evolving through multiple course modules.

---

## Slide 6 — How to Use the Application

The user guide is presented in four steps:

```text
1. Start the program
2. Choose a menu action
3. Enter validated data
4. Review the result
```

The slide also includes the Inventory Manager menu.

---

## Slide 7 — C++ Features Used

The presentation groups the C++ concepts into:

### Core Programming

- `main()`
- Strings
- Functions
- Loops
- `switch/case`
- Console I/O

### Object-Oriented Design

- Classes
- Objects
- Encapsulation
- Getters
- Inheritance
- Virtual functions

### Data & Algorithms

- Arrays
- Vectors
- Pointers
- Sorted insertion
- Binary search

### Reliability

- Input validation
- Duplicate protection
- AI-result validation

### Storage & Memory

- `ifstream`
- `ofstream`
- Persistent text files
- Dynamic memory

### AI & Performance

- AI-style recommendation layer
- `std::chrono`
- Large-scale scoring

---

## Slide 8 — Challenges & Lessons Learned

Challenges documented include:

| Challenge | Lesson Learned |
|---|---|
| Invalid input | Centralize validation and provide safe retries |
| Fast record lookup | Keep SKUs sorted for binary search |
| Data disappearing at exit | Add persistent file storage |
| Access control | Separate role permissions |
| Adding AI safely | Validate AI output before trusting it |
| Scaling computation | Benchmark performance instead of assuming speed |

---

## Slide 9 — Future Improvements

Future ideas include:

- Database storage
- Graphical interface
- Barcode / QR input
- Live AI service
- Inventory analytics
- Additional user roles

The final slide emphasizes what makes the project unique:

```text
Fundamentals
    ↓
Object-Oriented Programming
    ↓
Validation
    ↓
Persistence
    ↓
AI-Oriented Features
    ↓
Performance Analysis
```

---

# 📸 Screenshot Sources

The screenshots in the presentation were created from working program output
from the course project:

```text
Midway Project
├── Inventory records
└── Binary search

Module 09
└── AI Restock Recommendation Assistant

Module 12
└── 250,000-record performance benchmark
```

The presentation therefore demonstrates real tested behavior rather than only
conceptual mockups.

---

# 📁 Module Files

```text
Module11-Application-Showcase/
│
├── README.md
└── Inventory-Manager-Showcase.pptx
```

---

# ✅ Module 11 Checklist

- [x] 6–10 slide presentation created
- [x] Application name included
- [x] Problem explained
- [x] Target user identified
- [x] Key features included
- [x] Data-flow diagram included
- [x] Application screenshots included
- [x] How-to-use guide included
- [x] C++ features documented
- [x] Challenges documented
- [x] Lessons learned documented
- [x] Future improvements documented
- [x] Project uniqueness explained
- [x] Presentation visually reviewed
- [x] 16:9 slide layout verified
- [x] Presentation uploaded to course repository
- [x] Module 11 completed in repository

---

# 🎯 Module 11 Status

```text
Module:              11
Topic:               Showcase Your Application

Presentation:        Complete
Slides:              9
Required Sections:   Included
Screenshots:          Included
Data Flow:            Included
How-To Guide:         Included
Challenges:           Included
Future Improvements: Included
Visual QA:            Passed
Final Verification:   Passed

GitHub Upload:        Complete
Status:               ✅ Complete
```

---

# 🔗 Links

**Developer**  
[John Saldivar](https://github.com/johnsaldivar)

**Course Repository**  
[CPlusPlus-Application-Design](https://github.com/johnsaldivar/CPlusPlus-Application-Design)

**Application**  
Inventory Manager

**Presentation**  
`Inventory-Manager-Showcase.pptx`

---

<div align="center">

## 📦 Inventory Manager

### Module 11 — Showcase Your Application

**John Saldivar**

![Slides](https://img.shields.io/badge/Slides-9-purple?style=for-the-badge)
![Screenshots](https://img.shields.io/badge/Screenshots-Real%20Program%20Output-success?style=for-the-badge)
![Status](https://img.shields.io/badge/Module-Complete-success?style=for-the-badge)

**Build → Test → Improve → Connect**

</div>
