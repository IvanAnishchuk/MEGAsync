cmake_minimum_required(VERSION 3.18)
cmake_policy(SET CMP0091 NEW)

find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui Network Qml Quick QuickWidgets StateMachine)
find_package(sdklib REQUIRED)

find_package(Catch2 3 REQUIRED)
find_package(TrompeLoeil REQUIRED)

#-------------- MEGA Sync unit tests --------------------

add_executable(UnitTests)

set(CMAKE_AUTOUIC ON)

set_target_properties(UnitTests
    PROPERTIES
    AUTOUIC ON # Activates the User Interface Compiler generator for Qt.
    AUTOMOC ON # Activates the meta-object code generator for Qt.
)

target_compile_definitions(UnitTests
    PUBLIC
    __STDC_FORMAT_MACROS
    $<$<BOOL:${WIN32}>:PUBLIC NOMINMAX WIN32_LEAN_AND_MEAN UNICODE>
    $<$<BOOL:${ENABLE_ISOLATED_GFX}>:ENABLE_SDK_ISOLATED_GFX>
    $<$<BOOL:${USE_BREAKPAD}>:USE_BREAKPAD>
)
target_platform_compile_options(TARGET UnitTests UNIX -Wall -Wextra -Wconversion -Wno-unused-parameter -D__STDC_FORMAT_MACROS)

# Mirror the desktop-app target's hardening warnings so the test build catches
# the same issues. Same compiler split as src/MEGASync/CMakeLists.txt.
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(UnitTests PRIVATE
        -Wcast-align -Wcast-qual -Wformat=2 -Wimplicit-fallthrough
        -Wmisleading-indentation -Wduplicated-cond -Wlogical-op
        -Wredundant-decls -Wdouble-promotion -Wundef)
elseif (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(UnitTests PRIVATE
        -Wcast-align -Wcast-qual -Wformat=2 -Wundef -Wnewline-eof
        -Wcomma -Wconditional-uninitialized -Wpessimizing-move
        -Wredundant-move -Wself-assign -Wover-aligned
        -Wimplicit-fallthrough -Wdouble-promotion)
endif()

set(UNIT_TEST_FILES
    AllMegaIncludes.h
    main.cpp
    MegaCatchReporter.cpp MegaCatchReporter.h
    MegaCatchReporterUtilities.cpp MegaCatchReporterUtilities.h
    ScaleFactorManagerTestFixture.cpp ScaleFactorManagerTestFixture.h
    StringConversions.h
    ScaleFactorManagerTests.cpp
    control/TransferBatchTests.cpp
    control/TransferRemainingTimeTests.cpp
    control/UtilitiesTests.cpp
    gui/WordWrapLabelTests.cpp
)

if(USE_BREAKPAD)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(breakpad REQUIRED IMPORTED_TARGET breakpad breakpad-client)

    set(CRASH_BACKEND_URL "$ENV{MEGA_CRASH_BACKEND_URL}" CACHE STRING "Crash backend URL")
    target_compile_definitions(UnitTests PRIVATE CRASH_BACKEND_URL="${CRASH_BACKEND_URL}")

    message(STATUS "Breakpad added")
endif()

if (WIN32)
    find_package(Qt6 REQUIRED COMPONENTS WinExtras)
elseif (APPLE)
    find_package(Qt6 REQUIRED COMPONENTS MacExtras Svg)
else()
    find_package(Qt6 REQUIRED COMPONENTS Svg)
endif()

set_property(TARGET UnitTests
    PROPERTY AUTOUIC_SEARCH_PATHS
    ${MegaSyncDir}/gui/linux ${MegaSyncDir}/gui/node_selector/gui/linux ${MegaSyncDir}/gui/ui ${MegaSyncDir}/gui
)

target_sources(UnitTests
    PRIVATE
    ${UNIT_TEST_FILES}
    ${MEGA_DESKTOP_APP_SOURCES}
)

set(ExecutableTarget UnitTests)
set(DontUseResources ON)

include(${MegaSyncDir}/control/control.cmake)
include(${MegaSyncDir}/gui/gui.cmake)
include(${MegaSyncDir}/syncs/syncs.cmake)
include(${MegaSyncDir}/platform/platform.cmake)
include(${MegaSyncDir}/transfers/transfers.cmake)
include(${MegaSyncDir}/stalled_issues/stalledissues.cmake)
include(${MegaSyncDir}/node_selector/nodeselector.cmake)
include(${MegaSyncDir}/notifications/notifications.cmake)
include(${MegaSyncDir}/UserAttributesRequests/userattributesrequests.cmake)

target_link_libraries(UnitTests
    PRIVATE
    trompeloeil::trompeloeil
    MEGA::SDKlib
    MEGA::SDKQtBindings
    $<$<BOOL:${WIN32}>:Qt6::WinExtras>
    $<$<BOOL:${APPLE}>:Qt6::MacExtras>
    $<$<BOOL:${UNIX}>:Qt6::Svg>
    $<$<BOOL:${USE_BREAKPAD}>:PkgConfig::breakpad>
    Qt6::Widgets
    Qt6::Core
    Qt6::Gui
    Qt6::Network
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickWidgets
    Qt6::StateMachine
    Catch2::Catch2
    z
    )

target_include_directories(UnitTests PRIVATE ../3rdparty ${MegaSyncDir})
