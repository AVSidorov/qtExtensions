//
// Created by sid on 12/6/25.
//

#ifndef QT_COMPLETER_TERMINALWIDGET_H
#define QT_COMPLETER_TERMINALWIDGET_H

#include <QPlainTextEdit>


QT_BEGIN_NAMESPACE

namespace Ui {
    class TerminalWidget;
}

QT_END_NAMESPACE

class TerminalWidget : public QPlainTextEdit {
    Q_OBJECT

public:
    explicit TerminalWidget(QWidget *parent = nullptr);

    ~TerminalWidget() override;

protected:
    void keyPressEvent(QKeyEvent *e) override;

private:
    Ui::TerminalWidget *ui;
    struct Data;
    std::unique_ptr<Data> d;
};


#endif //QT_COMPLETER_TERMINALWIDGET_H