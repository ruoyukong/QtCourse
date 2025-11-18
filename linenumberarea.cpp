#include "linenumberarea.h"
#include <QPainter>
#include <QTextBlock>
#include <QEvent>

LineNumberArea::LineNumberArea(QWidget *parent)
    : QPlainTextEdit(parent),
    m_lineNumberVisible(true)
{
    m_lineNumberWidget = new QWidget(this);
    m_lineNumberWidget->installEventFilter(this);   // 关键：把绘制事件接管过来

    connect(this, &LineNumberArea::blockCountChanged,
            this, &LineNumberArea::updateLineNumberAreaWidth);
    connect(this, &LineNumberArea::updateRequest,
            this, &LineNumberArea::updateLineNumberArea);

    updateLineNumberAreaWidth(0);
}

/* ---------- 公共接口 ---------- */
void LineNumberArea::setLineNumberVisible(bool visible)
{
    m_lineNumberVisible = visible;
    if (visible)
        setViewportMargins(lineNumberAreaWidth(), 0, 0, 0);
    else
        setViewportMargins(0, 0, 0, 0);
    viewport()->update();
}

bool LineNumberArea::isLineNumberVisible() const
{
    return m_lineNumberVisible;
}

/* ---------- 行号宽度 ---------- */
int LineNumberArea::lineNumberAreaWidth()
{
    int digits = 1;
    int max = qMax(1, blockCount());
    while (max >= 10) {
        max /= 10;
        ++digits;
    }
    return 3 + fontMetrics().horizontalAdvance(QLatin1Char('9')) * digits;
}

void LineNumberArea::updateLineNumberAreaWidth(int /* newBlockCount */)
{
    setViewportMargins(lineNumberAreaWidth(), 0, 0, 0);
}

/* ---------- 滚动 / 更新 ---------- */
void LineNumberArea::updateLineNumberArea(const QRect &rect, int dy)
{
    if (dy)
        m_lineNumberWidget->scroll(0, dy);
    else
        m_lineNumberWidget->update(0, rect.y(),
                                   m_lineNumberWidget->width(),
                                   rect.height());

    if (rect.contains(viewport()->rect()))
        updateLineNumberAreaWidth(0);
}

/* ---------- 大小变化 ---------- */
void LineNumberArea::resizeEvent(QResizeEvent *event)
{
    QPlainTextEdit::resizeEvent(event);
    QRect cr = contentsRect();
    m_lineNumberWidget->setGeometry(QRect(cr.left(), cr.top(),
                                          lineNumberAreaWidth(),
                                          cr.height()));
}

/* ---------- 事件过滤：把 m_lineNumberWidget 的绘制事件抢过来 ---------- */
bool LineNumberArea::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == m_lineNumberWidget && event->type() == QEvent::Paint) {
        paintLineNumbers(static_cast<QPaintEvent*>(event));
        return true;                // 已处理
    }
    return QPlainTextEdit::eventFilter(obj, event);
}

/* ---------- 真正的行号绘制 ---------- */
void LineNumberArea::paintLineNumbers(QPaintEvent *event)
{
    if (!m_lineNumberVisible)
        return;

    QPainter painter(m_lineNumberWidget);
    painter.fillRect(event->rect(), QColor(255, 255, 200));

    QTextBlock block = firstVisibleBlock();
    int blockNumber = block.blockNumber();
    int top = qRound(blockBoundingGeometry(block).translated(contentOffset()).top());
    int bottom = top + qRound(blockBoundingRect(block).height());

    while (block.isValid() && top <= event->rect().bottom()) {
        if (block.isVisible() && bottom >= event->rect().top()) {
            QString number = QString::number(blockNumber + 1);
            painter.setPen(Qt::black);
            painter.drawText(0, top,
                             m_lineNumberWidget->width(),
                             fontMetrics().height(),
                             Qt::AlignRight,
                             number);
        }
        block = block.next();
        top = bottom;
        bottom = top + qRound(blockBoundingRect(block).height());
        ++blockNumber;
    }
}

// linenumberarea.cpp 末尾加上
void LineNumberArea::paintEvent(QPaintEvent *event)
{
    QPlainTextEdit::paintEvent(event);   // 交给基类完成正文绘制
}
