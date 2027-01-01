cmake_minimum_required(VERSION 3.25)
project(onyz-session VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(GNUInstallDirs)

find_package(Qt6 6.8 REQUIRED COMPONENTS Core Gui Widgets DBus Qml Quick QuickControls2)

qt_standard_project_setup(REQUIRES 6.8)

# One process for Onyz OS's resident helpers. Each helper is a part, a
# library in this folder that the host loads, so the Qt Quick engine,
# graphics context, fonts and glyph caches are paid once rather than once
# per helper.
set(ONYZ_SESSION_PARTS_DIR ${CMAKE_INSTALL_FULL_LIBDIR}/onyz-session)

qt_add_executable(onyz-session src/main.cpp src/host.cpp src/host.h)
target_compile_definitions(onyz-session PRIVATE ONYZ_SESSION_PARTS_DIR="${ONYZ_SESSION_PARTS_DIR}")
target_link_libraries(onyz-session PRIVATE Qt6::Widgets Qt6::DBus Qt6::Qml Qt6::Quick Qt6::QuickControls2)

install(TARGETS onyz-session RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
# Under /usr/lib whatever the library layout: systemd only looks there.
install(FILES data/onyz-session.service DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/systemd/user)
install(FILES data/org.onyz.Session.service DESTINATION ${CMAKE_INSTALL_DATADIR}/dbus-1/services)
install(FILES data/org.onyz.session.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
install(DIRECTORY DESTINATION ${ONYZ_SESSION_PARTS_DIR})
