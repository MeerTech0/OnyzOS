cmake_minimum_required(VERSION 3.25)
project(onyz-setup VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(GNUInstallDirs)

find_package(Qt6 6.8 REQUIRED COMPONENTS Core DBus Network)
qt_standard_project_setup(REQUIRES 6.8)

find_library(PAM_LIBRARY pam REQUIRED)

qt_add_executable(onyz-setup-helper src/main.cpp src/service.cpp src/service.h src/walletkey.cpp src/walletkey.h)
target_link_libraries(onyz-setup-helper PRIVATE Qt6::Core Qt6::DBus Qt6::Network)

# Root, activated by the system bus: the key that opens the wallet of the
# account that signs in automatically.
qt_add_executable(onyz-wallet-keys src/keys.cpp src/keys.h src/diskpassword.cpp src/diskpassword.h src/walletkey.cpp src/walletkey.h)
target_link_libraries(onyz-wallet-keys PRIVATE Qt6::Core Qt6::DBus Qt6::Network ${PAM_LIBRARY})

# Runs as the account, at the start of a session it signed in to without
# a password.
qt_add_executable(onyz-setup-wallet src/wallet.cpp src/walletkey.cpp src/walletkey.h)
target_link_libraries(onyz-setup-wallet PRIVATE Qt6::Core Qt6::DBus Qt6::Network)

set(LIBEXEC ${CMAKE_INSTALL_PREFIX}/libexec/onyz)
install(TARGETS onyz-setup-helper onyz-setup-wallet onyz-wallet-keys RUNTIME DESTINATION ${LIBEXEC})
install(PROGRAMS data/onyz-setup-boot data/onyz-setup-session DESTINATION ${LIBEXEC})
install(FILES data/onyz-setup-boot.service data/onyz-setup-helper.service data/onyz-wallet-keys.service
        data/onyz-disk-password.service
        DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/systemd/system)
install(FILES data/onyz-setup-wallet.service data/onyz-wallet-notice.service DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/systemd/user)
install(FILES data/org.onyz.Setup1.service data/org.onyz.WalletKeys1.service DESTINATION ${CMAKE_INSTALL_DATADIR}/dbus-1/system-services)
install(FILES data/org.onyz.Setup1.conf data/org.onyz.WalletKeys1.conf DESTINATION ${CMAKE_INSTALL_DATADIR}/dbus-1/system.d)
install(FILES data/pam/onyz-wallet-keys DESTINATION ${CMAKE_INSTALL_FULL_SYSCONFDIR}/pam.d)
install(FILES data/org.onyz.setup.policy DESTINATION ${CMAKE_INSTALL_DATADIR}/polkit-1/actions)
install(FILES data/10-onyz-setup.rules DESTINATION ${CMAKE_INSTALL_DATADIR}/polkit-1/rules.d)
install(FILES data/onyz-setup.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/wayland-sessions)
install(FILES data/kwinrc DESTINATION ${CMAKE_INSTALL_DATADIR}/onyz-setup)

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
