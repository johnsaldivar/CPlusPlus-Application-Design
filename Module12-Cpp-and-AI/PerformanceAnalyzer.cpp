#include "PerformanceAnalyzer.h"

#include <chrono>
#include <iomanip>
#include <iostream>

RiskResult PerformanceAnalyzer::calculateRestockRisk(
    const Product& product
) const
{
    // A small, predictable scoring function that represents the kind of
    // performance-critical preprocessing or inference-adjacent logic that
    // C++ can execute efficiently over large collections of data.

    int score = 0;
    const int quantity = product.getQuantity();
    const double price = product.getPrice();

    if (quantity <= 2)
    {
        score += 80;
    }
    else if (quantity <= 5)
    {
        score += 60;
    }
    else if (quantity <= 10)
    {
        score += 35;
    }
    else
    {
        score += 10;
    }

    // Give slightly more attention to expensive low-stock items.
    if (price >= 100.0 && quantity <= 5)
    {
        score += 15;
    }
    else if (price >= 50.0 && quantity <= 5)
    {
        score += 8;
    }

    if (score > 100)
    {
        score = 100;
    }

    RiskResult result;
    result.score = score;

    if (score >= 75)
    {
        result.classification = "CRITICAL";
    }
    else if (score >= 55)
    {
        result.classification = "RESTOCK SOON";
    }
    else if (score >= 30)
    {
        result.classification = "MONITOR";
    }
    else
    {
        result.classification = "HEALTHY";
    }

    return result;
}

void PerformanceAnalyzer::displaySampleScores(
    const std::vector<Product>& products
) const
{
    std::cout << "\n==============================================================\n";
    std::cout << "             HIGH-SPEED RESTOCK RISK SCORING\n";
    std::cout << "==============================================================\n";

    std::cout << std::left
              << std::setw(8) << "SKU"
              << std::setw(24) << "Product"
              << std::setw(10) << "Qty"
              << std::setw(12) << "Score"
              << "Classification\n";

    std::cout << "--------------------------------------------------------------\n";

    for (const Product& product : products)
    {
        RiskResult result = calculateRestockRisk(product);

        std::cout << std::left
                  << std::setw(8) << product.getSku()
                  << std::setw(24) << product.getName()
                  << std::setw(10) << product.getQuantity()
                  << std::setw(12) << result.score
                  << result.classification
                  << '\n';
    }
}

std::vector<Product> PerformanceAnalyzer::generateLargeInventory(
    std::size_t recordCount
) const
{
    std::vector<Product> products;
    products.reserve(recordCount);

    for (std::size_t i = 0; i < recordCount; ++i)
    {
        const int sku = 100000 + static_cast<int>(i);
        const int quantity = static_cast<int>((i * 7) % 26);
        const double price = 5.0 + static_cast<double>((i * 13) % 20000) / 100.0;

        products.emplace_back(
            sku,
            "Product-" + std::to_string(i + 1),
            quantity,
            price
        );
    }

    return products;
}

void PerformanceAnalyzer::runLargeInventoryBenchmark(
    std::size_t recordCount
) const
{
    std::cout << "\n==============================================================\n";
    std::cout << "              LARGE INVENTORY PERFORMANCE TEST\n";
    std::cout << "==============================================================\n";

    std::cout << "Generating " << recordCount << " Product records...\n";

    std::vector<Product> products = generateLargeInventory(recordCount);

    std::size_t criticalCount = 0;
    long long totalScore = 0;

    const auto start = std::chrono::steady_clock::now();

    for (const Product& product : products)
    {
        const RiskResult result = calculateRestockRisk(product);
        totalScore += result.score;

        if (result.classification == "CRITICAL")
        {
            ++criticalCount;
        }
    }

    const auto end = std::chrono::steady_clock::now();
    const std::chrono::duration<double, std::milli> elapsed = end - start;

    const double milliseconds = elapsed.count();
    const double seconds = milliseconds / 1000.0;
    const double throughput = seconds > 0.0
        ? static_cast<double>(recordCount) / seconds
        : 0.0;

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Records scored:       " << recordCount << '\n';
    std::cout << "Critical records:     " << criticalCount << '\n';
    std::cout << "Combined score:       " << totalScore << '\n';
    std::cout << "Scoring time:         " << milliseconds << " ms\n";

    std::cout << std::setprecision(0);
    std::cout << "Approx. throughput:   " << throughput
              << " records/second\n";

    std::cout << "\nNote: Benchmark results vary by computer and build settings.\n";
}

void PerformanceAnalyzer::showCppAIResearchSummary() const
{
    std::cout << "\n==============================================================\n";
    std::cout << "                    C++ & AI RESEARCH\n";
    std::cout << "==============================================================\n";

    std::cout << "AI system researched: llama.cpp\n\n";

    std::cout << "llama.cpp is an LLM/VLM inference project implemented in C/C++.\n";
    std::cout << "Its C++ layer helps provide fast local inference, hardware-specific\n";
    std::cout << "optimization, memory-efficient quantization, and support for CPU\n";
    std::cout << "and GPU backends.\n\n";

    std::cout << "Connection to the Inventory Manager:\n";
    std::cout << "If this application grew to millions of inventory records or used\n";
    std::cout << "a local AI model, C++ could efficiently handle preprocessing, bulk\n";
    std::cout << "risk scoring, memory-sensitive data structures, and the inference\n";
    std::cout << "runtime beneath a higher-level AI interface.\n";
}
