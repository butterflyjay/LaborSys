#ifndef IMPORT_H
#define IMPORT_H

#include <QxOrm.h>

class Import
{
public:
    Import() = default;

    long id{0};
    QString file_md5;
    //数据库自动生成
    // QDateTime import_time;
};

QX_REGISTER_HPP_EXPORT_DLL(Import, qx::trait::no_base_class_defined, 0)


#endif // IMPORT_H
