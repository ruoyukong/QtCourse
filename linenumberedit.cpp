#include "linenumberedit.h"
#include <QPainter>
#include <QTextBlock>

LineNumberEdit::LineNumberEdit(QWidget *parent)
    : QPlainTextEdit(parent) {
    // 设置行号区域宽度
    setViewportMargins(m_lineNumberAreaWidth, 0, 0, 0);
}

// 显示/隐藏行号
void LineNumberEdit::setLineNumberVisible(bool visible) {
    m_lineNumberVisible = visible;
    // 调整视图边距，控制行号区域显示
    setViewportMargins(visible ? m_lineNumberAreaWidth : 0, 0, 0, 0);
    update(); // 刷新界面
}

bool LineNumberEdit::isLineNumberVisible() const {
    return m_lineNumberVisible;
}

// 重写绘制事件，绘制行号
void LineNumberEdit::paintEvent(QPaintEvent *event) {
    QPlainTextEdit::paintEvent(event); // 先绘制文本内容

    if (!m_lineNumberVisible) return;

    QPainter painter(viewport());
    painter.fillRect(0, event->rect().top(), m_lineNumberAreaWidth, event->rect().height(), Qt::lightGray);
    painter.setPen(Qt::black);

    // 获取当前可见的文本块
    QTextBlock block = firstVisibleBlock();
    int blockNumber = block.blockNumber();
    int top = (int)blockBoundingGeometry(block).translated(contentOffset()).top();
    int bottom = top + (int)blockBoundingRect(block).height();

    // 绘制每一行的行号
    while (block.isValid() && top <= event->rect().bottom()) {
        if (block.isVisible() && bottom >= event->rect().top()) {
            QString lineNumber = QString::number(blockNumber + 1);
            painter.drawText(0, top, m_lineNumberAreaWidth - 5, fontMetrics().height(), Qt::AlignRight, lineNumber);
        }

        block = block.next();
        top = bottom;
        bottom = top + (int)blockBoundingRect(block).height();
        blockNumber++;
    }
}

// 重写 resize 事件，确保行号区域宽度足够
void LineNumberEdit::resizeEvent(QResizeEvent *event) {
    QPlainTextEdit::resizeEvent(event);
    if (m_lineNumberVisible) {
        setViewportMargins(m_lineNumberAreaWidth, 0, 0, 0);
    }
}
