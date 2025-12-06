//
// Created by sid on 12/6/25.
//

#include <QApplication>
#include "TerminalWidget.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QStringList items;
    items << "VOLT" << "CURR" << "POW" << "FREQ";
    items << "SYST:" << "SYST:ERR?" << "SYST:REM" << "SYST:LOC";
    items << "OUTP" << "OUTP:STAT?";
    items << "MEAS:" << "MEAS:VOLT?";

    auto completer = new QCompleter(items);
    auto terminal = new TerminalWidget();
    terminal->setCompleter(completer);
    terminal->show();
    return app.exec();
}