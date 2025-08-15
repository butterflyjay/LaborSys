#include "qcustable.h"
#include <QHeaderView>

/**
 * @brief QCusTable构造函数
 * @param parent 父控件指针
 *
 * 初始化表格视图、分页控件和相关参数
 */
QCusTable::QCusTable(QWidget *parent)
    : QWidget(parent), m_currentPage(1), m_totalCount(0), m_pageSize(20)
{
    QVBoxLayout* m_layout = new QVBoxLayout(this);

    // 初始化表格视图
    m_tableView = new QTableView(this);
    m_model = new QStandardItemModel(this);
    m_tableView->setModel(m_model);

    // 设置表格属性
    m_tableView->setGridStyle(Qt::DotLine);
    // m_tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); // 表头自适应宽度
    m_tableView->setEditTriggers(QTableView::NoEditTriggers); // 默认不可编辑
    m_tableView->setSelectionBehavior(QTableView::SelectRows); // 整行选择
    m_tableView->setAlternatingRowColors(true);
    // m_tableView->verticalHeader()->setVisible(false); // 隐藏行号

    // 初始化分页控件
    QHBoxLayout *pageLayout = new QHBoxLayout();
    m_prevBtn = new QPushButton("上一页");
    m_nextBtn = new QPushButton("下一页");
    m_pageInfoLabel = new QLabel("第 1 页 / 共 1 页");

    // 初始化每页显示条数设置控件
    m_pageSizeSpin = new QSpinBox(this);
    m_pageSizeSpin->setRange(10, 50); // 设置每页显示条数范围
    m_pageSizeSpin->setValue(m_pageSize); // 设置默认值
    // m_pageSizeSpin->setFixedWidth(80); // 固定宽度

    // 创建分页控制布局
    pageLayout->addWidget(m_prevBtn);
    pageLayout->addWidget(m_pageInfoLabel);
    pageLayout->addWidget(m_nextBtn);
    pageLayout->addStretch(); // 添加伸缩项
    pageLayout->addWidget(new QLabel("每页显示:", this));
    pageLayout->addWidget(m_pageSizeSpin);

    // 创建主布局
    m_layout->addWidget(m_tableView); // 添加表格视图
    m_layout->addLayout(pageLayout); // 添加分页控制布局

    // 连接信号槽
    connect(m_prevBtn, &QPushButton::clicked, this, &QCusTable::onPrevPage);
    connect(m_nextBtn, &QPushButton::clicked, this, &QCusTable::onNextPage);
    connect(m_pageSizeSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &QCusTable::onPageSizeChanged);

    // 更新分页信息显示
    updatePageInfo();
}

/**
 * @brief 设置表格表头
 * @param headers 表头字符串列表
 */
void QCusTable::setHeaders(const QStringList &headers)
{
    m_model->setColumnCount(headers.size()); // 设置列数
    m_model->setHorizontalHeaderLabels(headers); // 设置表头文本
}

/**
 * @brief 设置表格数据
 * @param data 二维QVariant列表形式的数据
 */
void QCusTable::setData(const QList<QList<QVariant>> &data)
{
    // 清除原有数据
    m_model->removeRows(0, m_model->rowCount());

    // 添加新数据
    for (int i = 0; i < data.size(); ++i)
    {
        m_model->insertRow(i); // 插入新行
        for (int j = 0; j < data[i].size(); ++j)
        {
            m_model->setData(m_model->index(i, j), data[i][j]); // 设置单元格数据
        }
    }
}

/**
 * @brief 设置表格是否为只读模式
 * @param readOnly true表示只读，false表示可编辑
 */
void QCusTable::setReadOnly(bool readOnly)
{
    if (readOnly)
        m_tableView->setEditTriggers(QTableView::NoEditTriggers); // 禁用编辑
    else
        m_tableView->setEditTriggers(QTableView::DoubleClicked | QTableView::SelectedClicked); // 允许编辑
}

/**
 * @brief 设置每页显示的数据条数
 * @param size 每页显示条数
 */
void QCusTable::setPageSize(int size)
{
    m_pageSize = size;
    m_pageSizeSpin->setValue(size); // 更新SpinBox显示
    updatePageInfo(); // 更新分页信息
}

/**
 * @brief 设置总数据条数
 * @param count 总数据条数
 */
void QCusTable::setTotalCount(int count)
{
    m_totalCount = count;
    updatePageInfo(); // 更新分页信息
}

/**
 * @brief 设置当前页码
 * @param page 页码(从1开始)
 */
void QCusTable::setCurrentPage(int page)
{
    m_currentPage = page;
    updatePageInfo(); // 更新分页信息
}

/**
 * @brief 获取当前页码
 * @return 当前页码(从1开始)
 */
int QCusTable::getCurrentPage() const
{
    return m_currentPage;
}

/**
 * @brief 获取每页显示条数
 * @return 每页显示条数
 */
int QCusTable::getPageSize() const
{
    return m_pageSize;
}

/**
 * @brief 获取总数据条数
 * @return 总数据条数
 */
int QCusTable::getTotalCount() const
{
    return m_totalCount;
}

/**
 * @brief 获取内部的表格视图指针
 * @return QTableView指针
 */
QTableView* QCusTable::tableView() const
{
    return m_tableView;
}

/**
 * @brief 上一页按钮点击槽函数
 */
void QCusTable::onPrevPage()
{
    if (m_currentPage > 1)
    {
        --m_currentPage;
        emit pageChanged(m_currentPage); // 发射页码改变信号
        updatePageInfo(); // 更新分页信息
    }
}

/**
 * @brief 下一页按钮点击槽函数
 */
void QCusTable::onNextPage()
{
    // 计算总页数
    int totalPages = (m_totalCount + m_pageSize - 1) / m_pageSize;

    if (m_currentPage < totalPages)
    {
        ++m_currentPage;
        emit pageChanged(m_currentPage); // 发射页码改变信号
        updatePageInfo(); // 更新分页信息
    }
}

/**
 * @brief 每页显示条数改变槽函数
 * @param size 新的每页显示条数
 */
void QCusTable::onPageSizeChanged(int size)
{
    m_pageSize = size;
    m_currentPage = 1; // 重置为第一页
    emit pageChanged(m_currentPage); // 发射页码改变信号
    updatePageInfo(); // 更新分页信息
}

/**
 * @brief 更新分页信息显示
 *
 * 更新页码显示文本和按钮状态
 */
void QCusTable::updatePageInfo()
{
    // 计算总页数(向上取整)
    int totalPages = (m_totalCount + m_pageSize - 1) / m_pageSize;
    if (totalPages == 0)
    {
        totalPages = 1;    // 至少显示1页
    }

    // 更新页码显示文本
    m_pageInfoLabel->setText(QString("第 %1 页 / 共 %2 页").arg(m_currentPage).arg(totalPages));

    // 更新按钮状态
    m_prevBtn->setEnabled(m_currentPage > 1); // 不是第一页时可点击上一页
    m_nextBtn->setEnabled(m_currentPage < totalPages); // 不是最后一页时可点击下一页
}
