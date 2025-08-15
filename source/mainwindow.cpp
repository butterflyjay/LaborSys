#include "mainwindow.h"
#include "xlsxdocument.h"
#include "xlsxchartsheet.h"
#include "xlsxcellrange.h"
#include "xlsxchart.h"
#include "xlsxrichstring.h"
#include "xlsxworkbook.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI(); // 调用UI初始化函数
}

MainWindow::~MainWindow()
{
    // 空实现，Qt的对象树机制会自动管理子对象的销毁
}

void MainWindow::setupUI()
{
    setWindowTitle("劳务信息");  // 设置窗口标题
    resize(1000, 600);  // 设置窗口初始大小为1000x600像素
    //设置数据库连接
    db = qx::QxSqlDatabase::getSingleton()->getDatabase();
    // 创建中央部件（QMainWindow必须有中央部件）
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);  // 设置中央部件

    // 创建主布局（水平布局）
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    // 创建左侧菜单栏
    menuListWidget = new QListWidget(this);  // 创建列表控件
    menuListWidget->setFixedWidth(200);  // 固定宽度为200像素
    QStringList strList = {"项目门户", "会审表", "支付表"};
    for(int i = 0; i < strList.size(); ++i)
    {
        QListWidgetItem *it = new QListWidgetItem();
        it->setSizeHint(QSize(50, 35));
        it->setText(strList.at(i));
        menuListWidget->insertItem(i, it);
    }
    menuListWidget->setCurrentRow(0);  // 默认选中第一项

    // 创建右侧内容区域（堆叠窗口）
    stackedWidget = new QStackedWidget(this);  // 创建堆叠窗口控件

    initProjectPortal(stackedWidget);
    initJointReview(stackedWidget);
    initPaymentPage(stackedWidget);

    // 将菜单和内容区域添加到主布局
    mainLayout->addWidget(menuListWidget);  // 左侧菜单
    mainLayout->addWidget(stackedWidget);   // 右侧内容区

    // 连接信号和槽（左侧菜单按钮点击切换页面）
    connect(menuListWidget, &QListWidget::itemClicked, this, &MainWindow::onMenuClicked, Qt::UniqueConnection);
}

void MainWindow::initProjectPortal(QStackedWidget* stackedWidget)
{
    DashBoard* board = new DashBoard(this);
    stackedWidget->insertWidget(0, board);
}

