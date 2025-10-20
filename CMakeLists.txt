cmake_minimum_required(VERSION 3.16)

project(KriptonGui VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Quick QuickControls2)

add_subdirectory(libs/kripton-core/)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appKriptonGui
    main.cpp
    Resource.qrc
)

qt_add_qml_module(KriptonGui
    URI KriptonGui
    VERSION 1.0
    QML_FILES
        CharsetCheckBox.qml
        Main.qml
)


set_target_properties(appKriptonGui PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appKriptonGui
    PRIVATE Qt6::Quick
    kriptoncore
    Qt6::QuickControls2
    KriptonGui
)

include(GNUInstallDirs)
install(TARGETS appKriptonGui
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/icons/kriptongui.png
    DESTINATION ${CMAKE_INSTALL_PREFIX}/share/icons/hicolor/128x128/apps
)

install(FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/icons/org.kriptongui.KriptonGui.svg
    DESTINATION ${CMAKE_INSTALL_PREFIX}/share/icons/hicolor/128x128/apps
)

install(FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/icons/org.kriptongui.KriptonGui.svg
    DESTINATION ${CMAKE_INSTALL_PREFIX}/share/icons/hicolor/scalable/apps
)

install(FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/kriptongui.desktop
    DESTINATION ${CMAKE_INSTALL_PREFIX}/share/applications
)

install(FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/org.kriptongui.KriptonGui.metainfo.xml 
    DESTINATION ${CMAKE_INSTALL_PREFIX}/share/metainfo
)

install(TARGETS KriptonGui
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

# ===== CPACK =====
include(CPack)

set(CPACK_PACKAGE_NAME "${PROJECT_NAME}")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "A secure and modern password generator")
set(CPACK_PACKAGE_VENDOR "Bekir Efe Öztürk")
set(CPACK_PACKAGE_CONTACT "efeoztrk23@proton.me")
set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/dethrandir23/kripton-gui")

set(CPACK_RPM_PACKAGE_NAME "KriptonGui")
set(CPACK_RPM_PACKAGE_RELEASE "1")
set(CPACK_RPM_PACKAGE_LICENSE "GPLv3")
set(CPACK_RPM_PACKAGE_GROUP "Applications/Utilities")
set(CPACK_RPM_PACKAGE_DESCRIPTION
"KriptonGui is a cross-platform, modern and secure password generator
built with Qt6/QML. It uses the kripton-core library to provide high
entropy passwords."
)
set(CPACK_RPM_PACKAGE_REQUIRES "qt6-qtbase-gui, qt6-qtdeclarative")
