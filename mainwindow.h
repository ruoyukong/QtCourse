#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTextEdit>
#include <QLabel>


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();


private slots:
    // 声明一个槽函数，用于更新状态栏信息
    void updateStatusBarInfo();
    //关于信息弹窗
    void onActionAboutTriggered();
    //查找弹窗
    void onActionFindTriggered();
    // 替换的弹窗
    void onActionReplaceTriggered();
    //新建等函数
    void onActionNewTriggered();
    void onActionOpenTriggered();
    void onActionSaveTriggered();
    void onActionSaveAsTriggered();
    // 复制等函数
    void onActionUndoTriggered();
    void onActionRedoTriggered();
    void onActionCutTriggered();
    void onActionCopyTriggered();
    void onActionPasteTriggered();
    void onActionSelectAllTriggered();
    // 新增：字体、颜色、自动换行操作的槽函数
    void onActionFontTriggered();
    void onActionFontColorTriggered();
    void onActionBackgroundColorTriggered();
    void onActionWrapTriggered();
    //显示隐藏
    void onActionToolBarTriggered();
    void onActionStatusBarTriggered();
    //查找实现函数
    void handleFindNext(const QString &text, bool caseSensitive, bool searchDown);
    //替换实现函数
    void handleReplaceCurrent(const QString &searchText, const QString &replaceText, bool caseSensitive, bool searchDown);
    void handleReplaceAll(const QString &searchText, const QString &replaceText, bool caseSensitive);
    // 新增：更新剪切、复制、粘贴按钮状态
    void updateEditActions();
    // 新增：显示/隐藏行号
    void onActionLineTriggered();



private:
    Ui::MainWindow *ui;
    QTextEdit *textEdit;
    QLabel *lengthLabel;
    QLabel *linesLabel;
    QLabel *lnColLabel;
    QLabel *nameLabel;
    QString currentFilePath; // 记录当前文件路径
    bool isTextModified;     // 标记文本是否被修改

    void newFile();  // 新增这行声明
    void saveFile(const QString &filePath); // 保存文件的通用函数
    void setWindowModified(bool modified);  // 更新窗口状态和标题
    // 初始化状态栏的私有函数
    void setupStatusBar();



};
#endif // MAINWINDOW_H
