#ifndef INVENTORYSYSTEM_H
#define INVENTORYSYSTEM_H

#include <vector>
#include "Product.h"

class InventorySystem
{
private:
    std::vector<Product> products;

public:
    InventorySystem();

    void seedData();
    void displayInventory() const;

    Product* findBySku(int sku);
    const Product* findBySku(int sku) const;

    std::vector<const Product*> getLowStockProducts() const;
};

#endif
