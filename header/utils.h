#ifndef UTILS_H
#define UTILS_H

#include <QSqlDatabase>
#include <QSettings>
#include <QDebug>
#include <QSqlError>
#include <QFile>
#include <QApplication>
#include <QMutexLocker>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QDir>
#include <QCryptographicHash>
#include <cmath>
#include "xlsxdocument.h"
#include "approved.h"
#include "payment.h"
#include "project.h"
#include "settlement.h"
#include "import.h"

namespace Utils
{
    struct FileInfo
    {
        QString SettingsSection = "FILEINFO";  // 默认节名
        QString JointReviewExcel = "JOINTREVIEWEXCEL";
        QString PaymentExcel = "PAYMENTEXCEL";
    };

    void setupDatabase();

    void loadStyles(const QString &fileName);

    QString getConfigPath();
    void saveSetting(const QString &section, const QString &key, const QVariant &value);
    QString getLastUsedDir(const QString &section, const QString &key);

    /**
     * @brief isRowEmpty 判断excel表格行是否为空
     * @param xlsx 表格
     * @param row 初始行序号
     * @param col 列宽度
     * @return bool
     */
    bool isRowEmpty(QXlsx::Document &xlsx, int row, int col);

    QString calcFileMd5(const QString& filePath);

    /**
     * @brief initProjectEntity 创建项目表实体
     * @param xlsx
     * @param cells
     * @return
     */
    Project initProjectEntity(QXlsx::Document &xlsx, QStringList &cells);

    /**
     * @brief initSettlementEntity 创建结算表实体
     * @param xlsx
     * @param cells
     * @return
     */
    Settlement initSettlementEntity(QXlsx::Document &xlsx, QStringList &cells);

    Approved initApprovedEntity(QXlsx::Document &xlsx, QStringList &cells);

    QList<Payment> initPaymentEntity(QXlsx::Document &xlsx, const int firstRow, const int colWidth, const int lastRow);


    QString getSqlDate(const QVariant& date);
}

#endif // UTILS_H
