#include "header/mainwindow.h"
#include "header/utils.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QApplication::setApplicationName("LaborPaymentSys");

    Utils::loadStyles(":/style/style.qss");
    Utils::setupDatabase();

    MainWindow w;
    w.show();

    return a.exec();
}
