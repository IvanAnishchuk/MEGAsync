## Load targets

# Load MEGA Desktop app project

if(ENABLE_DESKTOP_APP OR ENABLE_DESKTOP_UPDATE_GEN)
endif()

if(ENABLE_DESKTOP_APP)
    add_subdirectory(MEGASync)
endif()

if(ENABLE_DESKTOP_UPDATE_GEN)
    add_subdirectory(MEGAUpdateGenerator)
endif()

if(ENABLE_DESKTOP_UPDATER)
    add_subdirectory(MEGAUpdater)
endif()

if(ENABLE_EXPLORER_EXT)
    set(MEGA_DESKTOP_APP_VER ${PROJECT_VERSION})
    add_subdirectory(MEGAShellExt)
endif()

if(ENABLE_FINDER_EXT)
    # add_subdirectory(MEGAShellExtFinder)
endif()

if(ENABLE_LINUX_EXT)
    option(ENABLE_EXT_DOLPHIN "Build the Dolphin shell extension" ON)
    option(ENABLE_EXT_NAUTILUS "Build the Nautilus shell extension" ON)
    option(ENABLE_EXT_THUNAR "Build the Thunar shell extension" ON)
    option(ENABLE_EXT_NEMO "Build the Nemo shell extension" ON)

    if(ENABLE_EXT_DOLPHIN)
        add_subdirectory(MEGAShellExtDolphin)
    endif()
    if(ENABLE_EXT_NAUTILUS)
        add_subdirectory(MEGAShellExtNautilus)
    endif()
    if(ENABLE_EXT_THUNAR)
        add_subdirectory(MEGAShellExtThunar)
    endif()
    if(ENABLE_EXT_NEMO)
        add_subdirectory(MEGAShellExtNemo)
    endif()
endif()

if (ENABLE_DESIGN_TOKENS_IMPORTER)
    add_subdirectory(DesignTokensImporter)
endif()

if (ENABLE_DESKTOP_APP_TESTS)
    add_subdirectory(MEGAAutoTests)
endif()
