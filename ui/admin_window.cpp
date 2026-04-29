#include "admin_window.h"
#include "ui/edit_product_dialog.h"
#include "dal/product_repo.h"
#include "dal/category_repo.h"
#include "dal/order_repo.h"
#include "domain/order_manager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>
#include <QGroupBox>
#include <QLabel>

AdminWindow::AdminWindow(ProductRepo& productRepo, CategoryRepo& catRepo,
                         OrderRepo& orderRepo, OrderManager& orderManager,
                         QWidget* parent)
    : QMainWindow(parent),
      m_productRepo(productRepo), m_catRepo(catRepo),
      m_orderRepo(orderRepo), m_orderManager(orderManager)
{
    setWindowTitle("订货系统 · 管理员");
    resize(900, 580);

    m_tabWidget = new QTabWidget(this);
    setCentralWidget(m_tabWidget);

    // ======== Tab 1: 商品管理 ========
    auto* productWidget = new QWidget();
    auto* productLayout = new QVBoxLayout(productWidget);

    auto* productBtnLayout = new QHBoxLayout();
    auto* addBtn = new QPushButton("新增商品");
    auto* editBtn = new QPushButton("编辑商品");
    auto* deleteBtn = new QPushButton("删除商品");
    auto* refreshPBtn = new QPushButton("刷新");
    productBtnLayout->addWidget(addBtn);
    productBtnLayout->addWidget(editBtn);
    productBtnLayout->addWidget(deleteBtn);
    productBtnLayout->addStretch();
    productBtnLayout->addWidget(refreshPBtn);
    productLayout->addLayout(productBtnLayout);

    m_productTable = new QTableWidget();
    m_productTable->setColumnCount(6);
    m_productTable->setHorizontalHeaderLabels({"ID", "名称", "单价", "库存", "分类ID", "描述"});
    m_productTable->horizontalHeader()->setStretchLastSection(true);
    m_productTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_productTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_productTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    productLayout->addWidget(m_productTable);
    m_tabWidget->addTab(productWidget, "商品管理");

    // ======== Tab 2: 订单处理 ========
    auto* orderWidget = new QWidget();
    auto* orderLayout = new QVBoxLayout(orderWidget);

    auto* orderFilterLayout = new QHBoxLayout();
    m_statusFilter = new QComboBox();
    m_statusFilter->addItem("全部", -1);
    m_statusFilter->addItem("待处理", 0);
    m_statusFilter->addItem("已确认", 1);
    m_statusFilter->addItem("已发货", 2);
    m_statusFilter->addItem("已取消", 3);
    auto* filterBtn = new QPushButton("筛选");
    orderFilterLayout->addWidget(new QLabel("状态筛选:"));
    orderFilterLayout->addWidget(m_statusFilter);
    orderFilterLayout->addWidget(filterBtn);
    orderFilterLayout->addStretch();
    orderLayout->addLayout(orderFilterLayout);

    auto* orderBtnLayout = new QHBoxLayout();
    auto* confirmBtn = new QPushButton("确认订单");
    auto* shipBtn = new QPushButton("发货");
    auto* cancelAdminBtn = new QPushButton("取消订单");
    auto* refreshOBtn = new QPushButton("刷新");
    orderBtnLayout->addWidget(confirmBtn);
    orderBtnLayout->addWidget(shipBtn);
    orderBtnLayout->addWidget(cancelAdminBtn);
    orderBtnLayout->addStretch();
    orderBtnLayout->addWidget(refreshOBtn);
    orderLayout->addLayout(orderBtnLayout);

    m_orderTable = new QTableWidget();
    m_orderTable->setColumnCount(6);
    m_orderTable->setHorizontalHeaderLabels({"订单号", "用户ID", "时间", "状态", "金额", "明细"});
    m_orderTable->horizontalHeader()->setStretchLastSection(true);
    m_orderTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_orderTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_orderTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    orderLayout->addWidget(m_orderTable);
    m_tabWidget->addTab(orderWidget, "订单处理");

    // ======== Tab 3: 库存 ========
    auto* stockWidget = new QWidget();
    auto* stockLayout = new QVBoxLayout(stockWidget);
    auto* refreshSBtn = new QPushButton("刷新库存");
    stockLayout->addWidget(refreshSBtn);
    m_stockTable = new QTableWidget();
    m_stockTable->setColumnCount(4);
    m_stockTable->setHorizontalHeaderLabels({"商品ID", "名称", "当前库存", "状态"});
    m_stockTable->horizontalHeader()->setStretchLastSection(true);
    m_stockTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_stockTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    stockLayout->addWidget(m_stockTable);
    m_tabWidget->addTab(stockWidget, "库存");

    // Connect signals
    connect(addBtn, &QPushButton::clicked, this, &AdminWindow::onAddProduct);
    connect(editBtn, &QPushButton::clicked, this, &AdminWindow::onEditProduct);
    connect(deleteBtn, &QPushButton::clicked, this, &AdminWindow::onDeleteProduct);
    connect(refreshPBtn, &QPushButton::clicked, this, &AdminWindow::loadProducts);
    connect(confirmBtn, &QPushButton::clicked, this, &AdminWindow::onConfirmOrder);
    connect(shipBtn, &QPushButton::clicked, this, &AdminWindow::onShipOrder);
    connect(cancelAdminBtn, &QPushButton::clicked, this, &AdminWindow::onCancelOrderAdmin);
    connect(filterBtn, &QPushButton::clicked, this, &AdminWindow::onFilterOrders);
    connect(refreshOBtn, &QPushButton::clicked, this, &AdminWindow::loadAllOrders);
    connect(refreshSBtn, &QPushButton::clicked, this, &AdminWindow::loadStockView);
    connect(m_tabWidget, &QTabWidget::currentChanged, this, [this](int idx) {
        if (idx == 0) loadProducts();
        else if (idx == 1) loadAllOrders();
        else loadStockView();
    });

    loadProducts();
}

