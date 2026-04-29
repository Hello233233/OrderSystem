#include "customer_window.h"
#include "dal/product_repo.h"
#include "dal/order_repo.h"
#include "dal/user_repo.h"
#include "domain/order_manager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>
#include <QGroupBox>
#include <QSplitter>

CustomerWindow::CustomerWindow(int userId, ProductRepo& productRepo,
                               OrderRepo& orderRepo, OrderManager& orderManager,
                               UserRepo& userRepo, QWidget* parent)
    : QMainWindow(parent), m_userId(userId),
      m_productRepo(productRepo), m_orderRepo(orderRepo),
      m_orderManager(orderManager), m_userRepo(userRepo)
{
    setWindowTitle("订货系统 · 客户");
    resize(800, 550);

    m_tabWidget = new QTabWidget(this);
    setCentralWidget(m_tabWidget);

    // ======== Tab 1: 商品浏览 ========
    auto* browseWidget = new QWidget();
    auto* browseLayout = new QVBoxLayout(browseWidget);

    auto* searchLayout = new QHBoxLayout();
    m_searchEdit = new QLineEdit();
    m_searchEdit->setPlaceholderText("输入关键字搜索商品...");
    auto* searchBtn = new QPushButton("搜索");
    auto* refreshBtn = new QPushButton("刷新全部");
    searchLayout->addWidget(m_searchEdit);
    searchLayout->addWidget(searchBtn);
    searchLayout->addWidget(refreshBtn);
    browseLayout->addLayout(searchLayout);

    m_productTable = new QTableWidget();
    m_productTable->setColumnCount(5);
    m_productTable->setHorizontalHeaderLabels({"ID", "名称", "单价", "库存", "操作"});
    m_productTable->horizontalHeader()->setStretchLastSection(true);
    m_productTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_productTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_productTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    browseLayout->addWidget(m_productTable);

    auto* cartGroup = new QGroupBox("当前订单草稿");
    auto* cartLayout = new QVBoxLayout(cartGroup);
    m_cartTable = new QTableWidget();
    m_cartTable->setColumnCount(4);
    m_cartTable->setHorizontalHeaderLabels({"商品ID", "商品名称", "数量", "小计"});
    m_cartTable->horizontalHeader()->setStretchLastSection(true);
    m_cartTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_cartTable->setMaximumHeight(120);
    cartLayout->addWidget(m_cartTable);

    auto* cartBottom = new QHBoxLayout();
    m_cartTotalLabel = new QLabel("合计: ¥0.00");
    auto* submitBtn = new QPushButton("提交订单");
    cartBottom->addWidget(m_cartTotalLabel);
    cartBottom->addStretch();
    cartBottom->addWidget(submitBtn);
    cartLayout->addLayout(cartBottom);
    browseLayout->addWidget(cartGroup);

    m_tabWidget->addTab(browseWidget, "商品浏览");

    // ======== Tab 2: 我的订单 ========
    auto* orderWidget = new QWidget();
    auto* orderLayout = new QVBoxLayout(orderWidget);
    m_orderTable = new QTableWidget();
    m_orderTable->setColumnCount(6);
    m_orderTable->setHorizontalHeaderLabels({"订单号", "下单时间", "状态", "金额", "明细", "操作"});
    m_orderTable->horizontalHeader()->setStretchLastSection(true);
    m_orderTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_orderTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    auto* refreshOrderBtn = new QPushButton("刷新订单");
    orderLayout->addWidget(refreshOrderBtn);
    orderLayout->addWidget(m_orderTable);
    m_tabWidget->addTab(orderWidget, "我的订单");

    // Connect signals
    connect(searchBtn, &QPushButton::clicked, this, &CustomerWindow::onSearch);
    connect(refreshBtn, &QPushButton::clicked, this, &CustomerWindow::loadProducts);
    connect(submitBtn, &QPushButton::clicked, this, &CustomerWindow::onSubmitOrder);
    connect(refreshOrderBtn, &QPushButton::clicked, this, &CustomerWindow::loadMyOrders);
    connect(m_tabWidget, &QTabWidget::currentChanged, this, [this](int idx) {
        if (idx == 0) loadProducts();
        else loadMyOrders();
    });

    loadProducts();
}

void CustomerWindow::loadProducts()
{
    m_productTable->setRowCount(0);
    auto products = m_productRepo.getAll();
    for (const auto& p : products) {
        int row = m_productTable->rowCount();
        m_productTable->insertRow(row);
        m_productTable->setItem(row, 0, new QTableWidgetItem(QString::number(p.productId())));
        m_productTable->setItem(row, 1, new QTableWidgetItem(p.name()));
        m_productTable->setItem(row, 2, new QTableWidgetItem(QString("¥%1").arg(p.price(), 0, 'f', 2)));
        m_productTable->setItem(row, 3, new QTableWidgetItem(QString::number(p.stock())));

        auto* addBtn = new QPushButton("加入订单");
        connect(addBtn, &QPushButton::clicked, this, &CustomerWindow::onAddToCart);
        m_productTable->setCellWidget(row, 4, addBtn);
    }
}

