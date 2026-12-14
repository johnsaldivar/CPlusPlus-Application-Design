#include "Product.h"

Product::Product()
    : sku(0), name(""), quantity(0), reorderPoint(0), targetStock(0), unitPrice(0.0)
{
}

Product::Product(int sku,
                 const std::string& name,
                 int quantity,
                 int reorderPoint,
                 int targetStock,
                 double unitPrice)
    : sku(sku),
      name(name),
      quantity(quantity),
      reorderPoint(reorderPoint),
      targetStock(targetStock),
      unitPrice(unitPrice)
{
}

int Product::getSku() const { return sku; }
const std::string& Product::getName() const { return name; }
int Product::getQuantity() const { return quantity; }
int Product::getReorderPoint() const { return reorderPoint; }
int Product::getTargetStock() const { return targetStock; }
double Product::getUnitPrice() const { return unitPrice; }

void Product::addStock(int amount)
{
    if (amount > 0)
    {
        quantity += amount;
    }
}
