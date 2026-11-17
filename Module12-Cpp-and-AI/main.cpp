#include <iostream>
#include <limits>
#include <vector>

#include "PerformanceAnalyzer.h"
#include "Product.h"

int readMenuChoice()
{
    int choice;

    while (true)
    {
        std::cout << "Select an option: ";

        if (std::cin >> choice && choice >= 1 && choice <= 5)
        {
            return choice;
        }

        std::cout << "Invalid input. Please enter a number from 1 to 5.\n";
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );
    }
}

std::vector<Product> createSampleInventory()
{
    return {
        Product(1001, "Brake Pads", 2, 79.99),
        Product(1002, "Oil Filter", 10, 8.99),
        Product(1005, "Air Filter", 4, 14.49),
        Product(1010, "Spark Plugs", 15, 6.25),
        Product(1015, "Battery", 3, 149.99)
    };
}

void displayInventory(const std::vector<Product>& products)
{
    std::cout << "\n================ SAMPLE INVENTORY ================\n";

    for (const Product& product : products)
    {
        std::cout << "SKU: " << product.getSku()
                  << " | " << product.getName()
                  << " | Qty: " << product.getQuantity()
                  << " | Price: $" << product.getPrice()
                  << '\n';
    }
}

int main()
{
    const std::vector<Product> products = createSampleInventory();
    PerformanceAnalyzer analyzer;

    std::cout << "=============================================\n";
    std::cout << "       INVENTORY MANAGER - MODULE 12\n";
    std::cout << "=============================================\n";
    std::cout << "C++ & AI: Performance-Focused Application Design\n";

    int choice = 0;

    do
    {
        std::cout << "\n=============================================\n";
        std::cout << "                  MAIN MENU\n";
        std::cout << "=============================================\n";
        std::cout << "1. View Sample Inventory\n";
        std::cout << "2. Run High-Speed Restock Risk Scoring\n";
        std::cout << "3. Benchmark 250,000 Inventory Records\n";
        std::cout << "4. View C++ & AI Research Summary\n";
        std::cout << "5. Exit\n";

        choice = readMenuChoice();

        switch (choice)
        {
            case 1:
                displayInventory(products);
                break;

            case 2:
                analyzer.displaySampleScores(products);
                break;

            case 3:
                analyzer.runLargeInventoryBenchmark(250000);
                break;

            case 4:
                analyzer.showCppAIResearchSummary();
                break;

            case 5:
                std::cout << "\nClosing Module 12 prototype...\n";
                break;
        }

    } while (choice != 5);

    return 0;
}
