cmake_minimum_required(VERSION 3.16)
project(StudentSystem VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.6 REQUIRED COMPONENTS Widgets)
# ElaWidgetTools 使用 Qt 的私有控件头。较新套件将它们放在独立的 CMake 包中。
if(NOT TARGET Qt6::WidgetsPrivate)
    find_package(Qt6 REQUIRED COMPONENTS WidgetsPrivate)
endif()
qt_standard_project_setup(REQUIRES 6.6)

if(MSVC)
    add_compile_options(/utf-8)
endif()
add_subdirectory(ElaWidgetTools/ElaWidgetTools)

qt_add_library(StudentCore STATIC
    student.cpp student.h
    studentroster.cpp studentroster.h
    studentcsv.cpp studentcsv.h
    user.cpp user.h
    usermanager.cpp usermanager.h
    operationlog.cpp operationlog.h
)
target_include_directories(StudentCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(StudentCore PUBLIC Qt6::Core)

qt_add_library(StudentWidgets STATIC
    loginwindow.cpp loginwindow.h
    mainwindow.cpp mainwindow.h
    studenteditor.cpp studenteditor.h
    studentcards.cpp studentcards.h
    actiondialog.cpp actiondialog.h
    cardwidget.h
    flatcardwidget.cpp flatcardwidget.h
    ModernAvatar.cpp ModernAvatar.h
)
target_link_libraries(StudentWidgets PUBLIC
    StudentCore
    Qt6::Widgets
    ElaWidgetTools
)

qt_add_executable(StudentSystem main.cpp resources.qrc)
target_link_libraries(StudentSystem PRIVATE StudentWidgets)
if(WIN32)
    target_sources(StudentSystem PRIVATE app_icon.rc)
    set_target_properties(StudentSystem PROPERTIES WIN32_EXECUTABLE "$<NOT:$<CONFIG:Debug>>")
endif()

install(TARGETS StudentSystem
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

option(BUILD_TESTING "Build StudentSystem tests" OFF)
if(BUILD_TESTING)
    enable_testing()
    find_package(Qt6 REQUIRED COMPONENTS Test)
    qt_add_executable(tst_roster tests/tst_roster.cpp)
    target_link_libraries(tst_roster PRIVATE StudentCore Qt6::Test)
    add_test(NAME roster COMMAND tst_roster -o -,txt)
    qt_add_executable(tst_windows tests/tst_windows.cpp resources.qrc)
    target_link_libraries(tst_windows PRIVATE StudentWidgets Qt6::Test)
    add_test(NAME windows COMMAND tst_windows -o -,txt)
endif()
