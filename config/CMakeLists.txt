set(kcm_minimaldecoration_SRCS
    kcm_minimaldecoration.cpp
)

kconfig_add_kcfg_files(kcm_minimaldecoration_SRCS
    ../minimaldecorationsettings.kcfgc
    GENERATE_MOC
)

kcoreaddons_add_plugin(kcm_minimaldecoration
    SOURCES ${kcm_minimaldecoration_SRCS}
    INSTALL_NAMESPACE "${KDECORATION_KCM_PLUGIN_DIR}"
)

target_include_directories(kcm_minimaldecoration
    PRIVATE
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_BINARY_DIR}
        ${CMAKE_CURRENT_BINARY_DIR}
)

target_link_libraries(kcm_minimaldecoration
    PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::DBus
        KF6::CoreAddons
        KF6::ConfigCore
        KF6::ConfigGui
        KF6::KCMUtils
        KF6::I18n
)

kcmutils_generate_desktop_file(kcm_minimaldecoration)
