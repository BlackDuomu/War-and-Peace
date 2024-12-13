cmake_minimum_required(VERSION 3.16)

project(NationalWar VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS  Test)
find_package(Qt6 REQUIRED COMPONENTS Multimedia)


set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
)

set( SRC_DIR "src" )
set( INC_DIR "include" )

set(
        SOURCES
        ${INC_DIR}/basictypes.h
        ${INC_DIR}/exception.h
        ${INC_DIR}/interp.h
        ${INC_DIR}/latlon.h
        ${INC_DIR}/mathconsts.h
        ${INC_DIR}/misc.h
        ${INC_DIR}/noise.h
        ${INC_DIR}/noisegen.h
        ${INC_DIR}/vectortable.h
        ${INC_DIR}/model/cylinder.h
        ${INC_DIR}/model/line.h
        ${INC_DIR}/model/model.h
        ${INC_DIR}/model/plane.h
        ${INC_DIR}/model/sphere.h
        ${INC_DIR}/module/abs.h
        ${INC_DIR}/module/add.h
        ${INC_DIR}/module/billow.h
        ${INC_DIR}/module/blend.h
        ${INC_DIR}/module/cache.h
        ${INC_DIR}/module/checkerboard.h
        ${INC_DIR}/module/clamp.h
        ${INC_DIR}/module/const.h
        ${INC_DIR}/module/curve.h
        ${INC_DIR}/module/cylinders.h
        ${INC_DIR}/module/displace.h
        ${INC_DIR}/module/exponent.h
        ${INC_DIR}/module/invert.h
        ${INC_DIR}/module/max.h
        ${INC_DIR}/module/min.h
        ${INC_DIR}/module/module.h
        ${INC_DIR}/module/modulebase.h
        ${INC_DIR}/module/multiply.h
        ${INC_DIR}/module/perlin.h
        ${INC_DIR}/module/power.h
        ${INC_DIR}/module/ridgedmulti.h
        ${INC_DIR}/module/rotatepoint.h
        ${INC_DIR}/module/scalebias.h
        ${INC_DIR}/module/scalepoint.h
        ${INC_DIR}/module/select.h
        ${INC_DIR}/module/spheres.h
        ${INC_DIR}/module/terrace.h
        ${INC_DIR}/module/translatepoint.h
        ${INC_DIR}/module/turbulence.h
        ${INC_DIR}/module/voronoi.h
        ${SRC_DIR}/latlon.cpp
        ${SRC_DIR}/noisegen.cpp
        ${SRC_DIR}/model/cylinder.cpp
        ${SRC_DIR}/model/line.cpp
        ${SRC_DIR}/model/plane.cpp
        ${SRC_DIR}/model/sphere.cpp
        ${SRC_DIR}/module/abs.cpp
        ${SRC_DIR}/module/add.cpp
        ${SRC_DIR}/module/billow.cpp
        ${SRC_DIR}/module/blend.cpp
        ${SRC_DIR}/module/cache.cpp
        ${SRC_DIR}/module/checkerboard.cpp
        ${SRC_DIR}/module/clamp.cpp
        ${SRC_DIR}/module/const.cpp
        ${SRC_DIR}/module/curve.cpp
        ${SRC_DIR}/module/cylinders.cpp
        ${SRC_DIR}/module/displace.cpp
        ${SRC_DIR}/module/exponent.cpp
        ${SRC_DIR}/module/invert.cpp
        ${SRC_DIR}/module/max.cpp
        ${SRC_DIR}/module/min.cpp
        ${SRC_DIR}/module/modulebase.cpp
        ${SRC_DIR}/module/multiply.cpp
        ${SRC_DIR}/module/perlin.cpp
        ${SRC_DIR}/module/power.cpp
        ${SRC_DIR}/module/ridgedmulti.cpp
        ${SRC_DIR}/module/rotatepoint.cpp
        ${SRC_DIR}/module/scalebias.cpp
        ${SRC_DIR}/module/scalepoint.cpp
        ${SRC_DIR}/module/select.cpp
        ${SRC_DIR}/module/spheres.cpp
        ${SRC_DIR}/module/terrace.cpp
        ${SRC_DIR}/module/translatepoint.cpp
        ${SRC_DIR}/module/turbulence.cpp
        ${SRC_DIR}/module/voronoi.cpp
)





if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(NationalWar
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
            ${SOURCES}
        starter.h starter.cpp
        uniqueqpushbutton.h uniqueqpushbutton.cpp
        game.h game.cpp
        province.h province.cpp
        troop.h troop.cpp
        musicplayer.h musicplayer.cpp
        generalitempushbutton.h generalitempushbutton.cpp
        ai.h ai.cpp
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET NationalWar APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(NationalWar SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(NationalWar
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(NationalWar PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(NationalWar PRIVATE Qt6::Test)
target_link_libraries(NationalWar PRIVATE Qt6::Multimedia)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.NationalWar)
endif()
set_target_properties(NationalWar PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS NationalWar
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(NationalWar)
endif()


#
#include_directories("E:\\C&C++\\Qt\\NationalWar\\lib\\include")
#link_libraries("E:\\C&C++\\Qt\\NationalWar\\lib\\bin")
#LINK_LIBRARIES("E:\\C&C++\\Qt\\NationalWar\\lib\\bin\\libnoise.lib")
#target_link_libraries(NationalWar PRIVATE E:\\C&C++\\Qt\\NationalWar\\lib\\bin\\libnoise.lib)