void CustomerWindow::onSearch()
{
    QString kw = m_searchEdit->text().trimmed();
    if (kw.isEmpty()) {
        loadProducts();
        return;
    }
    m_productTable->setRowCount(0);
    auto products = m_productRepo.search(kw);
    for (const auto& p : products) {
        int row = m_productTable->rowCount();
        m_productTable->insertRow(row);
        m_productTable->setItem(row, 0, new QTableWidgetItem(QString::number(p.productId())));
        m_productTable->setItem(row, 1, new QTableWidgetItem(p.name()));
        m_productTable->setItem(row, 2, new QTableWidgetItem(QString("¥%1").arg(p.price(), 0, 'f', 2)));
        m_productTable->setItem(row, 3, new QTableWidgetItem(QString::number(p.stock())));

        auto* addBtn = new QPushButton("加入订单");
        connect(addBtn, &QPushButton::clicked, this, &CustomerWindow::onAddToCart);
        m_productTable->setCellWidget(row, 4, addBtn);
    }
}

void CustomerWindow::onAddToCart()
{
    int currentRow = m_productTable->currentRow();
    if (currentRow < 0) {
        QMessageBox::information(this, "提示", "请先选中一个商品");
        return;
    }

    int productId = m_productTable->item(currentRow, 0)->text().toInt();
    auto product = m_productRepo.findById(productId);
    if (!product.has_value()) return;

    for (auto& [pid, qty] : m_cartItems) {
        if (pid == productId) {
            if (qty >= product->stock()) {
                QMessageBox::warning(this, "错误", "库存不足！");
                return;
            }
            qty++;
            goto updateCartDisplay;
        }
    }
    m_cartItems.push_back({productId, 1});

updateCartDisplay:
    m_cartTable->setRowCount(0);
    double total = 0.0;
    for (const auto& [pid, qty] : m_cartItems) {
        auto p = m_productRepo.findById(pid);
        if (!p.has_value()) continue;
        int row = m_cartTable->rowCount();
        m_cartTable->insertRow(row);
        m_cartTable->setItem(row, 0, new QTableWidgetItem(QString::number(pid)));
        m_cartTable->setItem(row, 1, new QTableWidgetItem(p->name()));
        m_cartTable->setItem(row, 2, new QTableWidgetItem(QString::number(qty)));
        double sub = qty * p->price();
        m_cartTable->setItem(row, 3, new QTableWidgetItem(QString("¥%1").arg(sub, 0, 'f', 2)));
        total += sub;
    }
    m_cartTotalLabel->setText(QString("合计: ¥%1").arg(total, 0, 'f', 2));
}

void CustomerWindow::onSubmitOrder()
{
    if (m_cartItems.empty()) {
        QMessageBox::information(this, "提示", "购物车为空");
        return;
    }

    auto result = m_orderManager.createOrder(m_userId, m_cartItems);
    if (!result.has_value()) {
        QMessageBox::warning(this, "订单失败", "下单失败，请检查库存。");
        return;
    }

    QMessageBox::information(this, "订单成功",
                             QString("订单 #%1 已创建，金额 ¥%2")
                             .arg(result->orderId())
                             .arg(result->total(), 0, 'f', 2));
    m_cartItems.clear();
    m_cartTable->setRowCount(0);
    m_cartTotalLabel->setText("合计: ¥0.00");
    loadProducts();
}

void CustomerWindow::loadMyOrders()
{
    m_orderTable->setRowCount(0);
    auto orders = m_orderRepo.findByUserId(m_userId);
    for (const auto& o : orders) {
        int row = m_orderTable->rowCount();
        m_orderTable->insertRow(row);
        m_orderTable->setItem(row, 0, new QTableWidgetItem(QString::number(o.orderId())));
        m_orderTable->setItem(row, 1, new QTableWidgetItem(o.orderDate()));

        QString statusText;
        switch (o.status()) {
        case OrderStatus::PENDING:   statusText = "待处理"; break;
        case OrderStatus::CONFIRMED: statusText = "已确认"; break;
        case OrderStatus::SHIPPED:   statusText = "已发货"; break;
        case OrderStatus::CANCELLED: statusText = "已取消"; break;
        }
        m_orderTable->setItem(row, 2, new QTableWidgetItem(statusText));
        m_orderTable->setItem(row, 3, new QTableWidgetItem(QString("¥%1").arg(o.total(), 0, 'f', 2)));

        QString detail;
        for (const auto& item : o.items()) {
            auto product = m_productRepo.findById(item.productId());
            QString name = product.has_value() ? product->name() : QString("商品#%1").arg(item.productId());
            detail += QString("%1 ×%2; ").arg(name).arg(item.quantity());
        }
        m_orderTable->setItem(row, 4, new QTableWidgetItem(detail));

        if (o.status() == OrderStatus::PENDING) {
            auto* cancelBtn = new QPushButton("取消订单");
            connect(cancelBtn, &QPushButton::clicked, this, &CustomerWindow::onCancelOrder);
            m_orderTable->setCellWidget(row, 5, cancelBtn);
        }
    }
}

void CustomerWindow::onCancelOrder()
{
    int currentRow = m_orderTable->currentRow();
    if (currentRow < 0) {
        QMessageBox::information(this, "提示", "请先选中一个订单");
        return;
    }
    int orderId = m_orderTable->item(currentRow, 0)->text().toInt();
    if (QMessageBox::question(this, "确认取消", "确定取消该订单吗？") != QMessageBox::Yes)
        return;
    if (m_orderManager.cancelOrder(orderId)) {
        QMessageBox::information(this, "成功", "订单已取消");
        loadMyOrders();
        loadProducts();
    } else {
        QMessageBox::warning(this, "失败", "取消失败");
    }
}
