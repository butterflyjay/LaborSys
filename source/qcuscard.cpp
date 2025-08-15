#include "qcuscard.h"


MetricCard::MetricCard(const QString& title, const QString& value, bool isAlert, QWidget* parent)
    : QWidget(parent), m_title(title), m_value(value), m_isAlert(isAlert)
{
    setFixedSize(150, 100);
    setStyleSheet("QWidget { background-color: white; border: 1px solid #e0e0e0; border-radius: 8px; }");
}

void MetricCard::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    //绘制背景
    QStyleOption opt;
    opt.initFrom(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &painter, this);

    //设置字体
    QFont titleFont = font();
    titleFont.setPointSize(10);
    titleFont.setBold(true);
    painter.setFont(titleFont);

    //绘制标题
    painter.setPen(m_isAlert ? QColor(255, 0, 0) : QColor(64, 64, 64));
    painter.drawText(rect().adjusted(10, 10, -10, -50), Qt::AlignLeft | Qt::AlignTop, m_title);

    //绘制数值
    QFont valueFont = font();
    valueFont.setPointSize(20);
    valueFont.setBold(true);
    painter.setFont(valueFont);
    painter.setPen(m_isAlert ? QColor(255, 0, 0) : QColor(64, 64, 64));
    painter.drawText(rect().adjusted(10, 40, -10, -10), Qt::AlignLeft | Qt::AlignTop, m_value);

    //绘制图标(简化版本，使用文字符号)
    QString iconText = getIconText();
    QFont iconFont = font();
    iconFont.setPointSize(16);
    painter.setFont(iconFont);
    painter.setPen(m_isAlert ? QColor(255, 0, 0) : QColor(128, 128, 128));
    painter.drawText(rect().adjusted(10, 60, -10, -10), Qt::AlignRight | Qt::AlignTop, iconText);
}

QString MetricCard::getIconText()
{
    if(m_title == "项目立项")
    {
        return "📋";
    }
    else if(m_title == "项目中止")
    {
        return "⏹️";
    }
    else if(m_title == "项目完成")
    {
        return "✅";
    }
    return "📊";
}

DashBoard::DashBoard(QWidget* parent)
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // 标题
    QLabel* titleLabel = new QLabel("项目管理仪表板", this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("QLabel { color: #333; margin: 10px; }");
    mainLayout->addWidget(titleLabel);

    QGridLayout* gridLayout = new QGridLayout();
    gridLayout->setSpacing(15);
    gridLayout->setContentsMargins(20, 20, 20, 20);

    gridLayout->addWidget(new MetricCard("项目立项", "1"), 0, 0);
    gridLayout->addWidget(new MetricCard("项目中止", "0", true), 0, 1);
    gridLayout->addWidget(new MetricCard("项目完成", "0"), 0, 2);

    mainLayout->addLayout(gridLayout);
    mainLayout->addStretch();
}
