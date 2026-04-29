#include "edit_product_dialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QMessageBox>

EditProductDialog::EditProductDialog(CategoryRepo& catRepo, QWidget* parent)
    : QDialog(parent), m_catRepo(catRepo)
{
    setWindowTitle("商品信息");
    setMinimumWidth(380);

    auto* layout = new QVBoxLayout(this);
    auto* form = new QFormLayout();

    m_nameEdit = new QLineEdit();
    m_priceSpin = new QDoubleSpinBox();
    m_priceSpin->setRange(0.01, 999999.99);
    m_priceSpin->setDecimals(2);
    m_priceSpin->setPrefix("¥");
    m_stockSpin = new QSpinBox();
    m_stockSpin->setRange(0, 99999);
    m_categoryCombo = new QComboBox();
    m_descEdit = new QTextEdit();
    m_descEdit->setMaximumHeight(80);

    auto cats = m_catRepo.getAll();
    for (const auto& c : cats) {
        m_categoryCombo->addItem(c.name(), c.categoryId());
    }

    form->addRow("名称:", m_nameEdit);
    form->addRow("单价:", m_priceSpin);
    form->addRow("库存:", m_stockSpin);
    form->addRow("分类:", m_categoryCombo);
    form->addRow("描述:", m_descEdit);
    layout->addLayout(form);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, this, &EditProductDialog::onAccept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

int EditProductDialog::categoryId()
{
    return m_categoryCombo->currentData().toInt();
}

void EditProductDialog::setCategoryId(int v)
{
    for (int i = 0; i < m_categoryCombo->count(); ++i) {
        if (m_categoryCombo->itemData(i).toInt() == v) {
            m_categoryCombo->setCurrentIndex(i);
            return;
        }
    }
}

void EditProductDialog::onAccept()
{
    if (m_nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "错误", "商品名称不能为空");
        return;
    }
    accept();
}
