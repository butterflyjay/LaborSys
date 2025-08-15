#ifndef APPROVED_H
#define APPROVED_H

#include <QxOrm.h>

class Approved
{
public:
    Approved() = default;

    long approved_id{0};

    QString xiangyun_code;
    double skill_work_days;
    double general_work_days;
    double approved_work_fee;
    double company_self_purchase;
    double material_adjust;
    double party_b_provided_balance;
    double workteam_purchase;
    double safety_fee;
    double visa_fee;
    double coordination_fee;
    double entry_fee;
    double party_a_provided_material;
    double audit_fee;
    double assessment_deduction;
    double excess_material_requisition;
    double cumulative_collection;
    double income_summary;
    QString application_date;
};

QX_REGISTER_HPP_EXPORT_DLL(Approved, qx::trait::no_base_class_defined, 0)

#endif // APPROVED_H
