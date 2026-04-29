#pragma once
#include <QDialog>
#include <QTableWidget>
#include <QLabel>
#include <vector>
#include <utility>

class ProductRepo;

class ConfirmOrderDialog : public QDialog {
    Q_OBJECT

public:
    ConfirmOrderDialog(const std::vector<std::pair<int, int>>& items,
                       ProductRepo& productRepo, QWidget* parent = nullptr);

private:
    ProductRepo& m_productRepo;
    QTableWidget* m_table;
    QLabel* m_totalLabel;
};
