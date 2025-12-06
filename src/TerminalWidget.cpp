#include "TerminalWidget.h"

#include <QTextBlock>
#include <QTextCursor>
#include <QAbstractItemView>
#include <QFileSystemModel>

struct TerminalWidget::Data {
    QCompleter *completer{nullptr};
    bool insertMode{false};
};

TerminalWidget::TerminalWidget(QWidget *parent) : QPlainTextEdit(parent), d(std::make_unique<Data>()) {
}

TerminalWidget::~TerminalWidget() = default;

void TerminalWidget::setCompleter(QCompleter *completer) {
    d->completer = completer;
    if (completer == nullptr) return;

    completer->setCaseSensitivity(Qt::CaseInsensitive);
    completer->setCompletionMode(QCompleter::PopupCompletion);
    completer->setWidget(this);

    connect(completer, qOverload<const QString &>(&QCompleter::activated), this, [this](const QString &item) {
        if (d->completer == nullptr) return;
        auto cursor = textCursor();
        cursor.movePosition(QTextCursor::Left, QTextCursor::KeepAnchor, d->completer->completionPrefix().length());
        if (!d->insertMode) cursor.removeSelectedText();
        insertPlainText(item);
        d->completer->popup()->hide();
    });

    connect(this, &QPlainTextEdit::textChanged, [this] {
        if (d->completer == nullptr) return;
        auto block = document()->lastBlock().text();
        if (block.isEmpty() || block.endsWith(' ')) {
            d->completer->popup()->hide();
            return;
        }
        auto words = block.split(" ", Qt::SkipEmptyParts);
        if (words.isEmpty()) return;
        auto text = words.last();
        d->completer->setCompletionPrefix(text);
        if (!text.isEmpty()) {
            d->completer->complete();
            d->completer->popup()->move(cursorRect().bottomRight());
        } else
            d->completer->popup()->hide();
    });
}

void TerminalWidget::keyPressEvent(QKeyEvent *e) {
    auto curBlock = document()->findBlock(textCursor().position());
    auto blockNum = curBlock.blockNumber();
    auto docBlockCount = document()->blockCount();
    if (blockNum != docBlockCount-1 && e->key() != Qt::Key_Down) {
        e->ignore();
        return;
    }

    if (d->completer && d->completer->popup()->isVisible()) {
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
