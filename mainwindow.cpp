#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <cmath>
#include <QDebug>
#include <QKeyEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_currentInput("0")      // 显示屏初始值
    , m_pendingOperation("")   // 等待执行的运算符
    , m_pendingValue(0.0)      // 等待运算的数值
    , m_isNewInput(true)       // 是否开始新数字输入
    , m_isCalculated(false)    // 是否刚完成计算
{
    ui->setupUi(this);


    // 样式表
    setStyleSheet(R"(
        MainWindow { background-color: #c0c0c0; border: none; }
        QLineEdit#display {
            background-color: #000000; color: white; font-size: 48px;
            text-align: right; padding: 10px 15px; border: none;
            font-family: Arial;
        }
        QPushButton {
            font-size: 20px; border: none; min-width: 80px; min-height: 60px;
            background-color: #d0d0d0; color: #000000;
            border-bottom: 1px solid #a0a0a0; border-right: 1px solid #a0a0a0;
        }
        QPushButton:hover { background-color: #b0b0b0; }
        QPushButton:nth-child(4n) { border-right: none; }
        QPushButton:nth-last-child(-n+4) { border-bottom: none; }
        QPushButton#btnBaifen, QPushButton#btnCE, QPushButton#btnC, QPushButton#btnDelete,
        QPushButton#btn05, QPushButton#btn22, QPushButton#btn21, QPushButton#btnDivide,
        QPushButton#BTNnum7, QPushButton#BTNnum8, QPushButton#BTNnum9, QPushButton#btnRide,
        QPushButton#BTNnum4, QPushButton#BTNnum5, QPushButton#BTNnum6, QPushButton#btnReduct,
        QPushButton#BTNnum1, QPushButton#BTNnum2, QPushButton#BTNnum3, QPushButton#btnAdd,
        QPushButton#btnAb, QPushButton#BTNnum0, QPushButton#btnD, QPushButton#btnEqual {
            background-color: #e0e0e0;
        }
        QPushButton#btnEqual:hover { background-color: #a0a0a0; }
    )");

    // 按钮绑定逻辑（保持不变）
    connect(ui->BTNnum0, &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->BTNnum1, &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->BTNnum2, &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->BTNnum3, &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->BTNnum4, &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->BTNnum5, &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->BTNnum6, &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->BTNnum7, &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->BTNnum8, &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->BTNnum9, &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->btnD, &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);

    connect(ui->btnAdd, &QPushButton::clicked, this, &MainWindow::on_operatorButton_clicked);
    connect(ui->btnReduct, &QPushButton::clicked, this, &MainWindow::on_operatorButton_clicked);
    connect(ui->btnRide, &QPushButton::clicked, this, &MainWindow::on_operatorButton_clicked);
    connect(ui->btnDivide, &QPushButton::clicked, this, &MainWindow::on_operatorButton_clicked);

    connect(ui->btnC, &QPushButton::clicked, this, &MainWindow::on_clearAll_clicked);
    connect(ui->btnCE, &QPushButton::clicked, this, &MainWindow::on_clearEntry_clicked);
    connect(ui->btnDelete, &QPushButton::clicked, this, &MainWindow::on_backspace_clicked);
    connect(ui->btnAb, &QPushButton::clicked, this, &MainWindow::on_toggleSign_clicked);
    connect(ui->btnEqual, &QPushButton::clicked, this, &MainWindow::on_calculate_clicked);

    connect(ui->btnBaifen, &QPushButton::clicked, this, &MainWindow::on_percent_clicked);
    connect(ui->btn21, &QPushButton::clicked, this, &MainWindow::on_squareRoot_clicked);
    connect(ui->btn22, &QPushButton::clicked, this, &MainWindow::on_square_clicked);
    connect(ui->btn05, &QPushButton::clicked, this, &MainWindow::on_reciprocal_clicked);

    updateDisplay();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updateDisplay()
{
    ui->display->setText(m_currentInput);
}

// 核心修复：数字/小数点输入逻辑，确保运算符后输入数字会追加
void MainWindow::on_digitButton_clicked()
{
    QPushButton *clickedButton = qobject_cast<QPushButton*>(sender());
    if (!clickedButton) return;

    QString buttonText = clickedButton->text();

    // 场景1：刚完成计算，直接替换为新数字
    if (m_isCalculated) {
        m_currentInput = buttonText;
        m_isCalculated = false;
        m_isNewInput = false;
    }
    // 场景2：新输入状态（刚输入运算符或初始/清除后）
    else if (m_isNewInput) {
        // 核心修复：初始0或清除后的0，输入非0数字时直接替换0
        if (m_currentInput == "0" && buttonText != "0" && buttonText != ".") {
            m_currentInput = buttonText; // 替换0为新数字（如0→1，避免01）
        } else {
            m_currentInput += buttonText; // 输入0或.时正常追加（如0→0.或0→00）
        }
        m_isNewInput = false;
    }
    // 场景3：正常输入中，处理前缀0
    else {
        if (buttonText == "." && m_currentInput.contains(".")) return; // 禁止重复小数点

        // 若当前是纯0，输入非0数字则替换（如0→1，0.→1.）
        if (m_currentInput == "0" && buttonText != "." && buttonText != "0") {
            m_currentInput = buttonText;
        }
        // 若当前以运算符+0结尾，输入非0数字则替换末尾0（如1+0→1+1）
        // 修正后：用QString的endsWith + 字符列表判断，替代正则表达式
        else if ( (m_currentInput.endsWith("+0") || m_currentInput.endsWith("-0") ||
                  m_currentInput.endsWith("×0") || m_currentInput.endsWith("÷0")) &&
                 buttonText != "." && buttonText != "0" ) {
            m_currentInput.chop(1); // 删除末尾的0
            m_currentInput += buttonText; // 替换为新数字
        }
        else {
            m_currentInput += buttonText; // 其他情况正常追加
        }
    }

    updateDisplay();
}

// 运算符处理逻辑（保持自动计算并拼接，但调整新输入标记）
void MainWindow::on_operatorButton_clicked()
{
    QPushButton *clickedButton = qobject_cast<QPushButton*>(sender());
    if (!clickedButton) return;

    QString newOp = clickedButton->text();

    // 1. 已有等待运算，先计算上一步
    if (!m_pendingOperation.isEmpty()) {
        QString currentNumStr = m_currentInput.split(m_pendingOperation).last();
        double currentValue = currentNumStr.toDouble();
        double result = 0.0;
        bool hasError = false;

        if (m_pendingOperation == "+") result = m_pendingValue + currentValue;
        else if (m_pendingOperation == "-") result = m_pendingValue - currentValue;
        else if (m_pendingOperation == "×") result = m_pendingValue * currentValue;
        else if (m_pendingOperation == "÷") {
            if (currentValue == 0) {
                m_currentInput = "Error";
                hasError = true;
            } else {
                result = m_pendingValue / currentValue;
            }
        }

        if (hasError) {
            m_pendingOperation = "";
            m_pendingValue = 0.0;
            m_isNewInput = true;
            updateDisplay();
            return;
        }

        m_currentInput = QString::number(result, 'g', 15);  // 显示计算结果
        m_pendingValue = result;
    }
    // 2. 无等待运算，直接用当前输入作为待运算值
    else {
        m_pendingValue = m_currentInput.toDouble();
    }

    // 拼接新运算符，并标记为新输入状态（等待输入下一个数字）
    m_currentInput += newOp;
    m_pendingOperation = newOp;
    m_isNewInput = true;  // 关键：允许后续数字追加到运算符后
    updateDisplay();
}

// 清除所有状态（保持不变）
void MainWindow::on_clearAll_clicked()
{
    m_currentInput = "0";
    m_pendingOperation = "";
    m_pendingValue = 0.0;
    m_isNewInput = true;
    m_isCalculated = false;
    updateDisplay();
}

// 清除当前输入（仅清空当前数字，保留运算符）
void MainWindow::on_clearEntry_clicked()
{
    if (m_pendingOperation.isEmpty()) {
        // 无运算符时，直接重置为0
        m_currentInput = "0";
    } else {
        // 有运算符时，只清除运算符后的数字，保留“前缀+运算符”
        m_currentInput = m_currentInput.left(m_currentInput.lastIndexOf(m_pendingOperation) + 1);
    }
    m_isNewInput = true;
    updateDisplay();
}

// 退格处理（支持删除算式中的字符）
void MainWindow::on_backspace_clicked()
{
    if (m_currentInput == "Error") {
        m_currentInput = "0";
        m_pendingOperation = "";
        m_pendingValue = 0.0;
        m_isNewInput = true;
        updateDisplay();
        return;
    }

    if (m_currentInput.length() > 1) {
        m_currentInput.chop(1);  // 删除最后一个字符
        // 若删除后是运算符，标记为新输入状态
        if (m_currentInput.endsWith("+") || m_currentInput.endsWith("-") ||
            m_currentInput.endsWith("×") || m_currentInput.endsWith("÷")) {
            m_pendingOperation = m_currentInput.right(1);
            m_pendingValue = m_currentInput.left(m_currentInput.length() - 1).toDouble();
            m_isNewInput = true;
        }
    } else {
        m_currentInput = "0";
        m_isNewInput = true;
    }
    updateDisplay();
}

// 正负号切换（彻底修复负数无法转正问题，如-2→2）
// 槽函数：切换当前显示数字的正负号
void MainWindow::on_toggleSign_clicked()
{
    double value = m_currentInput.toDouble();
    m_currentInput = QString::number(value * -1, 'g', 15);
    updateDisplay();
}

// 计算最终结果
void MainWindow::on_calculate_clicked()
{
    if (m_pendingOperation.isEmpty() || m_currentInput == "Error") return;

    QString currentNumStr = m_currentInput.split(m_pendingOperation).last();
    if (currentNumStr.isEmpty()) currentNumStr = "0";  // 处理空数字
    double currentValue = currentNumStr.toDouble();
    double result = 0.0;
    bool hasError = false;

    if (m_pendingOperation == "+") result = m_pendingValue + currentValue;
    else if (m_pendingOperation == "-") result = m_pendingValue - currentValue;
    else if (m_pendingOperation == "×") result = m_pendingValue * currentValue;
    else if (m_pendingOperation == "÷") {
        if (currentValue == 0) {
            m_currentInput = "Error";
            hasError = true;
        } else {
            result = m_pendingValue / currentValue;
        }
    }

    if (!hasError) {
        m_currentInput = QString::number(result, 'g', 15);
        m_pendingValue = result;
    }

    m_pendingOperation = "";
    m_isNewInput = true;
    m_isCalculated = true;
    updateDisplay();
}

// 百分比、平方根、平方、倒数函数（保持对最后一个数字的处理）
void MainWindow::on_percent_clicked()
{
    if (m_currentInput == "Error") return;

    int lastOpIndex = -1;
    for (const QString &op : {"+", "-", "×", "÷"}) {
        int idx = m_currentInput.lastIndexOf(op);
        if (idx > lastOpIndex) lastOpIndex = idx;
    }

    if (lastOpIndex != -1) {
        QString prefix = m_currentInput.left(lastOpIndex + 1);
        QString numStr = m_currentInput.right(m_currentInput.length() - lastOpIndex - 1);
        if (numStr.isEmpty()) numStr = "0";
        double num = numStr.toDouble() / 100.0;
        m_currentInput = prefix + QString::number(num, 'g', 15);
    } else {
        double value = m_currentInput.toDouble() / 100.0;
        m_currentInput = QString::number(value, 'g', 15);
    }
    updateDisplay();
}

void MainWindow::on_squareRoot_clicked()
{
    if (m_currentInput == "Error") return;

    int lastOpIndex = -1;
    for (const QString &op : {"+", "-", "×", "÷"}) {
        int idx = m_currentInput.lastIndexOf(op);
        if (idx > lastOpIndex) lastOpIndex = idx;
    }

    if (lastOpIndex != -1) {
        QString prefix = m_currentInput.left(lastOpIndex + 1);
        QString numStr = m_currentInput.right(m_currentInput.length() - lastOpIndex - 1);
        if (numStr.isEmpty()) numStr = "0";
        double num = numStr.toDouble();
        m_currentInput = (num >= 0) ? prefix + QString::number(sqrt(num), 'g', 15) : "Error";
    } else {
        double value = m_currentInput.toDouble();
        m_currentInput = (value >= 0) ? QString::number(sqrt(value), 'g', 15) : "Error";
    }
    m_isNewInput = true;
    updateDisplay();
}

void MainWindow::on_square_clicked()
{
    if (m_currentInput == "Error") return;

    int lastOpIndex = -1;
    for (const QString &op : {"+", "-", "×", "÷"}) {
        int idx = m_currentInput.lastIndexOf(op);
        if (idx > lastOpIndex) lastOpIndex = idx;
    }

    if (lastOpIndex != -1) {
        QString prefix = m_currentInput.left(lastOpIndex + 1);
        QString numStr = m_currentInput.right(m_currentInput.length() - lastOpIndex - 1);
        if (numStr.isEmpty()) numStr = "0";
        double num = numStr.toDouble();
        m_currentInput = prefix + QString::number(pow(num, 2), 'g', 15);
    } else {
        double value = m_currentInput.toDouble();
        m_currentInput = QString::number(pow(value, 2), 'g', 15);
    }
    m_isNewInput = true;
    updateDisplay();
}

void MainWindow::on_reciprocal_clicked()
{
    if (m_currentInput == "Error") return;

    int lastOpIndex = -1;
    for (const QString &op : {"+", "-", "×", "÷"}) {
        int idx = m_currentInput.lastIndexOf(op);
        if (idx > lastOpIndex) lastOpIndex = idx;
    }

    if (lastOpIndex != -1) {
        QString prefix = m_currentInput.left(lastOpIndex + 1);
        QString numStr = m_currentInput.right(m_currentInput.length() - lastOpIndex - 1);
        if (numStr.isEmpty()) numStr = "0";
        double num = numStr.toDouble();
        m_currentInput = (num != 0) ? prefix + QString::number(1.0 / num, 'g', 15) : "Error";
    } else {
        double value = m_currentInput.toDouble();
        m_currentInput = (value != 0) ? QString::number(1.0 / value, 'g', 15) : "Error";
    }
    m_isNewInput = true;
    updateDisplay();
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_0) {
        ui->BTNnum0->animateClick();
    }
    if (event->key() == Qt::Key_1) {
        ui->BTNnum1->animateClick();
    }
    if (event->key() == Qt::Key_2) {
        ui->BTNnum2->animateClick();
    }
    if (event->key() == Qt::Key_3) {
        ui->BTNnum3->animateClick();
    }
    if (event->key() == Qt::Key_4) {
        ui->BTNnum4->animateClick();
    }
    if (event->key() == Qt::Key_5) {
        ui->BTNnum5->animateClick();
    }
    if (event->key() == Qt::Key_6) {
        ui->BTNnum6->animateClick();
    }
    if (event->key() == Qt::Key_7) {
        ui->BTNnum7->animateClick();
    }
    if (event->key() == Qt::Key_8) {
        ui->BTNnum8->animateClick();
    }
    if (event->key() == Qt::Key_9) {
        ui->BTNnum9->animateClick();
    }
    // 可以继续添加其他按键（如运算符、功能键）的映射
    if (event->key() == Qt::Key_Period) {  // 小数点
        ui->btnD->animateClick();
    }
    if (event->key() == Qt::Key_Plus) {    // 加号
        ui->btnAdd->animateClick();
    }
    if (event->key() == Qt::Key_Minus) {   // 减号
        ui->btnReduct->animateClick();
    }
    if (event->key() == Qt::Key_Asterisk) { // 乘号(*)
        ui->btnRide->animateClick();
    }
    if (event->key() == Qt::Key_Slash) {   // 除号(/)
        ui->btnDivide->animateClick();
    }
    if (event->key() == Qt::Key_Enter || event->key() == Qt::Key_Return) { // 回车(=)
        ui->btnEqual->animateClick();
    }
    if (event->key() == Qt::Key_Backspace) { // 退格
        ui->btnDelete->animateClick();
    }
    if (event->key() == Qt::Key_Delete) {  // 删除(C)
        ui->btnC->animateClick();
    }
}

