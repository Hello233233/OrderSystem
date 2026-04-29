// tests/test_main.cpp
#include <QtTest>
#include <QApplication>
#include "test_database.cpp"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    int status = 0;
    {
        TestDatabase t1;
        status |= QTest::qExec(&t1, argc, argv);
    }
    return status;
}
