#include "import.h"
#include <QxOrm_Impl.h>

QX_REGISTER_CPP_EXPORT_DLL(Import)

namespace qx
{
    template <>
    void register_class(QxClass<Import> &t)
    {
        t.setName("t_import");

        t.id(&Import::id, "id");
        t.data(&Import::file_md5, "file_md5");
        // t.data(&Import::import_time, "import_time");
    }
}
