#
# MEGA Desktop App
#

if(POLICY CMP0177)
    cmake_policy(SET CMP0177 NEW)
endif()

if (WIN32)
    add_executable(MEGAsync WIN32)
elseif (APPLE)
    add_executable(MEGAsync MACOSX_BUNDLE)
else()
    add_executable(MEGAsync)
    set_target_properties(MEGAsync PROPERTIES OUTPUT_NAME "megasync")
endif()

set(MEGA_DESKTOP_APP_HEADERS
    BlockingStageProgressController.h
    CommonMessages.h
    EventUpdater.h
    FolderTransferEvents.h
    FolderTransferListener.h
    MegaApplication.h
    ScaleFactorManager.h
    ScanStageController.h
    TransferQuota.h
    UserAlertTimedClustering.h
    drivedata.h
)

set(MEGA_DESKTOP_APP_SOURCES
    BlockingStageProgressController.cpp
    CommonMessages.cpp
    EventUpdater.cpp
    FolderTransferListener.cpp
    MegaApplication.cpp
    ScaleFactorManager.cpp
    ScanStageController.cpp
    TransferQuota.cpp
    UserAlertTimedClustering.cpp
    drivedata.cpp
    main.cpp
)

if (WIN32)
    set(RESOURCE_FILES
        ${CMAKE_CURRENT_SOURCE_DIR}/icon.rc
        ${CMAKE_CURRENT_SOURCE_DIR}/config.rc
    )
elseif (APPLE)
    set(RESOURCE_FILES
        ${CMAKE_CURRENT_SOURCE_DIR}/app.icns
        ${CMAKE_CURRENT_SOURCE_DIR}/appicon32.tiff
        ${CMAKE_CURRENT_BINARY_DIR}/Resources_common.rcc
        ${CMAKE_CURRENT_BINARY_DIR}/Resources_qml.rcc
        ${CMAKE_CURRENT_BINARY_DIR}/Resources_light.rcc
        ${CMAKE_CURRENT_BINARY_DIR}/Resources_dark.rcc
        ${CMAKE_CURRENT_BINARY_DIR}/qml.rcc
    )

    set_target_properties(MEGAsync PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_SOURCE_DIR}/Info_MEGA.plist
        RESOURCE "${RESOURCE_FILES}"
    )
endif()

target_sources(MEGAsync
    PRIVATE
    ${MEGA_DESKTOP_APP_HEADERS}
    ${MEGA_DESKTOP_APP_SOURCES}
    ${RESOURCE_FILES}
)

# Activate properties for Qt code
set_target_properties(MEGAsync
    PROPERTIES
    AUTOUIC ON # Activates the User Interface Compiler generator for Qt.
    AUTOMOC ON # Activates the meta-object code generator for Qt.
    AUTORCC OFF # Activates the creation of rules over qrc files
)


find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui Network Qml Quick QuickWidgets StateMachine)
find_package(Qt6LinguistTools REQUIRED)
qt6_create_translation(QM_OUTPUT ${CMAKE_CURRENT_SOURCE_DIR} gui/translations/translation.source.ts
    OPTIONS -locations none -no-ui-lines -no-obsolete)

# Generate ts files before MEGAsync is compiled
add_custom_target(generate_ts DEPENDS ${QM_OUTPUT})
add_dependencies(MEGAsync generate_ts)

target_include_directories(MEGAsync PRIVATE ${CMAKE_CURRENT_LIST_DIR})
target_include_directories(MEGAsync PRIVATE ${CMAKE_CURRENT_LIST_DIR}/mega/bindings/qt)

set(ExecutableTarget MEGAsync)

include(control/control.cmake)
include(gui/gui.cmake)
include(notifications/notifications.cmake)
include(platform/platform.cmake)
include(qtlockedfile/qtlockedfile.cmake)
include(stalled_issues/stalledissues.cmake)
include(node_selector/nodeselector.cmake)
include(syncs/syncs.cmake)
include(transfers/transfers.cmake)
include(UserAttributesRequests/userattributesrequests.cmake)

target_compile_definitions(MEGAsync
    PUBLIC
    __STDC_FORMAT_MACROS
    QT_NO_CAST_FROM_ASCII QT_NO_CAST_TO_ASCII
    $<$<CONFIG:Debug>:LOG_TO_STDOUT LOG_TO_LOGGER CREATE_COMPATIBLE_MINIDUMPS>
    $<$<BOOL:${WIN32}>:PUBLIC NOMINMAX WIN32_LEAN_AND_MEAN UNICODE>
    $<$<BOOL:${ENABLE_ISOLATED_GFX}>:ENABLE_SDK_ISOLATED_GFX>
    $<$<BOOL:${USE_BREAKPAD}>:USE_BREAKPAD>
)

# Load and link needed libraries for the Desktop App target
if(USE_BREAKPAD)

    if(NOT DEFINED CACHE{CRASH_BACKEND_URL})
        set(CRASH_BACKEND_URL "" CACHE STRING "Crash backend URL")
    endif()
    if(DEFINED ENV{MEGA_CRASH_BACKEND_URL} AND NOT "$ENV{MEGA_CRASH_BACKEND_URL}" STREQUAL "")
        set(CRASH_BACKEND_URL "$ENV{MEGA_CRASH_BACKEND_URL}" CACHE STRING "Crash backend URL" FORCE)
    endif()
    if("${CRASH_BACKEND_URL}" STREQUAL "")
        message(WARNING "CRASH_BACKEND_URL is empty. Crash reporting may not function correctly.")
    endif()
    target_compile_definitions(MEGAsync PRIVATE CRASH_BACKEND_URL="${CRASH_BACKEND_URL}")

    message(STATUS "Breakpad added")
