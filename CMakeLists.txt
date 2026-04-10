cmake_minimum_required(VERSION 3.19)
project(Laba2 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)

qt_standard_project_setup()

qt_add_executable(Laba2
    WIN32 MACOSX_BUNDLE
    main.cpp
    Sequence.h
    DynamicArray.h
    ArraySequence.h
    LinkedList.h
    LinkedListSequence.h
    SegmentedList.h
    ZipUnzip.h
    MapUtils.h
    Exceptions.h
    MainWindowInt.h
    MainWindowDouble.h
    MainWindowChar.h
    MainWindowString.h
    Center.h
    SequenceException.h
)

qt_add_translations(
    TARGETS Laba2
    TS_FILES Laba2_ru_RU.ts
)

target_link_libraries(Laba2
    PRIVATE
        Qt::Core
        Qt::Widgets
)

include(GNUInstallDirs)

install(TARGETS Laba2
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Laba2
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
