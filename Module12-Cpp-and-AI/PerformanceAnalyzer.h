#ifndef PERFORMANCEANALYZER_H
#define PERFORMANCEANALYZER_H

#include <cstddef>
#include <string>
#include <vector>
#include "Product.h"

struct RiskResult
{
    int score;
    std::string classification;
};

class PerformanceAnalyzer
{
public:
    RiskResult calculateRestockRisk(const Product& product) const;
    void displaySampleScores(const std::vector<Product>& products) const;
    void runLargeInventoryBenchmark(std::size_t recordCount) const;
    void showCppAIResearchSummary() const;

private:
    std::vector<Product> generateLargeInventory(std::size_t recordCount) const;
};

#endif
