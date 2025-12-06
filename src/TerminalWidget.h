//
// Created by sid on 12/6/25.
//

#ifndef QT_COMPLETER_TERMINALWIDGET_H
#define QT_COMPLETER_TERMINALWIDGET_H

#include <QPlainTextEdit>
#include <QCompleter>

class TerminalWidget : public QPlainTextEdit {
    Q_OBJECT

public:
    explicit TerminalWidget(QWidget *parent = nullptr);
    ~TerminalWidget() override;
    void setCompleter(QCompleter *completer);

protected:
    void keyPressEvent(QKeyEvent *e) override;

private:
    struct Data;
    std::unique_ptr<Data> d;
};


#endif //QT_COMPLETER_TERMINALWIDGET_H