#include "confirm_order_dialog.h"
#include "dal/product_repo.h"
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QHeaderView>

ConfirmOrderDialog::ConfirmOrderDialog(const std::vector<std::pair<int, int>>& items,
                                       ProductRepo& productRepo, QWidget* parent)
    : QDialog(parent), m_productRepo(productRepo)
{
    setWindowTitle("确认下单");
    setMinimumWidth(450);

    auto* layout = new QVBoxLayout(this);

    m_table = new QTableWidget();
    m_table->setColumnCount(4);
    m_table->setHorizontalHeaderLabels({"商品", "单价", "数量", "小计"});
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    double total = 0.0;
    for (const auto& [pid, qty] : items) {
        auto p = m_productRepo.findById(pid);
        if (!p.has_value()) continue;
        int row = m_table->rowCount();
        m_table->insertRow(row);
        m_table->setItem(row, 0, new QTableWidgetItem(p->name()));
        m_table->setItem(row, 1, new QTableWidgetItem(QString("¥%1").arg(p->price(), 0, 'f', 2)));
        m_table->setItem(row, 2, new QTableWidgetItem(QString::number(qty)));
        double sub = qty * p->price();
        m_table->setItem(row, 3, new QTableWidgetItem(QString("¥%1").arg(sub, 0, 'f', 2)));
        total += sub;
    }
    layout->addWidget(m_table);

    m_totalLabel = new QLabel(QString("合计金额: ¥%1").arg(total, 0, 'f', 2));
    QFont f = m_totalLabel->font();
    f.setBold(true);
    f.setPointSize(12);
    m_totalLabel->setFont(f);
    layout->addWidget(m_totalLabel);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("确认下单");
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}
