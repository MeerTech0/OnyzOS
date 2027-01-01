# Turns the touchpad back on when the lid opens, if the laptop turned it off by
# itself as the lid closed.
find_package(ECM 6.0 REQUIRED NO_MODULE)
list(APPEND CMAKE_MODULE_PATH ${ECM_MODULE_PATH} ${ECM_FIND_MODULE_DIR})
find_package(Qt6 6.8 REQUIRED COMPONENTS DBus Quick Widgets)
find_package(KWin 6.3 REQUIRED)

add_library(onyz_lidtouchpad MODULE main.cpp lidtouchpad.cpp lidtouchpad.h)
set_target_properties(onyz_lidtouchpad PROPERTIES AUTOMOC ON PREFIX "")
target_link_libraries(onyz_lidtouchpad PRIVATE KWin::kwin Qt6::Core Qt6::DBus)

install(TARGETS onyz_lidtouchpad LIBRARY DESTINATION ${QT6_INSTALL_PLUGINS}/kwin/plugins)
