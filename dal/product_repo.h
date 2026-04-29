#pragma once
#include <QSqlDatabase>
#include <vector>
#include <optional>
#include "domain/product.h"

class ProductRepo {
public:
    explicit ProductRepo(QSqlDatabase& db);

    std::vector<Product> getAll();
    std::vector<Product> search(const QString& keyword);
    std::optional<Product> findById(int id);
    bool insert(Product& p);
    bool update(const Product& p);
    bool remove(int id);
    bool updateStock(int productId, int newStock);

private:
    QSqlDatabase& m_db;
};
