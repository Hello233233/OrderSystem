#pragma once
#include <QString>

class Product {
public:
    Product() = default;
    Product(int id, const QString& name, double price, int stock,
            const QString& description = "", int categoryId = 0);

    int productId() const { return m_productId; }
    QString name() const { return m_name; }
    double price() const { return m_price; }
    int stock() const { return m_stock; }
    QString description() const { return m_description; }
    int categoryId() const { return m_categoryId; }

    void setProductId(int id) { m_productId = id; }
    void setName(const QString& v) { m_name = v; }
    void setPrice(double v) { m_price = v; }
    void setStock(int v) { m_stock = v; }
    void setDescription(const QString& v) { m_description = v; }
    void setCategoryId(int v) { m_categoryId = v; }

private:
    int m_productId = 0;
    QString m_name;
    double m_price = 0.0;
    int m_stock = 0;
    QString m_description;
    int m_categoryId = 0;
};
