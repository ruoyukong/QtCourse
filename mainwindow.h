#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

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

private:
    Ui::MainWindow *ui;

    // --- 计算器状态变量 ---
    QString m_currentInput;      // 存储当前显示的数字字符串
    QString m_pendingOperation;  // 存储等待执行的运算符 (+, -, ×, ÷)
    double m_pendingValue;       // 存储等待运算的第一个操作数
    bool m_isNewInput;           // 标记是否应该开始输入新数字（例如，在按下运算符或等号后）
    bool m_isCalculated;         // 新增的成员变量声明

    // --- 辅助函数 ---
    void updateDisplay();        // 更新显示屏上的内容


private slots:
// --- 数字和小数点按钮 ---
void on_digitButton_clicked();

// --- 运算符按钮 (+, -, ×, ÷) ---
void on_operatorButton_clicked();

// --- 功能按钮 (C, CE, =, 退格, +/- 等) ---
void on_clearAll_clicked();       // 对应 "C" 按钮
void on_clearEntry_clicked();     // 对应 "CE" 按钮
void on_backspace_clicked();      // 对应 "←" 按钮
void on_toggleSign_clicked();     // 对应 "+/-" 按钮
void on_calculate_clicked();      // 对应 "=" 按钮


// --- 特殊函数按钮 (%, √, x², 1/x) ---
void on_percent_clicked();
void on_squareRoot_clicked();
void on_square_clicked();
void on_reciprocal_clicked();
virtual void keyPressEvent(QKeyEvent *event);


};


#endif // MAINWINDOW_H

