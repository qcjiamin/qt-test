cmake_minimum_required(VERSION 3.16)

project(qmlTest VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.10)


# 1. 让 CMake 自动扫描 images 文件夹下常见的图片，并存入 AUTO_IMAGES 变量
# CONFIGURE_DEPENDS 这个宏非常重要！它代表如果这个文件夹里新增了文件，CMake 构建系统会自动重新执行，这能避免找不到文件的 bug。
# 增加 RELATIVE 使得扫描出来的文件路径是相对路径，否则绝对路径会被 qt_add_qml_module 报错
file(GLOB_RECURSE AUTO_IMAGES 
     RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} 
     CONFIGURE_DEPENDS 
     "images/*.png" 
     "images/*.jpg" 
     "images/*.svg"
     "images/*.ico")
# 2. 然后直接把这个变量塞给你的 QML 模块

qt_add_executable(appqmlTest
    main.cpp
    Store.h
    Store.cpp
)

qt_add_qml_module(appqmlTest
    URI qmlTest
    QML_FILES
        Main.qml
    SOURCES
        Store.h
        Store.cpp
    RESOURCES
        ${AUTO_IMAGES}
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appqmlTest PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appqmlTest
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appqmlTest
    PRIVATE Qt6::Quick
)

install(TARGETS appqmlTest
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
