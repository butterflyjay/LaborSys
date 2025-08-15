#ifndef PAYMENT_H
#define PAYMENT_H

#include <QxOrm.h>

class Payment
{
public:
    Payment() = default;

    long pay_id;

    QString xiangyun_code;
    QString team_worker;
    double skill_work_days;
    double skill_work_proportion;
    double general_work_days;
    double general_work_proportion;
    double settle_work_fee;
    double workteam_purchase;
    double visa_fee;
    double coordination_fee;
    double entry_fee;
    double evaluation_assessment;
    double party_a_provided_material;
    double audit_fee;
    double assessment_deduction;
    double excess_material_requisition;
    double settle_payable;
    double cumulative_payment;
    double this_payment;
    QString application_date;
};

QX_REGISTER_HPP_EXPORT_DLL(Payment, qx::trait::no_base_class_defined, 0)

#endif
