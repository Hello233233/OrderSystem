#pragma once
#include <QSqlDatabase>
#include <vector>
#include <optional>
#include "domain/category.h"

class CategoryRepo {
public:
    explicit CategoryRepo(QSqlDatabase& db);

    std::vector<Category> getAll();
    std::optional<Category> findById(int id);
    bool insert(Category& cat);
    bool update(const Category& cat);
    bool remove(int id);

private:
    QSqlDatabase& m_db;
};
