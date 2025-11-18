#ifndef SERDIALOG_H
#define SERDIALOG_H

#include <QDialog>

namespace Ui {
class SerDialog;
}

class SerDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SerDialog(QWidget *parent = nullptr);
    ~SerDialog();

    // 获取用户输入的查找文本
    QString getSearchText() const;
    // 是否区分大小写
    bool isCaseSensitive() const;
    // 查找方向（true为向下，false为向上）
    bool isSearchDown() const;

signals:
    // 触发查找操作的信号
    void findNext(const QString &text, bool caseSensitive, bool searchDown);

private slots:
    void on_btFind_clicked();
    void on_btCancel_clicked();

private:
    Ui::SerDialog *ui;

};
#endif // SERDIALOG_H
