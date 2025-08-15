#include "approved.h"
#include <QxOrm_Impl.h>

QX_REGISTER_CPP_EXPORT_DLL(Approved)

namespace qx
{
    template <>
    void register_class(QxClass<Approved> &t)
    {
        t.setName("t_approved");
        //主键
        t.id(&Approved::approved_id, "approved_id");
        //注册数据成员
        t.data(&Approved::xiangyun_code, "xiangyun_code");
        t.data(&Approved::skill_work_days, "skill_work_days");
        t.data(&Approved::general_work_days, "general_work_days");
        t.data(&Approved::approved_work_fee, "approved_work_fee");
        t.data(&Approved::company_self_purchase, "company_self_purchase");
        t.data(&Approved::material_adjust, "material_adjust");
        t.data(&Approved::party_b_provided_balance, "party_b_provided_balance");
        t.data(&Approved::workteam_purchase, "workteam_purchase");
        t.data(&Approved::safety_fee, "safety_fee");
        t.data(&Approved::visa_fee, "visa_fee");
        t.data(&Approved::coordination_fee, "coordination_fee");
        t.data(&Approved::entry_fee, "entry_fee");
        t.data(&Approved::party_a_provided_material, "party_a_provided_material");
        t.data(&Approved::audit_fee, "audit_fee");
        t.data(&Approved::assessment_deduction, "assessment_deduction");
        t.data(&Approved::excess_material_requisition, "excess_material_requisition");
        t.data(&Approved::cumulative_collection, "cumulative_collection");
        t.data(&Approved::income_summary, "income_summary");
        t.data(&Approved::application_date, "application_date");
    }
}


