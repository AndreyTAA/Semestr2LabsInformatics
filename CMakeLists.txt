cmake_minimum_required(VERSION 3.19)
project(Laba3 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools Multimedia MultimediaWidgets)

qt_standard_project_setup()

qt_add_executable(Laba3
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    Sequence.h
    DynamicArray.h
    ArraySequence.h
    LinkedList.h
    LinkedListSequence.h
    SequenceException.h
    MapUtils.h
    ZipUnzip.h
    SegmentedDeque.h
    TaskA-8.h
    TaskA-13.h
    TaskA-12.h
    MatrixCalculator.h
    authdialog.h authdialog.cpp
    registerdialog.h registerdialog.cpp
    hanoitower.h hanoitower.cpp
    matrixwidget.h matrixwidget.cpp
    MatrixCalculator.cpp
    statisticswidget.h statisticswidget.cpp
    wordindexwidget.h wordindexwidget.cpp
    MonstersCorporation.h
)

qt_add_translations(
    TARGETS Laba3
    TS_FILES Laba3_ru_RU.ts
)

target_link_libraries(Laba3
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Multimedia
        Qt::MultimediaWidgets
)

include(GNUInstallDirs)

install(TARGETS Laba3
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Laba3
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
