#include "MainWindow.h"
#include "ui_MainWindow.h"
#include <QTextCursor>
#include <QStatusBar>
#include <QFileDialog>
#include <QTextStream>
#include <QMessageBox>   // 用于消息框
#include <QFileInfo>     // 用于文件信息操作
#include <QFontDialog>
#include <QColorDialog>
#include <QClipboard>

#include "dialog.h"
#include "serdialog.h"
#include "repdialog.h"
#include "linenumberarea.h"




MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , currentFilePath("")
    , isTextModified(false)
{
    ui->setupUi(this);

    // 调用辅助函数来设置状态栏
    setupStatusBar();

    // 连接文本框的 cursorPositionChanged 信号到我们的槽函数
    // 这样每当光标移动或文本改变时，状态栏都会更新
    connect(ui->textEdit, &QPlainTextEdit::cursorPositionChanged, this, &MainWindow::updateStatusBarInfo);
    connect(ui->actionAbout, &QAction::triggered, this, &MainWindow::onActionAboutTriggered);
    connect(ui->actionFind, &QAction::triggered, this, &MainWindow::onActionFindTriggered);
    // 连接actionReplace的triggered信号到槽函数
    connect(ui->actionReplace, &QAction::triggered, this, &MainWindow::onActionReplaceTriggered);
    // 连接新建等信号与槽
    connect(ui->actionNew, &QAction::triggered, this, &MainWindow::onActionNewTriggered);
    connect(ui->actionOpen, &QAction::triggered, this, &MainWindow::onActionOpenTriggered);
    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::onActionSaveTriggered);
    connect(ui->actionSaveAs, &QAction::triggered, this, &MainWindow::onActionSaveAsTriggered);
    connect(ui->textEdit, &QPlainTextEdit::textChanged, this, [this]() {

        isTextModified = true;
        setWindowModified(true);

    });
    // 连接复制等操作信号
    connect(ui->actionUndo, &QAction::triggered, this, &MainWindow::onActionUndoTriggered);
    connect(ui->actionRedo, &QAction::triggered, this, &MainWindow::onActionRedoTriggered);
    connect(ui->actionCut, &QAction::triggered, this, &MainWindow::onActionCutTriggered);
    connect(ui->actionCopy, &QAction::triggered, this, &MainWindow::onActionCopyTriggered);
    connect(ui->actionPaste, &QAction::triggered, this, &MainWindow::onActionPasteTriggered);
    connect(ui->actionSelectAll, &QAction::triggered, this, &MainWindow::onActionSelectAllTriggered);
    // 新增：连接信号到 updateEditActions 函数
    connect(ui->textEdit, &QPlainTextEdit::textChanged, this, &MainWindow::updateEditActions);
    connect(ui->textEdit, &QPlainTextEdit::cursorPositionChanged, this, &MainWindow::updateEditActions);
    connect(QApplication::clipboard(), &QClipboard::dataChanged, this, &MainWindow::updateEditActions);

    // 字体颜色相关函数新增信号连接
    connect(ui->actionFont, &QAction::triggered, this, &MainWindow::onActionFontTriggered);
    connect(ui->actionFontColor, &QAction::triggered, this, &MainWindow::onActionFontColorTriggered);
    connect(ui->actionBackgroundColor, &QAction::triggered, this, &MainWindow::onActionBackgroundColorTriggered);
    connect(ui->actionWrap, &QAction::triggered, this, &MainWindow::onActionWrapTriggered);
    // 连接显示/隐藏工具栏的信号与槽
    connect(ui->actionToolbar, &QAction::triggered, this, &MainWindow::onActionToolBarTriggered);
    // 连接显示/隐藏状态栏的信号与槽
    connect(ui->actionStusBar, &QAction::triggered, this, &MainWindow::onActionStatusBarTriggered);
    // 连接 actionLine 到槽函数
    connect(ui->actionLine, &QAction::triggered, this, &MainWindow::onActionLineTriggered);

    // 初始状态：显示行号
    ui->actionLine->setChecked(true);
    // 调用我们新增的公共接口
    ui->textEdit->setLineNumberVisible(true);
    // 初始更新一次，确保程序启动时状态栏就有正确的信息

    updateStatusBarInfo();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// 新增：显示/隐藏行号
