#include <QApplication>
#include "dal/database_manager.h"
#include "dal/user_repo.h"
#include "dal/product_repo.h"
#include "dal/category_repo.h"
#include "dal/order_repo.h"
#include "domain/order_manager.h"
#include "ui/login_dialog.h"
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    DatabaseManager dm("order_system.db");
    if (!dm.open()) {
        QMessageBox::critical(nullptr, "错误", "数据库初始化失败！");
        return 1;
    }

    UserRepo     userRepo(dm.database());
    CategoryRepo catRepo(dm.database());
    ProductRepo  productRepo(dm.database());
    OrderRepo    orderRepo(dm.database());
    OrderManager orderManager(orderRepo, productRepo);

    LoginDialog loginDlg(userRepo);
    if (loginDlg.exec() != QDialog::Accepted) return 0;

    int userId = loginDlg.loggedInUserId();
    int role = loginDlg.loggedInRole();

    if (role == 0) {
        QMessageBox::information(nullptr, "提示",
                                 QString("客户登录成功 (ID:%1)\n客户功能即将上线").arg(userId));
    } else {
        QMessageBox::information(nullptr, "提示",
                                 QString("管理员登录成功 (ID:%1)\n管理功能即将上线").arg(userId));
    }

    return 0;
}
