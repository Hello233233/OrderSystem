#pragma once
#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QLabel>
#include <QTabWidget>
#include <QPushButton>
#include <QSpinBox>
#include <vector>
#include <utility>

class ProductRepo;
class OrderRepo;
class OrderManager;
class UserRepo;

class CustomerWindow : public QMainWindow {
    Q_OBJECT

public:
    CustomerWindow(int userId, ProductRepo& productRepo,
                   OrderRepo& orderRepo, OrderManager& orderManager,
                   UserRepo& userRepo, QWidget* parent = nullptr);

private slots:
    void loadProducts();
    void onSearch();
    void onAddToCart();
    void onSubmitOrder();
    void loadMyOrders();
    void onCancelOrder();

private:
    int m_userId;
    ProductRepo& m_productRepo;
    OrderRepo& m_orderRepo;
    OrderManager& m_orderManager;
    UserRepo& m_userRepo;

    QTabWidget* m_tabWidget;
    QTableWidget* m_productTable;
    QLineEdit* m_searchEdit;
    QTableWidget* m_cartTable;
    QLabel* m_cartTotalLabel;
    QTableWidget* m_orderTable;
    std::vector<std::pair<int, int>> m_cartItems;
};
