//
// Created by sid on 12/6/25.
//

// You may need to build the project (run Qt uic code generator) to get "ui_TerminalWidget.h" resolved

#include "TerminalWidget.h"
#include "ui_TerminalWidget.h"

#include <QCompleter>
#include <QTextBlock>
#include <QTextCursor>
#include <QAbstractItemView>

struct TerminalWidget::Data {
    QCompleter *completer{nullptr};
    bool insertMode{false};
};

TerminalWidget::TerminalWidget(QWidget *parent) : QPlainTextEdit(parent), ui(new Ui::TerminalWidget),
                                                  d(std::make_unique<Data>()) {
    ui->setupUi(this);
    QStringList items;

    items<< "VOLT" << "CURR" << "POW" << "FREQ" << "SYST:";

    d->completer = new QCompleter(items, this);
    auto completer = d->completer;
    completer->setCaseSensitivity(Qt::CaseInsensitive);
    completer->setCompletionMode(QCompleter::PopupCompletion);
    completer->setWidget(this);

    connect(completer, qOverload<const QString &>(&QCompleter::activated), this, [this](const QString &item) {
        auto block = document()->lastBlock().text();
        auto words = block.split(" ", Qt::SkipEmptyParts);
        if (words.isEmpty()) return;
        auto text = words.last();
        if (!d->insertMode)
        {
            QTextCursor cursor = textCursor();
            cursor.select(QTextCursor::WordUnderCursor);
            auto selectedText = cursor.selectedText();
            cursor.removeSelectedText();
        }
        insertPlainText(item);
        d->completer->popup()->hide();
    });

    connect(this, &QPlainTextEdit::textChanged, completer, [this, completer] {
        auto block = document()->lastBlock().text();
        if (block.isEmpty() || block.endsWith(' ')) return;
        auto words = block.split(" ", Qt::SkipEmptyParts);
        if (words.isEmpty()) return;
        auto text = words.last();
        completer->setCompletionPrefix(text);
        if (!text.isEmpty()){
            completer->complete(        );
            completer->popup()->move(cursorRect().bottomRight());
        } else
            completer->popup()->hide();
    });
}

TerminalWidget::~TerminalWidget() {
    delete ui;
}

void TerminalWidget::keyPressEvent(QKeyEvent *e) {
    if (d->completer->popup()->isVisible()) {
        if (e->key() == Qt::Key_Enter || e->key() == Qt::Key_Return) {
            d->insertMode = true;
            e->ignore();
            return;
        } else if (e->key() == Qt::Key_Escape) {
            d->completer->popup()->hide();
            e->ignore();
            return;
        } else if (e->key() == Qt::Key_Tab) {
            d->insertMode = false;
            e->ignore();
            return;
        }
    }
    QPlainTextEdit::keyPressEvent(e);
}
