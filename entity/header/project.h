#ifndef PROJECT_H
#define PROJECT_H

#include <QxOrm.h>
#include <QxOrm_Impl.h>

class Project
{
public:
    Project() = default;

    long project_id{0};

    QString party_a_no;            //甲方编号
    QString xiangyun_code;         //翔云编码
    QString project_name;          //项目名称
    QString owning_company;        //项目归属单位
    QString labor_company;         //劳务公司
    QString delivery_center;       //交付中心
    QString applicant;             //申请人
    QString application_date;      //申请日期
    QString payment_type;          //付款类型
    QString settlement_standard;   //结算标准
    //数据库自动更新
    // QDateTime create_time;         //创建时间
    // QDateTime update_time;         //更新时间
    QString project_type;          //项目类型
    QString project_init_date;       //立项日期
};

QX_REGISTER_HPP_EXPORT_DLL(Project, qx::trait::no_base_class_defined, 0)

#endif // PROJECT_H
