#include "settlement.h"
#include <QxOrm_Impl.h>

QX_REGISTER_CPP_EXPORT_DLL(Settlement)

namespace qx
{
    template <>
    void register_class(QxClass<Settlement> &t)
    {
        //映射到对应的数据库表名
        t.setName("t_settle");
        // 注册ID字段
        t.id(&Settlement::settle_id, "settle_id");  // 主键
        t.data(&Settlement::xiangyun_code, "xiangyun_code");
        t.data(&Settlement::skill_unit_price, "skill_unit_price");
        t.data(&Settlement::general_unit_price, "general_unit_price");
        t.data(&Settlement::construction_fee_discount, "construction_fee_discount");
        t.data(&Settlement::self_purchased_materials, "self_purchased_materials");
        t.data(&Settlement::table_5_others, "table_5_others");
        t.data(&Settlement::settlement_method, "settlement_method");
        t.data(&Settlement::application_date, "application_date");
    }
}
