#include <QApplication>
#include "dal/database_manager.h"
#include "dal/user_repo.h"
#include "dal/product_repo.h"
#include "dal/category_repo.h"
#include "dal/order_repo.h"
#include "dal/seed_data.h"
#include "domain/order_manager.h"
#include "ui/login_dialog.h"
#include "ui/customer_window.h"
#include "ui/admin_window.h"
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("订货系统");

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

    SeedData::populate(userRepo, catRepo, productRepo);

    LoginDialog loginDlg(userRepo);
    if (loginDlg.exec() != QDialog::Accepted) return 0;

    int userId = loginDlg.loggedInUserId();
    int role = loginDlg.loggedInRole();

    QMainWindow* mainWin = nullptr;
    if (role == 0) {
        mainWin = new CustomerWindow(userId, productRepo, orderRepo,
                                     orderManager, userRepo);
    } else {
        mainWin = new AdminWindow(productRepo, catRepo, orderRepo, orderManager);
    }

    mainWin->setAttribute(Qt::WA_DeleteOnClose);
    mainWin->show();
    return app.exec();
}