// 初始化会审页面
void MainWindow::initJointReview(QStackedWidget* stackedWidget)
{
    QWidget* jointReviewBox = new QWidget(this);
    QVBoxLayout* boxLayout = new QVBoxLayout(jointReviewBox);  // 垂直布局

    // 创建搜索区域（水平布局）
    QHBoxLayout* searchLayout = new QHBoxLayout();
    QLineEdit* searchLineEdit = new QLineEdit();  // 搜索输入框
    searchLineEdit->setPlaceholderText("请输入项目名称或编号...");  // 设置提示文本
    QPushButton* searchBtn = new QPushButton("搜索");  // 搜索按钮
    QPushButton* importBtn = new QPushButton("导入");  // 导入按钮

    searchLayout->addWidget(searchLineEdit);  // 添加输入框
    searchLayout->addWidget(searchBtn);    // 添加按钮
    searchLayout->addWidget(importBtn);    // 导入按钮
    searchLayout->addStretch();  // 添加伸缩因子，使后面的控件靠右

    // // 创建项目表格
    QStringList headers = { "甲方编号", "翔云编码", "项目名称", "项目归属公司", "劳务公司", "交付中心",
                            "申请人", "申请日期", "付款类型", "结算标准", "施工队伍", "施工费",
                            "施工队自购材料", "签证/协调费", "录入费", "甲供材料", "审计付费", "考核扣款", "超额领料",
                            "评估考核", "扣款合计", "结算应付", "累计支付", "本次支付"
                          };

    jointReviewTable = new QCusTable(this);
    jointReviewTable->setHeaders(headers);

    onJointReviewPageChanged(jointReviewTable->getCurrentPage());

    // 将所有控件添加到项目布局
    boxLayout->addLayout(searchLayout);  // 搜索区域
    boxLayout->addWidget(jointReviewTable);
    stackedWidget->insertWidget(1, jointReviewBox);

    // 连接会审表的分页信号
    connect(jointReviewTable, &QCusTable::pageChanged, this, &MainWindow::onJointReviewPageChanged, Qt::UniqueConnection);

    // 搜索按钮点击事件
    connect(searchBtn, &QPushButton::clicked, this, [this]()
    {
        // 重置到第一页并重新加载数据
    });

    // 导入按钮点击事件
    connect(importBtn, &QPushButton::clicked, this, [this]()
    {
        Utils::FileInfo fileInfo;
        QString lastUsedDir = Utils::getLastUsedDir(fileInfo.SettingsSection, fileInfo.JointReviewExcel);
        QString filePath = QFileDialog::getOpenFileName(nullptr, "选择文件", lastUsedDir, "Excel文件(*.xlsx *.xls)");

        if(filePath.isEmpty())
        {
            return;
        }
        //记录上一次打开的文件夹
        // Utils::saveSetting(fileInfo.SettingsSection, fileInfo.JointReviewExcel, QFileInfo(filePath).absolutePath());

        QXlsx::Document xlsx(filePath);
        if(!xlsx.load())
        {
            qWarning() << "Failed to load Excel file";
            return;
        }

        QString fileMd5 = Utils::calcFileMd5(filePath);
        QSqlQuery query(db);
        query.prepare("SELECT COUNT(*) FROM t_import WHERE file_md5 = :md5");
        query.bindValue(":md5", fileMd5);

        if(query.exec() && query.next() && query.value(0).toInt() > 0)
        {
            QMessageBox::warning(this, "提示", "该Excel文件已导入,不能重复导入!");
            return;
        }
        Import i;
        i.file_md5 = fileMd5;
        QStringList projectCells = { "B2", "D2", "F2", "O3", "D3", "M3", "M2", "O2", "H3", "T3", "B3", "Q2"};
        Project p = Utils::initProjectEntity(xlsx, projectCells);

        QStringList settleCells = { "B6", "C6", "E5", "H5", "J5", "M5"};
        Settlement s = Utils::initSettlementEntity(xlsx, settleCells);
        s.xiangyun_code = p.xiangyun_code;
        s.application_date = p.application_date;

        QStringList approvedCells = { "B10", "C10", "D10", "E10", "F10", "G10", "H10", "I10", "J10", "K10", "L10", "M10", "N10", "O10", "P10", "Q10", "R10" };
        Approved a = Utils::initApprovedEntity(xlsx, approvedCells);
        a.xiangyun_code = p.xiangyun_code;
        a.application_date = p.application_date;

        /* TODO: 后期可能会改变，且有性能优化的点 */
        const int firstRow = 18;
        const int lastRow = xlsx.dimension().lastRow();
        const int colWidth = 18;
        QList<Payment> payList = Utils::initPaymentEntity(xlsx, firstRow, colWidth, lastRow);
        for(Payment &pay : payList)
        {
            pay.xiangyun_code = p.xiangyun_code;
            pay.application_date = p.application_date;
        }
        try
        {
            qx::QxSession session;
            //插入项目信息表
            session.insert(p);
            //插入结算信息表
            session.insert(s);
            //插入审定信息表
            session.insert(a);
            //插入支付表
            session.insert(payList);
            //插入导入表
            session.insert(i);
            if(!session.isValid())
            {
                qDebug() << "[QxOrm Session Error] " << session.firstError().text();
                return;
            }
            QMessageBox::information(nullptr, "Information", "数据插入成功");
        }
        catch (const std::exception &e)
        {
            qDebug() << "Exception occurred: " << e.what();
        }
    });
}

