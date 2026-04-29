#pragma once
#include <QMainWindow>
#include <QTableWidget>
#include <QComboBox>
#include <QTabWidget>

class ProductRepo;
class CategoryRepo;
class OrderRepo;
class OrderManager;

class AdminWindow : public QMainWindow {
    Q_OBJECT

public:
    AdminWindow(ProductRepo& productRepo, CategoryRepo& catRepo,
                OrderRepo& orderRepo, OrderManager& orderManager,
                QWidget* parent = nullptr);

private slots:
    void loadProducts();
    void onAddProduct();
    void onEditProduct();
    void onDeleteProduct();
    void loadAllOrders();
    void onConfirmOrder();
    void onShipOrder();
    void onCancelOrderAdmin();
    void onFilterOrders();
    void loadStockView();

private:
    ProductRepo& m_productRepo;
    CategoryRepo& m_catRepo;
    OrderRepo& m_orderRepo;
    OrderManager& m_orderManager;

    QTabWidget* m_tabWidget;
    QTableWidget* m_productTable;
    QTableWidget* m_orderTable;
    QTableWidget* m_stockTable;
    QComboBox* m_statusFilter;
};
