#ifndef SETTLEMENT_H
#define SETTLEMENT_H

#include <QxOrm.h>

class Settlement
{
public:
    Settlement() = default;

    long settle_id{0};

    QString xiangyun_code;             //翔云编码
    double skill_unit_price;           //技工单价
    double general_unit_price;         //普工单价
    double construction_fee_discount;  //施工费折扣
    double self_purchased_materials;   //自购材料
    double table_5_others;             //表五其他
    QString settlement_method;         //结算方式
    QString application_date;

};

QX_REGISTER_HPP_EXPORT_DLL(Settlement, qx::trait::no_base_class_defined, 0)


#endif // SETTLEMENT_H
