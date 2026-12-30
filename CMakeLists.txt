cmake_minimum_required(VERSION 3.16)

project(fatigue_cracks VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC_SEARCH_PATHS src src/ui src/resources)

#find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
#find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Qt5 REQUIRED COMPONENTS Widgets Charts)

include_directories(
    src
    src/ui
    src/core
)

set(PROJECT_SOURCES
#------------original PROJECT SOURCES-----before messing with CMAKE)--------
#        src/main.cpp
#        src/ui/mainwindow.cpp
#        src/ui/mainwindow.h
#        src/ui/mainwindow.ui
#        src/ui/semiellipticalsurfacecrackdialog.h
#        src/ui/semiellipticalsurfacecrackdialog.cpp
#        src/ui/semiellipticalsurfacecrackdialog.ui
#
#        resources/resources.qrc
#------------original PROJECT SOURCES-- END ---before messing with CMAKE)--------

src/main.cpp

    src/ui/mainwindow.cpp
    src/ui/mainwindow.h
    src/ui/mainwindow.ui

    src/ui/semiellipticalsurfacecrackdialog.cpp
    src/ui/semiellipticalsurfacecrackdialog.h
    src/ui/semiellipticalsurfacecrackdialog.ui

    src/ui/embeddedellipticalcrackdialog.cpp
    src/ui/embeddedellipticalcrackdialog.h
    src/ui/embeddedellipticalcrackdialog.ui
 #   embeddedellipticalcrackdialog.cpp
 #   embeddedellipticalcrackdialog.h
 #   embeddedellipticalcrackdialog.ui

    src/ui/statusdialog.cpp
    src/ui/statusdialog.h
    src/ui/statusdialog.ui

    src/core/ploading.cpp
    src/core/ploading.h

    src/core/pmaterial.cpp
    src/core/pmaterial.h

    src/core/pfatiguecrack.cpp
    src/core/pfatiguecrack.h

    src/core/psurfacecrack.cpp
    src/core/psurfacecrack.h

    src/core/pcracksimulation.cpp
    src/core/pcracksimulation.h

    src/core/types.h

    resources/resources.qrc

)
#-----------ovi comment start)--------------------
#if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
#    qt_add_executable(fatigue_cracks
#        MANUAL_FINALIZATION
#        ${PROJECT_SOURCES}
#        src/ui/semiellipticalsurfacecrackdialog.h src/ui/semiellipticalsurfacecrackdialog.cpp src/ui/semiellipticalsurfacecrackdialog.ui
#        src/core/ploading.h src/core/ploading.cpp
#        src/core/pmaterial.h src/core/pmaterial.cpp
#        src/core/pfatiguecrack.h src/core/pfatiguecrack.cpp
#        src/core/types.h
#        src/core/psurfacecrack.h src/core/psurfacecrack.cpp
#        resources/resources.qrc
#        src/ui/statusdialog.h src/ui/statusdialog.cpp src/ui/statusdialog.ui
#    )
#-----------ovi commentEND--------------------

# Define target properties for Android with Qt 6 as:
#    set_property(TARGET fatigue_cracks APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
#-----------ovi comment start)--------------------
#else()
#    if(ANDROID)
#        add_library(fatigue_cracks SHARED
#            ${PROJECT_SOURCES}
#        )
#-----------ovi commentEND--------------------

# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")

#-----------ovi comment start)--------------------
#    else()
#-----------ovi commentEND--------------------

        add_executable(fatigue_cracks
            ${PROJECT_SOURCES}
            src/core/pembeddedcrack.h src/core/pembeddedcrack.cpp
            src/core/pplotwidget.h src/core/pplotwidget.cpp

#            src/core/pcracksimulation.h src/core/pcracksimulation.cpp
#            src/ui/embeddedellipticalcrackdialog.h src/ui/embeddedellipticalcrackdialog.cpp
#            embeddedellipticalcrackdialog.h embeddedellipticalcrackdialog.cpp embeddedellipticalcrackdialog.ui
        )
#-----------ovi comment start)--------------------
#    endif()
#endif()
#-----------ovi commentEND--------------------

#target_link_libraries(fatigue_cracks PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(fatigue_cracks PRIVATE Qt5::Widgets Qt5::Charts)



# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.

#-----------ovi comment start)--------------------
#if(${QT_VERSION} VERSION_LESS 6.1.0)
#  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.fatigue_cracks)
#endif()
 #-----------ovi commentEND--------------------
set_target_properties(fatigue_cracks PROPERTIES
#-----------ovi comment start)--------------------
#    ${BUNDLE_ID_OPTION}
#    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
#    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
 #-----------ovi commentEND--------------------
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS fatigue_cracks
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
#-----------ovi comment start)--------------------
#if(QT_VERSION_MAJOR EQUAL 6)
#    qt_finalize_executable(fatigue_cracks)
#endif()
#-----------ovi commentEND--------------------
