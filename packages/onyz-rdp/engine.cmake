# The Remote Desktop engine, shared by Windows mode's window client
# (onyz-rdp) and the Remote app (onyz-remote): the FreeRDP connection
# and its graphics pipeline, clipboard, sound and drives, reconnecting,
# keyboard layout and input, and the whole-desktop session.
#
# include() it from either package; it adds the static library
# onyz-rdp-engine, with its headers on the include path.

set(ONYZ_RDP_ENGINE_DIR ${CMAKE_CURRENT_LIST_DIR})

find_package(Qt6 6.8 REQUIRED COMPONENTS Core DBus Gui Network)
find_package(PkgConfig REQUIRED)
# 3.32 is the first FreeRDP that drew RemoteApp windows properly on Onyz OS
# hardware; 3.15 drew only the first frame of each window.
pkg_check_modules(FREERDP REQUIRED IMPORTED_TARGET freerdp3>=3.32 freerdp-client3>=3.32 winpr3>=3.32)

add_library(onyz-rdp-engine STATIC
    ${ONYZ_RDP_ENGINE_DIR}/src/certificate.cpp ${ONYZ_RDP_ENGINE_DIR}/src/certificate.h
    ${ONYZ_RDP_ENGINE_DIR}/src/client.cpp ${ONYZ_RDP_ENGINE_DIR}/src/client.h
    ${ONYZ_RDP_ENGINE_DIR}/src/clipboard.cpp ${ONYZ_RDP_ENGINE_DIR}/src/clipboard.h
    ${ONYZ_RDP_ENGINE_DIR}/src/keymap.cpp ${ONYZ_RDP_ENGINE_DIR}/src/keymap.h
    ${ONYZ_RDP_ENGINE_DIR}/src/input.cpp ${ONYZ_RDP_ENGINE_DIR}/src/input.h
    ${ONYZ_RDP_ENGINE_DIR}/src/desktop.cpp ${ONYZ_RDP_ENGINE_DIR}/src/desktop.h
    ${ONYZ_RDP_ENGINE_DIR}/src/monitors.cpp ${ONYZ_RDP_ENGINE_DIR}/src/monitors.h
)
set_target_properties(onyz-rdp-engine PROPERTIES AUTOMOC ON POSITION_INDEPENDENT_CODE ON)
target_include_directories(onyz-rdp-engine PUBLIC ${ONYZ_RDP_ENGINE_DIR}/src)
# Nothing here may lean on API FreeRDP has already marked for removal.
target_compile_definitions(onyz-rdp-engine PUBLIC WITHOUT_FREERDP_3x_DEPRECATED)
target_link_libraries(onyz-rdp-engine PUBLIC Qt6::DBus Qt6::Gui Qt6::Network PkgConfig::FREERDP)
