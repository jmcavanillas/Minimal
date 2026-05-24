cmake_minimum_required(VERSION 3.25)

project(minimal VERSION 0.1 LANGUAGES CXX)

set(QT_MIN_VERSION "6.6.0")
set(KF_MIN_VERSION "6.0.0")

set(CMAKE_AUTOMOC ON)

find_package(ECM ${KF_MIN_VERSION} REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)

find_package(Qt6 ${QT_MIN_VERSION} REQUIRED COMPONENTS Core Gui Widgets DBus)
find_package(KF6CoreAddons ${KF_MIN_VERSION} REQUIRED)
find_package(KF6Config ${KF_MIN_VERSION} REQUIRED)
find_package(KF6ConfigWidgets ${KF_MIN_VERSION} REQUIRED)
find_package(KF6KCMUtils ${KF_MIN_VERSION} REQUIRED)
find_package(KF6I18n ${KF_MIN_VERSION} REQUIRED)
find_package(KDecoration3 REQUIRED)

set(minimal_SRCS
    decoration.cpp
    decoration.h
)
kconfig_add_kcfg_files(minimal_SRCS minimaldecorationsettings.kcfgc GENERATE_MOC)

add_library(minimal MODULE ${minimal_SRCS})

target_link_libraries(minimal
    PRIVATE
        Qt6::Core
        Qt6::Gui
        KF6::CoreAddons
        KF6::ConfigCore
        KF6::ConfigGui
        KDecoration3::KDecoration
)

target_compile_features(minimal PRIVATE cxx_std_20)

install(TARGETS minimal
    DESTINATION ${KDE_INSTALL_PLUGINDIR}/${KDECORATION_PLUGIN_DIR}
)

add_subdirectory(config)