void MainWindow::onActionLineTriggered()
{
    bool isChecked = ui->actionLine->isChecked();
    // 调用公共接口来切换行号显示状态
    ui->textEdit->setLineNumberVisible(isChecked);
}
// 实现 setupStatusBar 辅助函数
void MainWindow::setupStatusBar()
{
    // 从 UI 中获取状态栏指针
    QStatusBar *statusBar = ui->statusbar;

    // 初始化各个标签
    lengthLabel = new QLabel("Length: 0", this);
    linesLabel = new QLabel("Lines: 1", this);
    lnColLabel = new QLabel("Ln 1, Col 1", this);
    nameLabel = new QLabel("陈思宇", this);

    // 设置标签样式，增加间距，使其美观
    lengthLabel->setStyleSheet("padding: 0 10px 0 10px; border-right: 1px solid #cccccc;");
    linesLabel->setStyleSheet("padding: 0 10px 0 10px; border-right: 1px solid #cccccc;");
    lnColLabel->setStyleSheet("padding: 0 10px 0 10px; border-right: 1px solid #cccccc;");
    nameLabel->setStyleSheet("padding: 0 10px;");

    // 将标签添加到状态栏
    // addWidget 会将它们添加到左侧，并且是动态的，当窗口缩小时可能会被隐藏
    statusBar->addPermanentWidget(lengthLabel);
    statusBar->addPermanentWidget(linesLabel);
    statusBar->addPermanentWidget(lnColLabel);
    statusBar->addPermanentWidget(nameLabel);
}

// 实现 updateStatusBarInfo 槽函数
void MainWindow::updateStatusBarInfo()
{
    // 获取文本框内容
    QString text = ui->textEdit->toPlainText();

    // 1. 计算字符长度
    int length = text.length();

    // 2. 计算行数
    int lines = text.isEmpty() ? 1 : text.count('\n') + 1;

    // 3. 获取当前光标位置
    QTextCursor cursor = ui->textEdit->textCursor();
    int currentLine = cursor.blockNumber() + 1; // blockNumber() 从 0 开始
    int currentColumn = cursor.columnNumber() + 1; // columnNumber() 从 0 开始

    // 更新标签文本
    lengthLabel->setText(QString("Length: %1").arg(length));
    linesLabel->setText(QString("Lines: %1").arg(lines));
    lnColLabel->setText(QString("Ln %1, Col %2").arg(currentLine).arg(currentColumn));
    // 名字标签是固定的，不需要更新
}
//关于弹窗
void MainWindow::onActionAboutTriggered()
{
    Dialog dlg;
    dlg.exec();
}
//查找弹窗
void MainWindow::onActionFindTriggered()
{

    SerDialog dlg;

    connect(&dlg, &SerDialog::findNext, this, &MainWindow::handleFindNext);
    dlg.exec();
}

//替换实现函数
void MainWindow::onActionReplaceTriggered()
{
    RepDialog dlg;
    connect(&dlg, &RepDialog::findNext, this, &MainWindow::handleFindNext);
    connect(&dlg, &RepDialog::replaceCurrent, this, &MainWindow::handleReplaceCurrent);
    connect(&dlg, &RepDialog::replaceAll, this, &MainWindow::handleReplaceAll);
    dlg.exec();
}



void MainWindow::handleReplaceCurrent(const QString &searchText, const QString &replaceText, bool caseSensitive, bool searchDown)
{
    QTextCursor cursor = ui->textEdit->textCursor();

    // 1. 检查是否有选中的文本
    if (!cursor.hasSelection()) {
        // 如果没有选中的文本，则执行一次查找操作
        QTextDocument::FindFlags flags;
        if (caseSensitive) flags |= QTextDocument::FindCaseSensitively;
        if (!searchDown) flags |= QTextDocument::FindBackward;

        QTextCursor foundCursor = ui->textEdit->document()->find(searchText, cursor, flags);
        if (foundCursor.isNull()) {
            QString msg = searchDown ? "已到达文档末尾" : "已到达文档开头";
            QMessageBox::information(this, "替换结果", msg + "，未找到可替换的匹配项。");
            return;
        } else {
            // 找到了，更新光标以选中该文本
            ui->textEdit->setTextCursor(foundCursor);
            cursor = foundCursor; // 更新 cursor 变量
        }
    }

    // 2. 检查选中的文本是否与查找文本匹配（考虑大小写）
    QString selectedText = cursor.selectedText();
    bool isMatch = caseSensitive ? (selectedText == searchText) : (selectedText.toLower() == searchText.toLower());

    if (isMatch) {
        // 3. 执行替换
        cursor.insertText(replaceText);
        isTextModified = true;
        setWindowModified(true);

        // 4. 替换后自动查找下一个，以方便连续替换
        QTextDocument::FindFlags flags;
        if (caseSensitive) flags |= QTextDocument::FindCaseSensitively;
        if (!searchDown) flags |= QTextDocument::FindBackward;

        QTextCursor nextCursor = ui->textEdit->document()->find(searchText, cursor, flags);
        if (!nextCursor.isNull()) {
            ui->textEdit->setTextCursor(nextCursor);
        } else {
            QMessageBox::information(this, "替换完成", "替换成功，已到达文档末尾。");
        }
    } else {
        QMessageBox::warning(this, "替换失败", "当前选中的文本与要查找的文本不匹配。");
    }
}

