<div align="center">

# ⚡ Module 12 — C++ & AI

### 📦 Inventory Manager — Performance-Focused AI Support Layer

[![Module](https://img.shields.io/badge/Module-12-4C8BF5?style=for-the-badge)](./)
[![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Research](https://img.shields.io/badge/AI%20System-llama.cpp-purple?style=for-the-badge)](https://github.com/ggml-org/llama.cpp)
[![Feature](https://img.shields.io/badge/Performance-Bulk%20Risk%20Scoring-orange?style=for-the-badge)](#)
[![Benchmark](https://img.shields.io/badge/Benchmark-250K%20Records-success?style=for-the-badge)](#)
[![Status](https://img.shields.io/badge/Status-Complete-success?style=for-the-badge)](#)

**Author:** [John Saldivar](https://github.com/johnsaldivar)

**Build → Test → Improve → Connect**

</div>

---

# 📖 Overview

Module 12 explores why C++ remains important in modern artificial-intelligence
systems and where a performance-focused C++ layer can fit inside a larger
application.

For the research portion of this assignment, this module examines
**llama.cpp**, an open-source LLM/VLM inference project implemented in C/C++.
Its official project documentation emphasizes high-performance inference across
many hardware platforms, including CPU and GPU backends, hardware-specific
optimizations, and quantization techniques that reduce memory use and can speed
up inference.

For the application portion of the assignment, the Inventory Manager adds a
**high-speed bulk restock-risk scoring feature** and a benchmark that processes
large collections of Product records.

The performance feature demonstrates where C++ would be valuable if the
Inventory Manager grew from a small classroom project into a system containing
hundreds of thousands or millions of records or a local AI inference layer.

---

# ✅ Assignment Requirements

The Module 12 assignment asks the student to:

1. Research one AI system or product that uses C++.
2. Identify what C++ contributes to that AI system.
3. Add a performance-focused feature to the current application **or** explain
   where C++ would be valuable if the application became much larger.
4. Connect the work to the larger application.

This project implements both the research and application-development parts.

| Assignment Requirement | Inventory Manager Implementation |
|---|---|
| Research an AI system using C++ | `llama.cpp` |
| Identify C++ contribution | Inference performance, hardware optimization, memory control, quantization/backends |
| Add performance feature | High-speed restock-risk scoring |
| Demonstrate larger-scale value | 250,000-record benchmark |
| Measure performance | `std::chrono` |
| Use efficient storage | `std::vector<Product>` with `reserve()` |
| Avoid unnecessary copying | `const Product&` references |
| Connect to prior AI work | Performance layer extends Module 9 restock recommendation idea |
| Connect to Inventory Manager | Uses real `Product` objects and inventory-oriented scoring |

---

# 🔬 AI System Researched — llama.cpp

The AI system selected for this module is **llama.cpp**.

Official project:

[ggml-org/llama.cpp](https://github.com/ggml-org/llama.cpp)

The project describes itself as LLM/VLM inference in C/C++ and focuses on
running models efficiently on a wide range of hardware.

Important capabilities documented by the project include:

- Plain C/C++ implementation
- Apple Silicon optimization
- CPU instruction-set support such as AVX/AVX2/AVX512/AMX
- Quantized model formats designed to reduce memory use and improve inference
  efficiency
- CUDA support for NVIDIA GPUs
- HIP support for AMD GPUs
- Vulkan and SYCL backends
- CPU/GPU hybrid inference
- Local and cloud inference

---

# ⚙️ What C++ Contributes to llama.cpp

C++ is valuable in llama.cpp because model inference is performance-sensitive.

A large language model may need to perform very large amounts of numerical work
while also managing limited CPU memory, GPU memory, and data movement.

C/C++ provides several advantages for that kind of system.

## 1. Performance

Compiled C++ code can execute performance-critical numerical operations with
very little runtime overhead.

```text
Model Data
    │
    ▼
C/C++ Inference Runtime
    │
    ▼
Optimized Computation
    │
    ▼
Generated Output
```

---

## 2. Hardware-Specific Optimization

llama.cpp supports different hardware backends and processor features.

Examples documented by the project include:

```text
CPU
├── ARM / Apple Silicon
├── AVX
├── AVX2
├── AVX512
└── AMX

GPU / Accelerators
├── CUDA
├── HIP
├── Metal
├── Vulkan
└── SYCL
```

This allows the lower-level implementation to take advantage of the hardware
available on the computer.

---

## 3. Memory Control

AI models can require large amounts of memory.

C++ is useful when developers need detailed control over:

- Memory allocation
- Data layout
- Buffers
- CPU/GPU transfers
- Object lifetime
- Resource cleanup

This becomes increasingly important as models and datasets become larger.

---

## 4. Quantization

The official llama.cpp documentation describes multiple quantization levels.

Quantization can represent model values using fewer bits, reducing model memory
requirements and often improving inference efficiency.

Conceptually:

```text
Large Model
    │
    ▼
Quantization
    │
    ▼
Lower Memory Requirement
    │
    ▼
Faster / More Practical Local Inference
```

---

# 🤖 Connection to Module 9

Module 9 added an **AI Restock Recommendation Assistant** prototype.

That module focused primarily on:

```text
Inventory Data
      │
      ▼
AI-Oriented Analysis
      │
      ▼
Recommendation
```

Module 12 asks a different question:

> What happens when the amount of data becomes much larger and performance
> starts to matter?

The new Module 12 feature therefore focuses on the performance layer underneath
that type of analysis.

```text
Small Inventory
     │
     ▼
Module 9 AI Prototype
     │
     ▼
Restock Recommendation

Large Inventory
     │
     ▼
Module 12 C++ Performance Layer
     │
     ▼
Fast Bulk Scoring / Preprocessing
     │
     ▼
Future AI Model or Recommendation Layer
```

---

# ⚡ Performance-Focused Feature

The Inventory Manager now contains a **high-speed restock-risk scoring system**.

The scoring function accepts a Product by constant reference:

```cpp
RiskResult calculateRestockRisk(
    const Product& product
) const;
```

Using a reference avoids copying the Product object every time it is scored.

The function calculates a simple risk score from:

```text
Quantity
Price
```

and returns a classification.

---

# 📊 Risk Scoring Rules

The prototype begins with the current quantity.

```text
Quantity 0–2     → high risk
Quantity 3–5     → elevated risk
Quantity 6–10    → moderate risk
Quantity 11+     → low risk
```

Higher-priced Products with low quantities receive additional risk points.

The final result is classified as:

| Score | Classification |
|---:|---|
| `75–100` | `CRITICAL` |
| `55–74` | `RESTOCK SOON` |
| `30–54` | `MONITOR` |
| `0–29` | `HEALTHY` |

---

# 🧠 Fast Scoring Function

The performance-focused logic is intentionally small and predictable.

```cpp
RiskResult PerformanceAnalyzer::calculateRestockRisk(
    const Product& product
) const
{
    int score = 0;

    const int quantity = product.getQuantity();
    const double price = product.getPrice();

    // Score inventory risk...

    return result;
}
```

A future AI system could use this type of C++ function for:

- Fast preprocessing
- Feature generation
- Filtering
- Ranking
- Rule enforcement
- Post-processing model output
- Local inference support

---

# 📦 Sample Inventory

Module 12 contains a small sample inventory:

```text
1001 — Brake Pads      — Qty 2  — $79.99
1002 — Oil Filter      — Qty 10 — $8.99
1005 — Air Filter      — Qty 4  — $14.49
1010 — Spark Plugs     — Qty 15 — $6.25
1015 — Battery         — Qty 3  — $149.99
```

The sample intentionally contains Products with different quantities and prices
so multiple risk classifications are visible.

---

# 🧪 Example Risk Results

```text
==============================================================
             HIGH-SPEED RESTOCK RISK SCORING
==============================================================
SKU     Product                 Qty       Score       Classification
--------------------------------------------------------------
1001    Brake Pads              2         88          CRITICAL
1002    Oil Filter              10        35          MONITOR
1005    Air Filter              4         60          RESTOCK SOON
1010    Spark Plugs             15        10          HEALTHY
1015    Battery                 3         75          CRITICAL
```

---

# 🚀 Large Inventory Benchmark

The performance demonstration creates a much larger simulated inventory.

```cpp
analyzer.runLargeInventoryBenchmark(250000);
```

The benchmark performs the following steps:

```text
Generate 250,000 Products
          │
          ▼
Store Products in std::vector
          │
          ▼
Score Every Product
          │
          ▼
Count Critical Records
          │
          ▼
Measure Elapsed Time
          │
          ▼
Calculate Approximate Throughput
```

---

# ⏱️ Performance Measurement

The application uses the C++ `<chrono>` library.

```cpp
const auto start =
    std::chrono::steady_clock::now();

// Bulk scoring loop

const auto end =
    std::chrono::steady_clock::now();
```

The elapsed time is converted to milliseconds.

The program also reports approximate records processed per second.

---

# 📈 Example Benchmark Output

One development test produced output similar to:

```text
==============================================================
              LARGE INVENTORY PERFORMANCE TEST
==============================================================
Generating 250000 Product records...
Records scored:       250000
Critical records:     43949
Combined score:       7732333
Scoring time:         10.733 ms
Approx. throughput:   23292994 records/second
```

> Benchmark results depend on the computer, compiler, optimization flags, and
> other processes running on the system. The exact numbers are not expected to
> be identical on every machine.

The important part of the assignment is that the application contains a real,
measurable performance-focused feature.

---

# 💾 Efficient Container Allocation

The benchmark uses:

```cpp
std::vector<Product> products;
products.reserve(recordCount);
```

`reserve()` allocates enough vector capacity before the generation loop.

Without pre-allocation, a vector may need to repeatedly increase its capacity
as more Products are inserted.

The design demonstrates awareness that memory allocation can affect
performance.

---

# 🔗 Constant References

The application frequently uses:

```cpp
const Product& product
```

instead of passing Product objects by value.

This is useful because it:

- Avoids unnecessary object copying
- Reduces temporary allocations/copies
- Makes it clear that the function does not modify the Product

Example:

```cpp
for (const Product& product : products)
{
    const RiskResult result =
        calculateRestockRisk(product);
}
```

---

# 🧩 Where C++ Would Matter in a Larger Inventory Manager

If the Inventory Manager grew substantially, C++ could be useful in several
performance-sensitive areas.

## Large Inventory Collections

```text
10 Products
     ↓
1,000 Products
     ↓
250,000 Products
     ↓
Millions of Products
```

Efficient memory use and fast loops become increasingly important as the number
of records grows.

---

## AI Preprocessing

Before sending data to an AI model, C++ could rapidly:

- Normalize numerical values
- Filter irrelevant records
- Generate features
- Rank Products
- Aggregate inventory statistics
- Prepare model input buffers

---

## Local AI Inference

If a future Inventory Manager ran a local model, a C++ inference layer could
sit beneath the application interface.

```text
Inventory Manager UI
        │
        ▼
Application Logic
        │
        ▼
C++ Performance Layer
        │
        ▼
Local AI Inference Runtime
        │
        ▼
CPU / GPU
```

This is similar to the general role C/C++ plays in projects such as llama.cpp.

---

## Real-Time Processing

For systems receiving inventory events continuously, C++ could handle:

```text
Barcode Scans
Supplier Updates
Warehouse Sensors
Sales Transactions
Inventory Events
        │
        ▼
High-Speed Processing
        │
        ▼
AI / Analytics Layer
```

---

# 🐍 C++ and Higher-Level Languages

Module 12 explains that AI systems often use multiple languages.

One possible architecture could be:

```text
Python
Experimentation / Orchestration
        │
        ▼
API / Binding Layer
        │
        ▼
C++
Performance-Critical Computation
        │
        ▼
CPU / GPU
```

Python can remain useful for model experimentation and orchestration while C++
handles computationally intensive or memory-sensitive work.

The languages do not need to compete; they can serve different layers of the
same system.

---

# 🏗️ Module 12 Architecture

```text
                    INVENTORY MANAGER
                           │
             ┌─────────────┴─────────────┐
             │                           │
             ▼                           ▼
          Product               PerformanceAnalyzer
             │                           │
             │                  ┌────────┴────────┐
             │                  │                 │
             ▼                  ▼                 ▼
       Inventory Data      Risk Scoring       Benchmark
                                │                 │
                                ▼                 ▼
                         RiskResult          std::chrono
                                │                 │
                                └────────┬────────┘
                                         │
                                         ▼
                                Performance Layer
                                         │
                                         ▼
                                  Future AI System
```

---

# 🖥️ Application Menu

```text
=============================================
                  MAIN MENU
=============================================
1. View Sample Inventory
2. Run High-Speed Restock Risk Scoring
3. Benchmark 250,000 Inventory Records
4. View C++ & AI Research Summary
5. Exit
```

---

# 🔄 Application Flow

```text
                    Program Starts
                          │
                          ▼
                        main()
                          │
                          ▼
                Create Sample Products
                          │
                          ▼
                PerformanceAnalyzer
                          │
                          ▼
                       Main Menu
                          │
       ┌──────────────────┼────────────────────┐
       │                  │                    │
       ▼                  ▼                    ▼
 View Inventory      Score Inventory      Benchmark 250K
                           │                    │
                           ▼                    ▼
                    calculateRisk()       std::chrono
                           │                    │
                           ▼                    ▼
                      RiskResult          Performance Data
       
       Fourth option → C++ & AI Research Summary
```

---

# 🔗 Connection to Previous Modules

The Inventory Manager continues to grow across the course.

```text
Module 01
Development Environment
        │
        ▼
Module 02
Menus & Application Flow
        │
        ▼
Module 03
Variables & Input/Output
        │
        ▼
Module 04
Datasets, Arrays & Pointers
        │
        ▼
Module 05
Records, Headers & Functions
        │
        ▼
Module 06
Classes & Objects
        │
        ▼
Module 07
Security, Roles & Binary Search
        │
        ▼
Module 08
Input Validation & Protecting Data
        │
        ▼
Module 09
AI Restock Recommendation Prototype
        │
        ▼
Modules 10–11
Skipped for now / pending
        │
        ▼
Module 12
C++ Performance Layer for AI-Oriented Work
```

Modules 10 and 11 are intentionally left pending/skipped for now in the repository rather than
being marked complete.

---

# 📁 Module Files

```text
Module12-Cpp-and-AI/
│
├── README.md
├── main.cpp
├── Product.h
├── Product.cpp
├── PerformanceAnalyzer.h
└── PerformanceAnalyzer.cpp
```

## `main.cpp`

Contains:

- Program entry point
- Menu
- Input validation
- Sample Product creation
- Performance feature selection
- Benchmark selection
- Research-summary selection

## `Product.h` / `Product.cpp`

Contain:

- Product class
- SKU
- Name
- Quantity
- Price
- Getter functions

## `PerformanceAnalyzer.h` / `PerformanceAnalyzer.cpp`

Contain:

- `RiskResult`
- Fast restock-risk scoring
- Sample scoring display
- Large simulated inventory generation
- 250,000-record benchmark
- `std::chrono` measurement
- Throughput calculation
- C++ & AI research summary

---

# 🧪 Testing

Module 12 was tested successfully in the final student environment. The inventory display, risk scoring, 250,000-record benchmark, research summary, invalid-input retry behavior, and normal exit all worked as expected.

The Module 12 prototype was compiled with warnings enabled and tested.

## Build Tests

- [x] `main.cpp` compiles
- [x] `Product.cpp` compiles
- [x] `PerformanceAnalyzer.cpp` compiles
- [x] Multi-file application links successfully
- [x] No compile warnings detected during development test
- [x] Application runs without runtime errors

## Menu Tests

- [x] View Inventory works
- [x] Risk Scoring works
- [x] Large Inventory Benchmark works
- [x] Research Summary works
- [x] Exit works
- [x] Nonnumeric menu input is rejected
- [x] Invalid menu input allows retry

## Performance Tests

- [x] `CRITICAL` classification produced
- [x] `RESTOCK SOON` classification produced
- [x] `MONITOR` classification produced
- [x] `HEALTHY` classification produced
- [x] 250,000 Product records generated
- [x] All 250,000 records scored
- [x] Elapsed time measured with `std::chrono`
- [x] Approximate throughput calculated
- [x] Critical record count calculated

---

# ✅ Module 12 Checklist

- [x] One real AI system researched
- [x] AI system uses C/C++
- [x] C++ contribution explained
- [x] Performance role explained
- [x] Memory-control role explained
- [x] Hardware-optimization role explained
- [x] Quantization discussed
- [x] Connection to Inventory Manager documented
- [x] Performance-focused application feature added
- [x] High-speed risk-scoring function created
- [x] `RiskResult` structure created
- [x] Large simulated inventory implemented
- [x] 250,000-record benchmark implemented
- [x] `std::chrono` timing implemented
- [x] Throughput calculation implemented
- [x] `std::vector::reserve()` used
- [x] Constant references used to avoid unnecessary copying
- [x] Invalid menu input handled
- [x] Program compiled successfully in development test
- [x] Program tested successfully in development test
- [x] Program tested on final student environment
- [x] Module 12 files uploaded to GitHub
- [x] Module 12 completed in repository

---

# 🎉 Module 12 Status

```text
Module:                   12
Topic:                    C++ & AI

Research System:          llama.cpp
Performance Feature:      Bulk Restock-Risk Scoring
Benchmark Size:           250,000 Product Records
Build:                    Successful
Final Testing:            Passed
Invalid Input Testing:    Passed
Performance Benchmark:    Passed
Research Summary:         Complete
GitHub Upload:            Complete
Status:                   ✅ Complete
```

---

# ▶️ Building & Running

Compile all implementation files:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic \
main.cpp Product.cpp PerformanceAnalyzer.cpp \
-o inventory_manager
```

### Windows

```bash
inventory_manager.exe
```

### macOS / Linux

```bash
./inventory_manager
```

---

# 🧾 Recommended Final Test

Before marking Module 12 complete, run:

```text
1
2
3
4
abc
5
```

Verify:

```text
1 → Sample inventory appears
2 → Risk classifications appear
3 → 250,000-record benchmark completes
4 → llama.cpp research summary appears
abc → Invalid input error appears and retries
5 → Application exits normally
```

---

# 🚀 Future Development

A future Inventory Manager could combine the work from Modules 9 and 12.

```text
Inventory Database
        │
        ▼
C++ High-Speed Preprocessing
        │
        ▼
C++ / Local AI Inference Runtime
        │
        ▼
AI Recommendation
        │
        ▼
Validation / Business Rules
        │
        ▼
Inventory User
```

Possible future features include:

- Real local-model integration
- Demand forecasting
- Batch AI inference
- GPU acceleration
- Parallel Product scoring
- Multithreading
- SIMD optimization
- Database-backed inventory
- Real-time warehouse events
- Historical sales analysis

---

# 📚 Research Source

The research section is based primarily on the official llama.cpp project
README and build documentation maintained by the ggml-org project.

**Official project:**
[https://github.com/ggml-org/llama.cpp](https://github.com/ggml-org/llama.cpp)

The official documentation describes llama.cpp as an LLM/VLM inference project
in C/C++, documents hardware-specific CPU/GPU backends, and describes
quantization options intended to reduce memory use and improve inference
performance.

---

# 🔗 Links

**Developer**  
[John Saldivar](https://github.com/johnsaldivar)

**Course Repository**  
[CPlusPlus-Application-Design](https://github.com/johnsaldivar/CPlusPlus-Application-Design)

**Previous Completed Module**  
[Module 09 — Using AI to Expand Your Application](../Module09-AI-Application/)

**Modules 10–11**  
Skipped for now / pending

---

<div align="center">

## 📦 Inventory Manager

### Module 12 — C++ & AI

**Performance-Focused AI Support Layer**

**John Saldivar**

![C++](https://img.shields.io/badge/C%2B%2B-Performance-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![AI](https://img.shields.io/badge/Research-llama.cpp-purple?style=for-the-badge)
![Benchmark](https://img.shields.io/badge/Benchmark-250K%20Records-orange?style=for-the-badge)
![Architecture](https://img.shields.io/badge/Architecture-Performance%20Layer-success?style=for-the-badge)
![Status](https://img.shields.io/badge/Module-Complete-success?style=for-the-badge)

**Build → Test → Improve → Connect**

</div>