void MainWindow::initPaymentPage(QStackedWidget* stackedWidget)
{
    QWidget* paymentBox = new QWidget(this);
    QVBoxLayout* boxLayout = new QVBoxLayout(paymentBox);  // 垂直布局

    // 创建搜索区域（水平布局）
    QHBoxLayout* searchLayout = new QHBoxLayout();
    QLineEdit* searchLineEdit = new QLineEdit();  // 搜索输入框
    searchLineEdit->setPlaceholderText("请输入项目名称或编号...");  // 设置提示文本
    QPushButton* searchBtn = new QPushButton("搜索");  // 搜索按钮
    QPushButton* importBtn = new QPushButton("导入");  // 导入按钮

    searchLayout->addWidget(searchLineEdit);  // 添加输入框
    searchLayout->addWidget(searchBtn);    // 添加按钮
    searchLayout->addWidget(importBtn);    // 导入按钮
    searchLayout->addStretch();  // 添加伸缩因子，使后面的控件靠右

    //创建项目表格
    QStringList headers = { "翔云编码", "项目名称", "所属部门", "项目经理", "实施队伍", "财务辅助系统流程编码",
                            "本次支付劳务费(公司财务支付金额)", "公司财务支付时间", "劳务公司名称", "施工队长姓名",
                            "支付人员清单姓名", "身份证号码", "支付银行卡信息", "开户行信息", "上卡金额", "实际上卡金额",
                            "手续费", "劳务公司管理费", "税金", "个税", "联行号", "劳务公司支付时间",
                            "支付信息银行截图编号", "年龄是否超龄", "员工亲属", "支付月份", "备注"
                          };

    paymentTable = new QCusTable(this);
    paymentTable->setHeaders(headers);

    onPaymentPageChanged(paymentTable->getCurrentPage());

    // 将所有控件添加到项目布局
    boxLayout->addLayout(searchLayout);  // 搜索区域
    boxLayout->addWidget(paymentTable);
    stackedWidget->insertWidget(2, paymentBox);

    // 连接支付表的分页信号
    connect(paymentTable, &QCusTable::pageChanged, this, &MainWindow::onPaymentPageChanged, Qt::UniqueConnection);

    // 搜索按钮点击事件
    connect(searchBtn, &QPushButton::clicked, this, [this]()
    {
        // 重置到第一页并重新加载数据
    });


    // 导入按钮点击事件
    connect(importBtn, &QPushButton::clicked, this, [this]()
    {
        QString filePath = QFileDialog::getOpenFileName(nullptr, "选择文件", QDir::homePath(), "Excel文件(*.xlsx *.xls)");
        if(filePath.isEmpty())
        {
            qDebug() << "未选择文件";
            return;
        }

    });
}

// 菜单项点击事件处理
void MainWindow::onMenuClicked(QListWidgetItem *item)
{
    int index = menuListWidget->row(item);  // 获取点击项的索引
    stackedWidget->setCurrentIndex(index);  // 切换到对应的页面

    // 如果切换到项目列表页面（索引0），重新加载数据
}

// 查看支付信息按钮点击事件处理
void MainWindow::onViewPaymentInfoClicked(QString projectNum)
{
    // 显示一个简单的消息框（实际应用中应该显示详细支付信息）
    QMessageBox::information(this, "支付信息", "查看项目支付详情功能将在后续版本中实现");
}

