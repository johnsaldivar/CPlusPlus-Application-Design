#include "InventorySystem.h"

#include <iomanip>
#include <iostream>

InventorySystem::InventorySystem()
{
    seedData();
}

void InventorySystem::seedData()
{
    products.clear();
    products.emplace_back(1001, "Brake Pads", 2, 5, 15, 39.99);
    products.emplace_back(1002, "Oil Filter", 12, 5, 20, 8.99);
    products.emplace_back(1005, "Air Filter", 4, 6, 18, 14.49);
    products.emplace_back(1010, "Spark Plugs", 15, 8, 24, 6.25);
    products.emplace_back(1015, "Engine Cleaner", 3, 5, 12, 12.50);
}

void InventorySystem::displayInventory() const
{
    std::cout << "\n================================================================================\n";
    std::cout << "                              INVENTORY RECORDS\n";
    std::cout << "================================================================================\n";
    std::cout << std::left
              << std::setw(8)  << "SKU"
              << std::setw(22) << "Product"
              << std::setw(10) << "Qty"
              << std::setw(14) << "Reorder Pt"
              << std::setw(14) << "Target"
              << std::setw(10) << "Price" << '\n';
    std::cout << "--------------------------------------------------------------------------------\n";

    for (const Product& product : products)
    {
        std::cout << std::left
                  << std::setw(8)  << product.getSku()
                  << std::setw(22) << product.getName()
                  << std::setw(10) << product.getQuantity()
                  << std::setw(14) << product.getReorderPoint()
                  << std::setw(14) << product.getTargetStock()
                  << "$" << std::fixed << std::setprecision(2)
                  << product.getUnitPrice() << '\n';
    }
}

Product* InventorySystem::findBySku(int sku)
{
    for (Product& product : products)
    {
        if (product.getSku() == sku)
        {
            return &product;
        }
    }
    return nullptr;
}

const Product* InventorySystem::findBySku(int sku) const
{
    for (const Product& product : products)
    {
        if (product.getSku() == sku)
        {
            return &product;
        }
    }
    return nullptr;
}

std::vector<const Product*> InventorySystem::getLowStockProducts() const
{
    std::vector<const Product*> result;

    for (const Product& product : products)
    {
        if (product.getQuantity() <= product.getReorderPoint())
        {
            result.push_back(&product);
        }
    }

    return result;
}
