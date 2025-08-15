#ifndef QCUSTABLE_H
#define QCUSTABLE_H

#include <QWidget>
#include <QTableView>
#include <QStandardItemModel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QSpinBox>

/**
 * @brief 自定义表格控件类，支持分页显示
 *
 * 这个类封装了一个带有分页功能的表格视图，可以方便地显示大量数据。
 */
class QCusTable : public QWidget
{
    Q_OBJECT
public:
    /**
     * @brief 构造函数
     * @param parent 父控件指针
     */
    explicit QCusTable(QWidget *parent = nullptr);

    // 数据设置接口

    /**
     * @brief 设置表格表头
     * @param headers 表头字符串列表
     */
    void setHeaders(const QStringList &headers);

    /**
     * @brief 设置表格数据
     * @param data 二维QVariant列表形式的数据
     */
    void setData(const QList<QList<QVariant>> &data);

    /**
     * @brief 设置表格是否为只读模式
     * @param readOnly true表示只读，false表示可编辑
     */
    void setReadOnly(bool readOnly);

    /**
     * @brief 设置每页显示的数据条数
     * @param size 每页显示条数
     */
    void setPageSize(int size);

    /**
     * @brief 设置总数据条数
     * @param count 总数据条数
     */
    void setTotalCount(int count);

    /**
     * @brief 设置当前页码
     * @param page 页码(从0开始)
     */
    void setCurrentPage(int page);

    // 获取信息的接口

    /**
     * @brief 获取当前页码
     * @return 当前页码(从0开始)
     */
    int getCurrentPage() const;

    /**
     * @brief 获取每页显示条数
     * @return 每页显示条数
     */
    int getPageSize() const;

    /**
     * @brief 获取总数据条数
     * @return 总数据条数
     */
    int getTotalCount() const;

    /**
     * @brief 获取内部的表格视图指针
     * @return QTableView指针
     */
    QTableView* tableView() const;

signals:
    /**
     * @brief 页码改变信号
     * @param page 新的页码(从0开始)
     */
    void pageChanged(int page);

private slots:
    /**
     * @brief 上一页按钮点击槽函数
     */
    void onPrevPage();

    /**
     * @brief 下一页按钮点击槽函数
     */
    void onNextPage();

    /**
     * @brief 每页显示条数改变槽函数
     * @param size 新的每页显示条数
     */
    void onPageSizeChanged(int size);

private:
    // UI控件
    QTableView *m_tableView;        ///< 表格视图
    QStandardItemModel *m_model;    ///< 表格数据模型
    QPushButton *m_prevBtn;         ///< 上一页按钮
    QPushButton *m_nextBtn;         ///< 下一页按钮
    QLabel *m_pageInfoLabel;        ///< 页码信息标签
    QSpinBox *m_pageSizeSpin;       ///< 每页显示条数设置控件

    // 分页相关数据
    int m_currentPage;              ///< 当前页码(从0开始)
    int m_totalCount;               ///< 总数据条数
    int m_pageSize;                 ///< 每页显示条数
    /**
     * @brief 更新页码显示信息
     */
    void updatePageInfo();
};

#endif // QCUSTABLE_H