endif()

if (WIN32)
    find_package(Qt6 REQUIRED COMPONENTS WinExtras)
elseif (APPLE)
    find_package(Qt6 REQUIRED COMPONENTS MacExtras Svg)
else()
    find_package(Qt6 REQUIRED COMPONENTS Svg)
endif()

find_package(sdklib REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(breakpad IMPORTED_TARGET breakpad breakpad-client)
message(STATUS "Building the MEGA Desktop App with Qt v${Qt6_VERSION} from ${Qt6_DIR}")

target_link_libraries(MEGAsync
    PUBLIC
    MEGA::SDKlib
    MEGA::SDKQtBindings
    $<$<BOOL:${WIN32}>:Qt6::WinExtras>
    $<$<BOOL:${APPLE}>:Qt6::MacExtras>
    $<$<BOOL:${UNIX}>:Qt6::Svg>
    Qt6::Widgets
    Qt6::Core
    Qt6::Gui
    Qt6::Network
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickWidgets
    Qt6::StateMachine
    $<$<BOOL:${USE_BREAKPAD}>:PkgConfig::breakpad>
    z
)

## Adjust compilation flags for warnings and errors ##
target_platform_compile_options(
    TARGET MEGAsync
    WINDOWS /W4
            /wd4201 # nameless struct/union (nonstandard)
            /wd4458 # identifier hides class member
            /wd4100 # unreferenced formal parameter
            /wd4456 # declaration hides previous local declaration
            /we4800 # Implicit conversion from 'type' to bool. Possible information loss
    UNIX $<$<CONFIG:Debug>:-ggdb3> -Wall -Wextra -Wconversion -Wno-unused-parameter -D__STDC_FORMAT_MACROS
)

# Extra warnings verified to build cleanly on this tree. Split by compiler
# because each set was measured at zero on that compiler and some flags are
# compiler-specific (GCC: -Wduplicated-cond/-Wlogical-op/-Wmisleading-indentation/
# -Wredundant-decls; Clang: -Wcomma/-Wconditional-uninitialized/-Wover-aligned/etc.).
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(MEGAsync PRIVATE
        -Wcast-align
        -Wcast-qual
        -Wformat=2
        -Wimplicit-fallthrough
        -Wmisleading-indentation
        -Wduplicated-cond
        -Wlogical-op
        -Wredundant-decls
        -Wdouble-promotion
        -Wundef
    )
elseif (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(MEGAsync PRIVATE
        -Wcast-align
        -Wcast-qual
        -Wformat=2
        -Wundef
        -Wnewline-eof
        -Wcomma
        -Wconditional-uninitialized
        -Wpessimizing-move
        -Wredundant-move
        -Wself-assign
        -Wover-aligned
        -Wimplicit-fallthrough
        -Wdouble-promotion
    )
endif()

if (ENABLE_DESKTOP_APP_WERROR)
    target_platform_compile_options(
        TARGET MEGAsync
        WINDOWS /WX
        UNIX  $<$<CONFIG:Debug>: -Werror
                                 -Wno-error=deprecated-declarations> # Kept as a warning, do not promote to error.
    )
endif()

# Install MEGAsync binary, dynamic libraries and, if needed, deploy Qt dependencies.
if (UNIX AND NOT APPLE)

    install(TARGETS MEGAsync RUNTIME) # In CMAKE_INSTALL_LIBDIR directory

    # Install GFX worker if needed
    if(TARGET gfxworker)
        install(TARGETS gfxworker RUNTIME) # In CMAKE_INSTALL_LIBDIR directory
    endif()

    set(vcpkg_lib_folder "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/$<$<CONFIG:Debug>:debug/>lib/")


    if(DEPLOY_QT_LIBRARIES)
        include(desktopapp_deploy_qt)
    endif()

endif()

# Amend manifest to tell Windows that the application is DPI aware (needed for Windows 10 and up)
if (MSVC)
    add_custom_command(
        TARGET MEGAsync
        POST_BUILD
        COMMAND "mt.exe" -manifest \"${CMAKE_CURRENT_SOURCE_DIR}\\MEGAsync.exe.manifest\" -inputresource:\"$<TARGET_FILE:MEGAsync>\"\;\#1 -outputresource:\"$<TARGET_FILE:MEGAsync>\"\;\#1
        COMMENT "Adding display aware manifest..."
    )
endif()

if (CMAKE_HOST_APPLE)
    add_custom_command(
            TARGET MEGAsync
            POST_BUILD
            COMMAND xcrun actool --compile "$<TARGET_FILE_DIR:MEGAsync>/../Resources" --include-all-app-icons --enable-on-demand-resources NO --enable-icon-stack-fallback-generation NO --platform macosx --minimum-deployment-target ${CMAKE_OSX_DEPLOYMENT_TARGET} "${CMAKE_CURRENT_SOURCE_DIR}/gui/images/MEGA_icon.icon"
            COMMENT "Building Assets.car in Resources..."
            )
endif()

# Copy GFX worker if needed
if(TARGET gfxworker)
    set_target_properties(gfxworker PROPERTIES OUTPUT_NAME "mega-desktop-app-gfxworker")
    add_custom_command(
        TARGET MEGAsync POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:gfxworker> $<TARGET_FILE_DIR:MEGAsync>
        COMMENT "Copying gfxworker for MEGAsync."
    )
endif()

