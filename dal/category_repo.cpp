#include "category_repo.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

CategoryRepo::CategoryRepo(QSqlDatabase& db) : m_db(db) {}

std::vector<Category> CategoryRepo::getAll()
{
    std::vector<Category> result;
    QSqlQuery q(m_db);
    q.exec("SELECT id, name, description FROM categories ORDER BY id");
    while (q.next()) {
        result.emplace_back(q.value(0).toInt(),
                            q.value(1).toString(),
                            q.value(2).toString());
    }
    return result;
}

std::optional<Category> CategoryRepo::findById(int id)
{
    QSqlQuery q(m_db);
    q.prepare("SELECT id, name, description FROM categories WHERE id = :id");
    q.bindValue(":id", id);
    if (q.exec() && q.next()) {
        return Category(q.value(0).toInt(),
                        q.value(1).toString(),
                        q.value(2).toString());
    }
    return std::nullopt;
}

bool CategoryRepo::insert(Category& cat)
{
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO categories (name, description) VALUES (:name, :desc)");
    q.bindValue(":name", cat.name());
    q.bindValue(":desc", cat.description());
    if (!q.exec()) {
        qWarning() << "CategoryRepo::insert failed:" << q.lastError().text();
        return false;
    }
    cat.setCategoryId(q.lastInsertId().toInt());
    return true;
}

bool CategoryRepo::update(const Category& cat)
{
    QSqlQuery q(m_db);
    q.prepare("UPDATE categories SET name = :name, description = :desc WHERE id = :id");
    q.bindValue(":name", cat.name());
    q.bindValue(":desc", cat.description());
    q.bindValue(":id", cat.categoryId());
    if (!q.exec()) {
        qWarning() << "CategoryRepo::update failed:" << q.lastError().text();
        return false;
    }
    return true;
}

bool CategoryRepo::remove(int id)
{
    QSqlQuery q(m_db);
    q.prepare("DELETE FROM categories WHERE id = :id");
    q.bindValue(":id", id);
    return q.exec();
}
