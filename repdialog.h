#ifndef REPDIALOG_H
#define REPDIALOG_H

#include <QDialog>

namespace Ui {
class RepDialog;
}

class RepDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RepDialog(QWidget *parent = nullptr);
    ~RepDialog();
    // 获取用户输入的查找文本
    QString getSearchText() const;
    // 获取用户输入的替换文本
    QString getReplaceText() const;
    // 是否区分大小写
    bool isCaseSensitive() const;
    // 查找方向（true为向下，false为向上）
    bool isSearchDown() const;

signals:
    // 触发查找下一个操作的信号
    void findNext(const QString &searchText, bool caseSensitive, bool searchDown);
    // 触发替换当前匹配项操作的信号
    void replaceCurrent(const QString &searchText, const QString &replaceText, bool caseSensitive, bool searchDown);
    // 触发全部替换操作的信号
    void replaceAll(const QString &searchText, const QString &replaceText, bool caseSensitive);

private slots:
    void on_btFind_clicked();
    void on_btReplace_clicked();
    void on_btReplaceAll_clicked();
    void on_btCancel_clicked();

private:
    Ui::RepDialog *ui;
};

#endif // REPDIALOG_H
