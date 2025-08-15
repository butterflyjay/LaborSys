#include "project.h"


QX_REGISTER_CPP_EXPORT_DLL(Project)

namespace qx
{
    template <>
    void register_class(QxClass<Project> &t)
    {
        t.setName("t_project");
        t.id(&Project::project_id, "project_id");
        t.data(&Project::party_a_no, "party_a_no");
        t.data(&Project::xiangyun_code, "xiangyun_code");
        t.data(&Project::project_name, "project_name");
        t.data(&Project::owning_company, "owning_company");
        t.data(&Project::labor_company, "labor_company");
        t.data(&Project::delivery_center, "delivery_center");
        t.data(&Project::applicant, "applicant");
        t.data(&Project::application_date, "application_date");
        t.data(&Project::payment_type, "payment_type");
        t.data(&Project::settlement_standard, "settlement_standard");
        //数据库自动更新
        // t.data(&Project::create_time, "create_time");
        // t.data(&Project::update_time, "update_time");
        t.data(&Project::project_type, "project_type");
        t.data(&Project::project_init_date, "project_init_date");
    }
}


