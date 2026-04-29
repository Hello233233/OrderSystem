#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QComboBox>
#include <QTextEdit>
#include "dal/category_repo.h"

class EditProductDialog : public QDialog {
    Q_OBJECT

public:
    explicit EditProductDialog(CategoryRepo& catRepo, QWidget* parent = nullptr);

    QString productName() const { return m_nameEdit->text().trimmed(); }
    double price() const { return m_priceSpin->value(); }
    int stock() const { return m_stockSpin->value(); }
    QString description() const { return m_descEdit->toPlainText().trimmed(); }
    int categoryId();

    void setProductName(const QString& v) { m_nameEdit->setText(v); }
    void setPrice(double v) { m_priceSpin->setValue(v); }
    void setStock(int v) { m_stockSpin->setValue(v); }
    void setDescription(const QString& v) { m_descEdit->setPlainText(v); }
    void setCategoryId(int v);

private slots:
    void onAccept();

private:
    QLineEdit* m_nameEdit;
    QDoubleSpinBox* m_priceSpin;
    QSpinBox* m_stockSpin;
    QComboBox* m_categoryCombo;
    QTextEdit* m_descEdit;
    CategoryRepo& m_catRepo;
};
