#include "product_repo.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

ProductRepo::ProductRepo(QSqlDatabase& db) : m_db(db) {}

std::vector<Product> ProductRepo::getAll()
{
    std::vector<Product> result;
    QSqlQuery q(m_db);
    q.exec("SELECT id, name, price, stock, description, category_id FROM products ORDER BY id");
    while (q.next()) {
        result.emplace_back(q.value(0).toInt(), q.value(1).toString(),
                            q.value(2).toDouble(), q.value(3).toInt(),
                            q.value(4).toString(), q.value(5).toInt());
    }
    return result;
}

std::vector<Product> ProductRepo::search(const QString& keyword)
{
    std::vector<Product> result;
    QSqlQuery q(m_db);
    q.prepare("SELECT id, name, price, stock, description, category_id FROM products "
              "WHERE name LIKE :kw OR description LIKE :kw2 ORDER BY id");
    QString pattern = "%" + keyword + "%";
    q.bindValue(":kw", pattern);
    q.bindValue(":kw2", pattern);
    q.exec();
    while (q.next()) {
        result.emplace_back(q.value(0).toInt(), q.value(1).toString(),
                            q.value(2).toDouble(), q.value(3).toInt(),
                            q.value(4).toString(), q.value(5).toInt());
    }
    return result;
}

std::optional<Product> ProductRepo::findById(int id)
{
    QSqlQuery q(m_db);
    q.prepare("SELECT id, name, price, stock, description, category_id FROM products WHERE id = :id");
    q.bindValue(":id", id);
    if (q.exec() && q.next()) {
        return Product(q.value(0).toInt(), q.value(1).toString(),
                       q.value(2).toDouble(), q.value(3).toInt(),
                       q.value(4).toString(), q.value(5).toInt());
    }
    return std::nullopt;
}

bool ProductRepo::insert(Product& p)
{
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO products (name, price, stock, description, category_id) "
              "VALUES (:name, :price, :stock, :desc, :cat)");
    q.bindValue(":name", p.name());
    q.bindValue(":price", p.price());
    q.bindValue(":stock", p.stock());
    q.bindValue(":desc", p.description());
    q.bindValue(":cat", p.categoryId());
    if (!q.exec()) {
        qWarning() << "ProductRepo::insert failed:" << q.lastError().text();
        return false;
    }
    p.setProductId(q.lastInsertId().toInt());
    return true;
}

bool ProductRepo::update(const Product& p)
{
    QSqlQuery q(m_db);
    q.prepare("UPDATE products SET name = :name, price = :price, stock = :stock, "
              "description = :desc, category_id = :cat WHERE id = :id");
    q.bindValue(":name", p.name());
    q.bindValue(":price", p.price());
    q.bindValue(":stock", p.stock());
    q.bindValue(":desc", p.description());
    q.bindValue(":cat", p.categoryId());
    q.bindValue(":id", p.productId());
    if (!q.exec()) {
        qWarning() << "ProductRepo::update failed:" << q.lastError().text();
        return false;
    }
    return true;
}

bool ProductRepo::remove(int id)
{
    QSqlQuery q(m_db);
    q.prepare("DELETE FROM products WHERE id = :id");
    q.bindValue(":id", id);
    return q.exec();
}

bool ProductRepo::updateStock(int productId, int newStock)
{
    QSqlQuery q(m_db);
    q.prepare("UPDATE products SET stock = :stock WHERE id = :id");
    q.bindValue(":stock", newStock);
    q.bindValue(":id", productId);
    if (!q.exec()) {
        qWarning() << "ProductRepo::updateStock failed:" << q.lastError().text();
        return false;
    }
    return true;
}