void AdminWindow::loadProducts()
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
        m_productTable->setItem(row, 4, new QTableWidgetItem(QString::number(p.categoryId())));
        m_productTable->setItem(row, 5, new QTableWidgetItem(p.description()));
    }
}

void AdminWindow::onAddProduct()
{
    EditProductDialog dlg(m_catRepo, this);
    if (dlg.exec() == QDialog::Accepted) {
        Product p(0, dlg.productName(), dlg.price(), dlg.stock(),
                  dlg.description(), dlg.categoryId());
        if (m_productRepo.insert(p)) {
            loadProducts();
        } else {
            QMessageBox::warning(this, "错误", "添加商品失败");
        }
    }
}

void AdminWindow::onEditProduct()
{
    int row = m_productTable->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "提示", "请先选中一个商品");
        return;
    }
    int id = m_productTable->item(row, 0)->text().toInt();
    auto existing = m_productRepo.findById(id);
    if (!existing.has_value()) return;

    EditProductDialog dlg(m_catRepo, this);
    dlg.setProductName(existing->name());
    dlg.setPrice(existing->price());
    dlg.setStock(existing->stock());
    dlg.setDescription(existing->description());
    dlg.setCategoryId(existing->categoryId());

    if (dlg.exec() == QDialog::Accepted) {
        Product updated(id, dlg.productName(), dlg.price(), dlg.stock(),
                        dlg.description(), dlg.categoryId());
        if (m_productRepo.update(updated)) {
            loadProducts();
        } else {
            QMessageBox::warning(this, "错误", "更新商品失败");
        }
    }
}

void AdminWindow::onDeleteProduct()
{
    int row = m_productTable->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "提示", "请先选中一个商品");
        return;
    }
    int id = m_productTable->item(row, 0)->text().toInt();
    if (QMessageBox::question(this, "确认删除", "确定删除该商品吗？") != QMessageBox::Yes)
        return;
    if (m_productRepo.remove(id)) {
        loadProducts();
    } else {
        QMessageBox::warning(this, "错误", "删除失败");
    }
}

void AdminWindow::loadAllOrders()
{
    onFilterOrders();
}

