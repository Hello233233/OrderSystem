#include "product.h"

Product::Product(int id, const QString& name, double price, int stock,
                 const QString& description, int categoryId)
    : m_productId(id), m_name(name), m_price(price), m_stock(stock),
      m_description(description), m_categoryId(categoryId)
{
}
