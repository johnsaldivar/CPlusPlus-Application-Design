#include "Product.h"

Product::Product()
    : sku(0), name(""), quantity(0), price(0.0)
{
}

Product::Product(
    int sku,
    const std::string& name,
    int quantity,
    double price
)
    : sku(sku), name(name), quantity(quantity), price(price)
{
}

int Product::getSku() const
{
    return sku;
}

const std::string& Product::getName() const
{
    return name;
}

int Product::getQuantity() const
{
    return quantity;
}

double Product::getPrice() const
{
    return price;
}
