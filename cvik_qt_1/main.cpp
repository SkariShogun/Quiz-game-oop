#include "cvik_qt_1.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    cvik_qt_1 window;
    window.show();
    return app.exec();
}
