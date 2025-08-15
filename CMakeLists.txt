#指定版本和项目
cmake_minimum_required(VERSION 3.16)

#定义项目信息
#LaborPay：项目名称
#VERSION 0.1:项目版本号
#LANGUAGES CXX：指定使用C++版本
project(LaborPay VERSION 0.1 LANGUAGES CXX)

# Qt 自动编译设置（Qt特有的编译工具）
set(CMAKE_AUTOUIC ON)    # 自动处理.ui文件（Qt Designer创建的界面文件）
set(CMAKE_AUTOMOC ON)    # 自动运行moc（元对象编译器，处理Qt信号槽等特性）
set(CMAKE_AUTORCC ON)    # 自动处理.qrc资源文件

# C++标准设置
set(CMAKE_CXX_STANDARD 17)           # 使用C++17标准
set(CMAKE_CXX_STANDARD_REQUIRED ON)  # 必须使用C++17，如果编译器不支持会报错

set(QXLSX_BUTLD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(QXLSX_BUTLD_TESTS OFF CACHE BOOL "" FORCE)

# 设置 QxOrm1.5.0 路径
set(QXORM_ROOT "${CMAKE_SOURCE_DIR}/external/QxOrm")
set(QXORM_INCLUDE_DIR "${QXORM_ROOT}/include")
set(QXORM_LIB_DIR "${QXORM_ROOT}/lib")

set(ENTITY_HEADER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/entity/header")
set(ENTITY_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/entity/source")

add_subdirectory(external/QXlsx)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Sql Widgets)

set(PROJECT_SOURCES
    main.cpp
    header/mainwindow.h source/mainwindow.cpp
    header/qcustable.h source/qcustable.cpp
    header/utils.h source/utils.cpp
    ${ENTITY_HEADER_DIR}/project.h ${ENTITY_SOURCE_DIR}/project.cpp
    ${ENTITY_HEADER_DIR}/approved.h ${ENTITY_SOURCE_DIR}/approved.cpp
    ${ENTITY_HEADER_DIR}/settlement.h ${ENTITY_SOURCE_DIR}/settlement.cpp
    ${ENTITY_HEADER_DIR}/payment.h ${ENTITY_SOURCE_DIR}/payment.cpp
    ${ENTITY_HEADER_DIR}/import.h ${ENTITY_SOURCE_DIR}/import.cpp
    resource.qrc
    logo.rc
    # 修复：确保所有源文件都包含在 PROJECT_SOURCES 中

)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(LaborPay
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    if(ANDROID)
        add_library(LaborPay SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(LaborPay
            ${PROJECT_SOURCES}
            header/qcuscard.h
            source/qcuscard.cpp
        )
    endif()
endif()

#${QXORM_LIB_DIR}/libQxOrmd.a
target_link_libraries(LaborPay PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Sql QXlsx::QXlsx ${QXORM_LIB_DIR}/libQxOrmd.a)
#添加项目头文件搜索路径   添加数据库实体头文件路径   添加QxORM库头文件路径
target_include_directories(LaborPay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/header ${ENTITY_HEADER_DIR} ${QXORM_INCLUDE_DIR})

# 链接库目录
target_link_directories(LaborPay PRIVATE ${QXORM_LIB_DIR})

# 修复：去掉 ${}，并修正 MACOSX_BUNDLE_GUI_IDENTIFIER 的拼写错误
if(${QT_VERSION} VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.LaborPay)
endif()

set_target_properties(LaborPay PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS LaborPay
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(LaborPay)
endif()
