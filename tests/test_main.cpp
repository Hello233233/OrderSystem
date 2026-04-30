// tests/test_main.cpp
#include <QtTest>
#include <QCoreApplication>
#include "test_database.cpp"
#include "test_user.cpp"
#include "test_product.cpp"
#include "test_order.cpp"
#include "test_category.cpp"
#include "test_order_manager.cpp"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    int status = 0;
    {
        TestDatabase t1;
        status |= QTest::qExec(&t1, argc, argv);
    }
    {
        TestUser t2;
        status |= QTest::qExec(&t2, argc, argv);
    }
    {
        TestProduct t3;
        status |= QTest::qExec(&t3, argc, argv);
    }
    {
        TestOrder t4;
        status |= QTest::qExec(&t4, argc, argv);
    }
    {
        TestCategory t5;
        status |= QTest::qExec(&t5, argc, argv);
    }
    {
        TestOrderManager t6;
        status |= QTest::qExec(&t6, argc, argv);
    }
    return status;
}
