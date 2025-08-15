#ifndef MAINWINDOW_H
#define MAINWINDOW_H

// 防止头文件重复包含的预处理指令

// 包含Qt框架中的各种头文件
#include <QDebug>
#include <QMainWindow>       // 主窗口基类
#include <QListWidget>       // 列表控件
#include <QStackedWidget>    // 堆叠窗口控件
#include <QTableView>        // 表格视图
#include <QPushButton>       // 按钮控件
#include <QLabel>            // 标签控件
#include <QLineEdit>         // 单行文本输入框
#include <QComboBox>         // 下拉选择框
#include <QVBoxLayout>       // 垂直布局
#include <QHBoxLayout>       // 水平布局
#include <QMessageBox>       // 消息提示框
#include <QSpinBox>          // 数字微调框
#include <QFileDialog>
#include "qcustable.h"
#include "utils.h"
#include "qcuscard.h"


// 主窗口类定义，继承自QMainWindow
class MainWindow : public QMainWindow
{
    Q_OBJECT  // Qt的元对象系统宏，用于支持信号和槽机制

public:
    // 构造函数，parent参数指定父窗口，默认为nullptr(无父窗口)
    MainWindow(QWidget *parent = nullptr);
    // 析构函数
    ~MainWindow();

private slots:
    // 槽函数：当菜单项被点击时触发
    void onMenuClicked(QListWidgetItem *item);
    // 槽函数：当查看支付信息按钮被点击时触发
    void onViewPaymentInfoClicked(QString num);
    // 槽函数：当会审表页码发生变化触发
    void onJointReviewPageChanged(int page);
    // 槽函数：当支付表页码发生变化触发
    void onPaymentPageChanged(int page);

private:
    // 创建界面
    void setupUI();
    void initProjectPortal(QStackedWidget* stackedWidget);
    // 创建会审表页面
    void initJointReview(QStackedWidget* stackedWidget);
    // 创建支付表页面
    void initPaymentPage(QStackedWidget* stackedWidget);

    // 左侧菜单列表控件
    QListWidget *menuListWidget;
    // 堆叠窗口控件，用于实现多页面切换
    QStackedWidget *stackedWidget;
    //数据库连接对象
    QSqlDatabase db;

    QCusTable *jointReviewTable;
    QCusTable *paymentTable;
};

#endif // MAINWINDOW_H
