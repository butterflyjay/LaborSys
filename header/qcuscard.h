#ifndef QCUSCARD_H
#define QCUSCARD_H

#include <QWidget>
#include <QMainWindow>
#include <QPainter>
#include <QStyleOption>
#include <QVBoxLayout>
#include <QLabel>

class MetricCard : public QWidget
{
public:
    explicit MetricCard(const QString& title, const QString& value, bool isAlert = false, QWidget* parent = nullptr);
protected:
    void paintEvent(QPaintEvent* event) override;
private:
    QString getIconText();

    QString m_title;
    QString m_value;
    bool m_isAlert;
};


class DashBoard : public QWidget
{
public:
    DashBoard(QWidget* parent = nullptr);
};



#endif // QCUSCARD_H