void MainWindow::handleReplaceAll(const QString &searchText, const QString &replaceText, bool caseSensitive)
{
    QTextDocument *doc = ui->textEdit->document();
    QTextCursor cursor(doc);
    int count = 0;

    QTextDocument::FindFlags flags;
    if (caseSensitive) flags |= QTextDocument::FindCaseSensitively;

    while (!cursor.isNull() && !cursor.atEnd()) {
        cursor = doc->find(searchText, cursor, flags);
        if (!cursor.isNull()) {
            cursor.insertText(replaceText);
            count++;
        }
    }

    QMessageBox::information(this, "替换结果", QString("共替换 %1 处").arg(count));
    isTextModified = true;
    setWindowModified(true);
}

// 新建文件
void MainWindow::onActionNewTriggered()
{
    if (isTextModified) {
        QMessageBox::StandardButton reply = QMessageBox::question(
            this, "提示", "当前文件已修改，是否保存？",
            QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel
            );
        if (reply == QMessageBox::Yes) {
            onActionSaveTriggered();
            if (!isTextModified) { // 保存后不再修改
                newFile();
            }
        } else if (reply == QMessageBox::No) {
            newFile();
        }
    } else {
        newFile();
    }
}

void MainWindow::newFile()
{
    ui->textEdit->clear();
    currentFilePath = "";
    isTextModified = false;
    setWindowTitle("未命名 - 文本编辑器");
    setWindowModified(false);
}

// 打开文件
void MainWindow::onActionOpenTriggered()
{
    if (isTextModified) {
        QMessageBox::StandardButton reply = QMessageBox::question(
            this, "提示", "当前文件已修改，是否保存？",
            QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel
            );
        if (reply == QMessageBox::Yes) {
            onActionSaveTriggered();
            if (isTextModified) return; // 保存后用户取消则返回
        } else if (reply == QMessageBox::Cancel) {
            return;
        }
    }

    QString filePath = QFileDialog::getOpenFileName(
        this, "打开文件", "", "文本文件 (*.txt);;所有文件 (*)"
        );
    if (!filePath.isEmpty()) {
        QFile file(filePath);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&file);
           ui->textEdit->setPlainText(in.readAll());
            file.close();
            currentFilePath = filePath;
            isTextModified = false;
            setWindowTitle(QFileInfo(filePath).fileName() + " - 文本编辑器");
            setWindowModified(false);
        } else {
            QMessageBox::warning(this, "错误", "无法打开文件：" + file.errorString());
        }
    }
}

// 保存文件
void MainWindow::onActionSaveTriggered()
{
    if (currentFilePath.isEmpty()) {
        onActionSaveAsTriggered();
    } else {
        saveFile(currentFilePath);
    }
}

// 另存为文件
void MainWindow::onActionSaveAsTriggered()
{
    QString filePath = QFileDialog::getSaveFileName(
        this, "另存为", "", "文本文件 (*.txt);;所有文件 (*)"
        );
    if (!filePath.isEmpty()) {
        saveFile(filePath);
        currentFilePath = filePath;
        setWindowTitle(QFileInfo(filePath).fileName() + " - 文本编辑器");
    }
}

// 保存文件的通用函数
void MainWindow::saveFile(const QString &filePath)
{
    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << ui->textEdit->toPlainText();
        file.close();
        isTextModified = false;
        setWindowModified(false);
        QMessageBox::information(this, "提示", "文件保存成功");
    } else {
        QMessageBox::warning(this, "错误", "无法保存文件：" + file.errorString());
    }
}

