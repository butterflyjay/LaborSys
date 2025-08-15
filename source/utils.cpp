#include "utils.h"
#include <QMessageBox>

namespace Utils
{

    void setupDatabase()
    {
        QSettings settings(":/config.ini", QSettings::IniFormat);
        settings.beginGroup("DATABASE");
        qx::QxSqlDatabase::getSingleton()->setDriverName(settings.value("DATABASE").toString());
        qx::QxSqlDatabase::getSingleton()->setDatabaseName(settings.value("DATABASENAME").toString());
        qx::QxSqlDatabase::getSingleton()->setHostName(settings.value("HOST").toString());
        qx::QxSqlDatabase::getSingleton()->setPort(settings.value("PORT").toInt());
        qx::QxSqlDatabase::getSingleton()->setUserName(settings.value("USERNAME").toString());
        qx::QxSqlDatabase::getSingleton()->setPassword(settings.value("PASSWORD").toString());
        settings.endGroup();

        QSqlDatabase db = qx::QxSqlDatabase::getSingleton()->getDatabase();
        if(!db.open())
        {
            qDebug() << "[Database Error] Fail to connect database: " << db.lastError().text();
            return;
        }
        else
        {
            qDebug() << "[Database Info] successful to connect database";
        }
    }

    /**
     * @brief loadStyles 样式表文件加载
     * @param fileName 样式表文件路径
     */
    void loadStyles(const QString &fileName)
    {
        QFile file(fileName);
        if(file.open(QFile::ReadOnly))
        {
            qDebug() << "[Style Info] reading file of style successful";
            QTextStream ts(&file);
            QString styleSheet = ts.readAll();
            qApp->setStyleSheet(styleSheet);
            file.close();
        }
        else
        {
            qWarning() << "[Style Error] Could not open the file of reading";
        }
    }

// 获取可写的配置文件路径
    QString getConfigPath()
    {
        // 确保配置目录存在
        QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
        QDir().mkpath(configDir);
        return configDir + "/config.ini";
    }

    void saveSettring(const QString &section, const QString &key, const QVariant &value)
    {
        QSettings settings(getConfigPath(), QSettings::IniFormat);
        settings.beginGroup(section);
        settings.setValue(key, value);
        settings.sync();
        settings.endGroup();
    }

    QString getLastUsedDir(const QString &section, const QString &key)
    {
        QSettings settings(getConfigPath(), QSettings::IniFormat);
        settings.beginGroup(section);
        QString path = settings.value(key).toString();
        settings.endGroup();

        return !path.isEmpty() && QDir(path).exists() ? path : QDir::homePath();
    }

    bool isRowEmpty(QXlsx::Document &xlsx, int row, int col)
    {
        for(int c = 1; c <= col; ++c)
        {
            auto cell = xlsx.cellAt(row, c);
            if(cell && !cell->value().toString().trimmed().isEmpty())
            {
                return false;
            }
        }
        return true;
    }

    QString calcFileMd5(const QString& filePath)
    {
        QFile file(filePath);
        if(!file.open(QIODevice::ReadOnly))
        {
            return QString();
        }
        QCryptographicHash hash(QCryptographicHash::Md5);
        if(hash.addData(&file))
        {
            return hash.result().toHex();
        }
        return QString();
    }

    Project initProjectEntity(QXlsx::Document &xlsx, QStringList &cells)
    {
        Project p;
        for(const QString &cell : cells)
        {
            QVariant val = xlsx.cellAt(cell)->value();
            if(!val.isValid() || val.isNull())
            {
                continue;
            }
            if(cell == "B2")
            {
                p.party_a_no = val.toString();
            }
            else if(cell == "D2")
            {
                p.xiangyun_code = val.toString();
            }
            else if(cell == "F2")
            {
                p.project_name = val.toString();
            }
            else if(cell == "O3")
            {
                p.owning_company = val.toString();
            }
            else if(cell == "D3")
            {
                p.labor_company = val.toString();
            }
            else if(cell == "M3")
            {
                p.delivery_center = val.toString();
            }
            else if(cell == "M2")
            {
                p.applicant = val.toString();
            }
            else if(cell == "O2")
            {
                p.application_date = getSqlDate(val);
            }
            else if(cell == "H3")
            {
                p.payment_type = val.toString();
            }
            else if(cell == "T3")
            {
                p.settlement_standard = val.toString();
            }
            else if(cell == "B3")
            {
                p.project_type = val.toString();
            }
            else
            {
                p.project_init_date = getSqlDate(val);
            }
        }
        return p;
    }

    Settlement initSettlementEntity(QXlsx::Document &xlsx, QStringList &cells)
    {
        Settlement s;
        for(const QString &cell : cells)
        {
            QVariant val = xlsx.cellAt(cell)->value();
            if(!val.isValid() || val.isNull())
            {
                continue;
            }

            if(cell == "B6")
            {
                s.skill_unit_price = std::round(val.toDouble() * 100.0) / 100.0;
            }
            else if(cell == "C6")
            {
                s.general_unit_price = std::round(val.toDouble() * 100.0) / 100.0;
            }
            else if(cell == "E5")
            {
                double d = val.toDouble();
                s.construction_fee_discount = d > 1.0 ? d / 100.0 : d;
            }
            else if(cell == "J5")
            {
                double d = val.toDouble();
                s.construction_fee_discount = d > 1.0 ? d / 100.0 : d;
            }
            else
            {
                s.settlement_method = val.toString();
            }
        }
        return s;
    }

