#pragma once
#include <QString>

class Category {
public:
    Category() = default;
    Category(int id, const QString& name, const QString& description = "");

    int categoryId() const { return m_categoryId; }
    QString name() const { return m_name; }
    QString description() const { return m_description; }

    void setCategoryId(int id) { m_categoryId = id; }
    void setName(const QString& v) { m_name = v; }
    void setDescription(const QString& v) { m_description = v; }

private:
    int m_categoryId = 0;
    QString m_name;
    QString m_description;
};
