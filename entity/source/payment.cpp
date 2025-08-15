#include "payment.h"
#include <QxOrm_Impl.h>

QX_REGISTER_CPP_EXPORT_DLL(Payment)

namespace qx
{
    template <>
    void register_class(QxClass<Payment> &t)
    {
        t.setName("t_pay");
        // 主键配置
        t.id(&Payment::pay_id, "pay_id");

        // 字符串字段
        t.data(&Payment::xiangyun_code, "xiangyun_code");;
        t.data(&Payment::team_worker, "team_worker");

        // 数值字段（DECIMAL对应double）
        t.data(&Payment::skill_work_days, "skill_work_days");
        t.data(&Payment::skill_work_proportion, "skill_work_proportion");
        t.data(&Payment::general_work_days, "general_work_days");
        t.data(&Payment::general_work_proportion, "general_work_proportion");
        t.data(&Payment::settle_work_fee, "settle_work_fee");
        t.data(&Payment::workteam_purchase, "workteam_purchase");
        t.data(&Payment::visa_fee, "visa_fee");
        t.data(&Payment::coordination_fee, "coordination_fee");
        t.data(&Payment::entry_fee, "entry_fee");
        t.data(&Payment::evaluation_assessment, "evaluation_assessment");
        t.data(&Payment::audit_fee, "audit_fee");
        t.data(&Payment::assessment_deduction, "assessment_deduction");
        t.data(&Payment::excess_material_requisition, "excess_material_requisition");
        t.data(&Payment::party_a_provided_material, "party_a_provided_material");
        t.data(&Payment::settle_payable, "settle_payable");
        t.data(&Payment::cumulative_payment, "cumulative_payment");
        t.data(&Payment::this_payment, "this_payment");
        t.data(&Payment::application_date, "application_date");
    }

}
