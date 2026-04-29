#include <QApplication>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMessageBox::information(nullptr, "订货系统", "项目脚手架搭建成功！");
    return 0;
}
