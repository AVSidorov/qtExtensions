//
// Created by sid on 12/6/25.
//

#include <QApplication>
#include "TerminalWidget.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    auto terminal = new TerminalWidget();
    terminal->show();
    return app.exec();
}