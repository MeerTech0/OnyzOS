cmake_minimum_required(VERSION 3.25)
project(onyz-disks VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(GNUInstallDirs)

find_package(Qt6 6.8 REQUIRED COMPONENTS Core Gui Widgets DBus Qml Quick QuickControls2)
find_package(KF6DBusAddons REQUIRED)
find_package(KF6WindowSystem REQUIRED)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(onyz-disks src/main.cpp)
target_compile_definitions(onyz-disks PRIVATE ONYZ_DISKS_VERSION="${PROJECT_VERSION}" QT_NO_KEYWORDS)

file(GLOB QML_SOURCES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} qml/*.qml)
set_source_files_properties(qml/Look.qml qml/Words.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)
foreach(file ${QML_SOURCES})
    get_filename_component(name ${file} NAME)
    set_source_files_properties(${file} PROPERTIES QT_RESOURCE_ALIAS ${name})
endforeach()

qt_add_qml_module(onyz-disks
    URI OnyzOS.Disks
    QML_FILES ${QML_SOURCES}
    RESOURCES data/onyz-disks.svg
    SOURCES
        src/plan.cpp src/plan.h
        src/disks.cpp src/disks.h
)

target_include_directories(onyz-disks PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(onyz-disks PRIVATE
    Qt6::Widgets Qt6::Gui Qt6::DBus Qt6::Qml Qt6::Quick Qt6::QuickControls2
    KF6::DBusAddons KF6::WindowSystem
)

install(TARGETS onyz-disks RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES data/org.onyz.disks.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
install(FILES data/org.onyz.disks.metainfo.xml DESTINATION ${CMAKE_INSTALL_DATADIR}/metainfo)
# Also in the OnyzOS icon theme (onyz-branding); here too so Disks has
# its icon under any theme.
install(FILES data/onyz-disks.svg DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)

# The two halves that run as administrator. Only disks-apply writes.
install(PROGRAMS service/disks-look service/disks-apply DESTINATION libexec/onyz)
install(FILES service/disks_look.py service/disks_apply.py DESTINATION lib/onyz-disks)
install(FILES data/org.onyz.disks.policy DESTINATION ${CMAKE_INSTALL_DATADIR}/polkit-1/actions)

# The waiting list, checked at every build.
enable_testing()
find_package(Qt6 REQUIRED COMPONENTS Test)
qt_add_executable(plantest tests/plantest.cpp src/plan.cpp src/plan.h)
target_compile_definitions(plantest PRIVATE QT_NO_KEYWORDS)
target_include_directories(plantest PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(plantest PRIVATE Qt6::Test Qt6::Core)
add_test(NAME plantest COMMAND plantest)

# Translations: i18n/<package>_<lang>.ts, compiled to .qm and loaded by
# OnyzOS.UI for the language chosen in Settings.
find_package(Qt6 REQUIRED COMPONENTS LinguistTools)
file(GLOB TS_FILES ${CMAKE_CURRENT_SOURCE_DIR}/i18n/*.ts)
set(QM_FILES)
foreach(ts ${TS_FILES})
    get_filename_component(name ${ts} NAME_WE)
    set(qm ${CMAKE_CURRENT_BINARY_DIR}/i18n/${name}.qm)
    add_custom_command(OUTPUT ${qm}
        COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_CURRENT_BINARY_DIR}/i18n
        COMMAND Qt6::lrelease -silent ${ts} -qm ${qm}
        DEPENDS ${ts} VERBATIM)
    list(APPEND QM_FILES ${qm})
endforeach()
add_custom_target(translations ALL DEPENDS ${QM_FILES})
install(FILES ${QM_FILES} DESTINATION ${CMAKE_INSTALL_DATADIR}/onyz/translations)
