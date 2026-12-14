#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

class Product
{
private:
    int sku;
    std::string name;
    int quantity;
    int reorderPoint;
    int targetStock;
    double unitPrice;

public:
    Product();
    Product(int sku,
            const std::string& name,
            int quantity,
            int reorderPoint,
            int targetStock,
            double unitPrice);

    int getSku() const;
    const std::string& getName() const;
    int getQuantity() const;
    int getReorderPoint() const;
    int getTargetStock() const;
    double getUnitPrice() const;

    void addStock(int amount);
};

#endif