    Approved initApprovedEntity(QXlsx::Document &xlsx, QStringList &cells)
    {
        Approved a;
        for(const QString &cell : cells)
        {
            QVariant val = xlsx.cellAt(cell)->value();
            if(!val.isValid() || val.isNull())
            {
                continue;
            }
            double res = std::round(val.toDouble() * 100.0) / 100.0;
            if(cell == "B10")
            {
                a.skill_work_days = res;
            }
            else if(cell == "C10")
            {
                a.general_work_days = res;
            }
            else if(cell == "D10")
            {
                a.approved_work_fee = res;
            }
            else if(cell == "E10")
            {
                a.company_self_purchase = res;
            }
            else if(cell == "F10")
            {
                a.material_adjust = res;
            }
            else if(cell == "G10")
            {
                a.party_b_provided_balance = res;
            }
            else if(cell == "H10")
            {
                a.workteam_purchase = res;
            }
            else if(cell == "I10")
            {
                a.safety_fee = res;
            }
            else if(cell == "J10")
            {
                a.visa_fee = res;
            }
            else if(cell == "K10")
            {
                a.coordination_fee = res;
            }
            else if(cell == "L10")
            {
                a.entry_fee = res;
            }
            else if(cell == "M10")
            {
                a.party_a_provided_material = res;
            }
            else if(cell == "N10")
            {
                a.audit_fee = res;
            }
            else if(cell == "O10")
            {
                a.assessment_deduction = res;
            }
            else if(cell == "P10")
            {
                a.excess_material_requisition = res;
            }
            else if(cell == "Q10")
            {
                a.cumulative_collection = res;
            }
            else if(cell == "R10")
            {
                a.income_summary = res;
            }
        }
        return a;
    }

    QList<Payment> initPaymentEntity(QXlsx::Document &xlsx, const int firstRow, const int colWidth, const int lastRow)
    {
        QList<Payment> list;
        for(int r = firstRow; r <= lastRow ; ++r)
        {
            if(r != firstRow && isRowEmpty(xlsx, r, colWidth))
            {
                break;
            }
            Payment p;
            for(int c = 1; c <= colWidth; ++c)
            {
                //需判断是否为空指针，否则程序会异常终止
                if(!xlsx.cellAt(r, c))
                {
                    continue;
                }
                QVariant val = xlsx.cellAt(r, c)->value();
                if(!val.isValid() || val.isNull())
                {
                    continue;
                }
                switch(c)
                {
                    case 1:
                        p.team_worker = val.toString();
                        break;
                    case 2:
                        p.skill_work_days = std::round(val.toDouble() * 100.0) / 100.0;
                        break;
                    case 3:
                        {
                            double d = val.toDouble();
                            p.skill_work_proportion = d > 1.0 ? d / 100.0 : d;
                            break;
                        }
                    case 4:
                        p.general_work_days = std::round(val.toDouble() * 100.0) / 100.0;
                        break;
                    case 5:
                        {
                            double d = val.toDouble();
                            p.general_work_proportion = d > 1.0 ? d / 100.0 : d;
                            break;
                        }
                    case 6:
                        p.settle_work_fee = std::round(val.toDouble() * 100.0) / 100.0;
                        break;
                    case 7:
                        p.workteam_purchase = std::round(val.toDouble() * 100.0) / 100.0;
                        break;
                    case 8:
                        p.visa_fee = std::round(val.toDouble() * 100.0) / 100.0;
                        break;
                    case 9:
                        p.coordination_fee = std::round(val.toDouble() * 100.0) / 100.0;
                        break;
                    case 10:
                        p.entry_fee = std::round(val.toDouble() * 100.0) / 100.0;
                        break;
                    case 11:
                        p.evaluation_assessment = std::round(val.toDouble() * 100.0) / 100.0;
                        break;
                    case 12:
                        p.party_a_provided_material = std::round(val.toDouble() * 100.0) / 100.0;
                        break;
                    case 13:
                        p.audit_fee = std::round(val.toDouble() * 100.0) / 100.0;
                        break;
                    case 14:
                        p.assessment_deduction = std::round(val.toDouble() * 100.0) / 100.0;
                        break;
                    case 15:
                        p.excess_material_requisition = std::round(val.toDouble() * 100.0) / 100.0;
                        break;
                    case 16:
                        p.settle_payable = std::round(val.toDouble() * 100.0) / 100.0;
                        break;
                    case 17:
                        p.cumulative_payment = std::round(val.toDouble() * 100.0) / 100.0;
                        break;
                    case 18:
                        p.this_payment = std::round(val.toDouble() * 100.0) / 100.0;
                        break;
                }
            }
            list.append(p);
        }
        list.removeLast();
        return list;
    }

    QString getSqlDate(const QVariant& date)
    {
        QString res;
        if(date.canConvert<QDateTime>())
        {
            res = date.toDateTime().toString();
        }
        else if(date.type() == QVariant::Double)
        {
            res = QDate(1899, 12, 30).addDays(static_cast<int>(date.toDouble())).toString("yyyy-MM-dd");
        }
        else
        {
            qDebug() << "[Excel Date Error] Invalid or unsupported date format";
        }
        return res;
    }
}