void AdminWindow::onFilterOrders()
{
    int filterStatus = m_statusFilter->currentData().toInt();
    m_orderTable->setRowCount(0);
    auto orders = m_orderRepo.getAll();
    for (const auto& o : orders) {
        if (filterStatus >= 0 && o.statusInt() != filterStatus)
            continue;

        int row = m_orderTable->rowCount();
        m_orderTable->insertRow(row);
        m_orderTable->setItem(row, 0, new QTableWidgetItem(QString::number(o.orderId())));
        m_orderTable->setItem(row, 1, new QTableWidgetItem(QString::number(o.userId())));
        m_orderTable->setItem(row, 2, new QTableWidgetItem(o.orderDate()));

        QString statusText;
        switch (o.status()) {
        case OrderStatus::PENDING:   statusText = "待处理"; break;
        case OrderStatus::CONFIRMED: statusText = "已确认"; break;
        case OrderStatus::SHIPPED:   statusText = "已发货"; break;
        case OrderStatus::CANCELLED: statusText = "已取消"; break;
        }
        m_orderTable->setItem(row, 3, new QTableWidgetItem(statusText));
        m_orderTable->setItem(row, 4, new QTableWidgetItem(QString("¥%1").arg(o.total(), 0, 'f', 2)));

        QString detail;
        for (const auto& item : o.items()) {
            auto product = m_productRepo.findById(item.productId());
            QString name = product.has_value() ? product->name() : QString("商品#%1").arg(item.productId());
            detail += QString("%1 ×%2; ").arg(name).arg(item.quantity());
        }
        m_orderTable->setItem(row, 5, new QTableWidgetItem(detail));
    }
}

void AdminWindow::onConfirmOrder()
{
    int row = m_orderTable->currentRow();
    if (row < 0) { QMessageBox::information(this, "提示", "请选中订单"); return; }
    int id = m_orderTable->item(row, 0)->text().toInt();
    if (m_orderManager.confirmOrder(id)) {
        QMessageBox::information(this, "成功", "订单已确认");
        loadAllOrders();
    } else {
        QMessageBox::warning(this, "失败", "只能确认「待处理」状态的订单");
    }
}

void AdminWindow::onShipOrder()
{
    int row = m_orderTable->currentRow();
    if (row < 0) { QMessageBox::information(this, "提示", "请选中订单"); return; }
    int id = m_orderTable->item(row, 0)->text().toInt();
    if (m_orderManager.shipOrder(id)) {
        QMessageBox::information(this, "成功", "订单已发货");
        loadAllOrders();
    } else {
        QMessageBox::warning(this, "失败", "只能对「已确认」状态的订单发货");
    }
}

void AdminWindow::onCancelOrderAdmin()
{
    int row = m_orderTable->currentRow();
    if (row < 0) { QMessageBox::information(this, "提示", "请选中订单"); return; }
    int id = m_orderTable->item(row, 0)->text().toInt();
    if (QMessageBox::question(this, "确认", "确定取消该订单？") != QMessageBox::Yes)
        return;
    if (m_orderManager.cancelOrder(id)) {
        QMessageBox::information(this, "成功", "订单已取消");
        loadAllOrders();
        loadStockView();
    } else {
        QMessageBox::warning(this, "失败", "只能取消「待处理」状态的订单");
    }
}

void AdminWindow::loadStockView()
{
    m_stockTable->setRowCount(0);
    auto products = m_productRepo.getAll();
    for (const auto& p : products) {
        int row = m_stockTable->rowCount();
        m_stockTable->insertRow(row);
        m_stockTable->setItem(row, 0, new QTableWidgetItem(QString::number(p.productId())));
        m_stockTable->setItem(row, 1, new QTableWidgetItem(p.name()));
        m_stockTable->setItem(row, 2, new QTableWidgetItem(QString::number(p.stock())));
        QString state = (p.stock() == 0) ? "缺货" : (p.stock() < 10) ? "库存偏低" : "正常";
        m_stockTable->setItem(row, 3, new QTableWidgetItem(state));
    }
}