// 更新窗口状态和标题
void MainWindow::setWindowModified(bool modified)
{
    isTextModified = modified;
    QString title = QFileInfo(currentFilePath).fileName();
    if (title.isEmpty()) title = "未命名";
    setWindowTitle(title + (modified ? "*" : "") + " - 文本编辑器");
    QMainWindow::setWindowModified(modified);
}

// 新增：编辑操作槽函数实现
void MainWindow::onActionUndoTriggered()
{
    ui->textEdit->undo();
}

void MainWindow::onActionRedoTriggered()
{
    ui->textEdit->redo();
}

void MainWindow::onActionCutTriggered()
{
    ui->textEdit->cut();
}

void MainWindow::onActionCopyTriggered()
{
    ui->textEdit->copy();
}

void MainWindow::onActionPasteTriggered()
{
    ui->textEdit->paste();
}

void MainWindow::onActionSelectAllTriggered()
{
    ui->textEdit->selectAll();
}
// 新增：更新剪切、复制、粘贴按钮状态
void MainWindow::updateEditActions()
{
    QTextCursor cursor = ui->textEdit->textCursor();
    bool hasSelection = cursor.hasSelection(); // 是否有文本被选中

    // 剪切和复制按钮：只有当有文本被选中时才可用
    ui->actionCut->setEnabled(hasSelection);
    ui->actionCopy->setEnabled(hasSelection);

    // 粘贴按钮：只有当剪贴板中有文本时才可用
    const QClipboard *clipboard = QApplication::clipboard();
    bool canPaste = !clipboard->text().isEmpty();
    ui->actionPaste->setEnabled(canPaste);
}
// 字体等槽函数实现
void MainWindow::onActionFontTriggered()
{
    bool ok;
    QFont font = QFontDialog::getFont(&ok, ui->textEdit->font(), this, "选择字体");
    if (ok) {
        ui->textEdit->setFont(font);
    }
}

void MainWindow::onActionFontColorTriggered()
{
    // 弹出颜色选择框，默认黑色，标题改为中文（避免乱码）
    QColor color = QColorDialog::getColor(Qt::black, this, u8"选择字体颜色");
    if (color.isValid()){


        // 关键：合并当前文本格式（让设置立即生效）
        ui->textEdit->setStyleSheet(QString("QPlainTextEdit{color:%1}").arg(color.name()));



    }




}

void MainWindow::onActionBackgroundColorTriggered()
{
    QColor color = QColorDialog::getColor(Qt::white, this, "选择背景颜色");
    if (color.isValid()) {
        ui->textEdit->setStyleSheet(QString("background-color: %1;").arg(color.name()));
    }
}

void MainWindow::onActionWrapTriggered()
{
    ui->textEdit->setLineWrapMode(ui->actionWrap->isChecked()
                                  ? QPlainTextEdit::WidgetWidth
                                  : QPlainTextEdit::NoWrap);
}
// 显示/隐藏工具栏
void MainWindow::onActionToolBarTriggered()
{
    bool isVisible = !ui->toolBar->isVisible();
    ui->toolBar->setVisible(isVisible);
}
// 显示/隐藏状态栏
void MainWindow::onActionStatusBarTriggered()
{
    bool isVisible = !statusBar()->isVisible();
    statusBar()->setVisible(isVisible);
}
//查找实现函数

void MainWindow::handleFindNext(const QString &text, bool caseSensitive, bool searchDown)
{
    QTextDocument *doc = ui->textEdit->document();
    QTextCursor cursor = ui->textEdit->textCursor();
    QTextDocument::FindFlags flags;

    if (caseSensitive) {
        flags |= QTextDocument::FindCaseSensitively;
    }
    if (!searchDown) {
        flags |= QTextDocument::FindBackward;
    }

    QTextCursor foundCursor = doc->find(text, cursor, flags);
    if (foundCursor.isNull()) {
        // 到达文档末尾/开头，提示用户
        QString msg = searchDown ? "已到达文档末尾" : "已到达文档开头";
        QMessageBox::information(this, "查找结果", msg + "，未找到下一个匹配项");
    } else {
        ui->textEdit->setTextCursor(foundCursor);
    }
}