void MainWindow::onJointReviewPageChanged(int page)
{
    qDebug() << "会审表页码改变到：" << page;

    //计算偏移量
    int offset = (page - 1) * jointReviewTable->getPageSize();
    int limit = jointReviewTable->getPageSize();

    QSqlQuery query(db);
    QString sqlStr = QString("SELECT p.party_a_no, p.xiangyun_code, p.project_name, p.owning_company, "
                             "p.labor_company, p.delivery_center, p.applicant, p.application_date, "
                             "p.payment_type, p.settlement_standard, pay.team_worker, pay.settle_work_fee, "
                             "pay.workteam_purchase, pay.visa_fee, pay.coordination_fee, pay.entry_fee, "
                             "pay.evaluation_assessment, pay.audit_fee, pay.assessment_deduction, "
                             "pay.excess_material_requisition, pay.party_a_provided_material, pay.settle_payable, "
                             "pay.cumulative_payment, pay.this_payment "
                             "FROM t_project AS p INNER JOIN t_pay AS pay ON "
                             "p.xiangyun_code = pay.xiangyun_code AND p.application_date = pay.application_date "
                             "LIMIT %1 OFFSET %2")
                     .arg(limit).arg(offset);
    if(!query.exec(sqlStr))
    {
        qDebug() << "分页查询失败: " << query.lastError().text();
        return;
    }
    jointReviewTable->setTotalCount(query.size());  // 设置总数据条数
    QList<QList<QVariant>> showData;
    while(query.next())
    {
        QList<QVariant> row;
        for(int i = 0; i < jointReviewTable->tableView()->model()->columnCount(); ++i)
        {
            row << query.value(i).toString();
        }
        showData << row;
    }
    jointReviewTable->setData(showData);
}

void MainWindow::onPaymentPageChanged(int page)
{
    qDebug() << "支付表页码改变到:" << page;

    // 计算偏移量
    int offset = (page - 1) * paymentTable->getPageSize();
    int limit = paymentTable->getPageSize();

    // 构建分页查询SQL（这里使用示例数据，实际应该查询数据库）
    QList<QList<QVariant>> paymentData;
    int startIndex = offset;
    int endIndex = qMin(startIndex + limit, 30); // 假设总共有30条数据

    paymentTable->setTotalCount(30);

    for (int i = startIndex; i < endIndex; ++i)
    {
        QList<QVariant> row;
        row << QString("XY%1").arg(i + 1, 4, 10, QChar('0'))
            << QString("支付项目%1").arg(i + 1)
            << QString("部门%1").arg(((i + 1) % 4) + 1)
            << QString("经理%1").arg(i + 1)
            << QString("实施队伍%1").arg(i + 1)
            << QString("流程%1").arg(i + 1, 6, 10, QChar('0'))
            << QString("%1").arg(5000 + (i + 1) * 500)
            << QString("2024-%1-01").arg(((i + 1) % 12) + 1, 2, 10, QChar('0'))
            << QString("劳务公司%1").arg(((i + 1) % 3) + 1)
            << QString("队长%1").arg(i + 1)
            << QString("人员%1").arg(i + 1)
            << QString("身份证%1").arg(i + 1, 6, 10, QChar('0'))
            << QString("银行卡%1").arg(i + 1)
            << QString("银行%1").arg(((i + 1) % 5) + 1)
            << QString("%1").arg(3000 + (i + 1) * 300)
            << QString("%1").arg(2950 + (i + 1) * 295)
            << QString("%1").arg(50 + (i + 1) * 5)
            << QString("%1").arg(100 + (i + 1) * 10)
            << QString("%1").arg(200 + (i + 1) * 20)
            << QString("%1").arg(150 + (i + 1) * 15)
            << QString("联行号%1").arg(i + 1, 6, 10, QChar('0'))
            << QString("2024-%1-15").arg(((i + 1) % 12) + 1, 2, 10, QChar('0'))
            << QString("截图%1").arg(i + 1)
            << QString((i + 1) > 60 ? "是" : "否")
            << QString((i + 1) % 3 == 0 ? "是" : "否")
            << QString("2024-%1").arg(((i + 1) % 12) + 1, 2, 10, QChar('0'))
            << QString("备注%1").arg(i + 1);
        paymentData.append(row);
    }

    // 更新表格数据
    paymentTable->setData(paymentData);
}
