#ifndef LINENUMBERAREA_H
#define LINENUMBERAREA_H

#include <QPlainTextEdit>
#include <QWidget>

class LineNumberArea : public QPlainTextEdit
{
    Q_OBJECT
public:
    explicit LineNumberArea(QWidget *parent = nullptr);
    void paintEvent(QPaintEvent *event) override;
    int lineNumberAreaWidth();
    void setLineNumberVisible(bool visible);
    bool isLineNumberVisible() const;   // 补这条

protected:
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void updateLineNumberAreaWidth(int newBlockCount);
    void updateLineNumberArea(const QRect &rect, int dy);

    void paintLineNumbers(QPaintEvent *event);

private:
    QWidget *m_lineNumberWidget;
    bool m_lineNumberVisible;
};

#endif // LINENUMBERAREA_H
