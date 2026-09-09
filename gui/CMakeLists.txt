cmake_minimum_required(VERSION 3.16)
project(adccs_gui LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# AUTOMOC: CMake tu dong chay Qt Meta-Object Compiler (moc) cho cac class co
# macro Q_OBJECT (QtEventListener, PpiWidget, TrackTableModel, MainWindow) -
# moc sinh code ho tro signal/slot ma compiler C++ chuan khong tu lam duoc.
set(CMAKE_AUTOMOC ON)

find_package(Qt5 COMPONENTS Widgets REQUIRED)
find_package(Threads REQUIRED)

include_directories(
    include
    ../core-engine/include
)

# Bien dich lai cac file nguon Core Engine (tru main.cpp cua ban console) -
# don gian hoa, tranh phai quan ly them 1 static library rieng giua 2 muc
# tieu build (console app va gui app). Trade-off: source duoc bien dich 2 lan
# (1 lan cho adccs_core, 1 lan cho adccs_gui) - chap nhan duoc voi quy mo
# project nay, co the toi uu thanh shared static lib neu du an lon hon.
set(CORE_SOURCES
    ../core-engine/src/CoordinateConverter.cpp
    ../core-engine/src/NetworkReceiver.cpp
    ../core-engine/src/Track.cpp
    ../core-engine/src/TrackManager.cpp
    ../core-engine/src/ConfigManager.cpp
    ../core-engine/src/SimpleJsonParser.cpp
)

set(GUI_SOURCES
    src/gui_main.cpp
    src/MainWindow.cpp
    src/PpiWidget.cpp
    src/TrackTableModel.cpp
)

# QUAN TRONG: phai liet ke ca HEADER co Q_OBJECT vao day, khong chi .cpp.
# Ly do (phat hien qua debug thuc te, khong phai ly thuyet): AUTOMOC dung
# include_directories() (khong phai target_include_directories()) de tim
# header co the KHONG tu dong quet duoc header nam khac thu muc voi .cpp
# tuong ung (include/ vs src/) - dan den moc khong chay, sinh loi link
# "undefined reference to vtable for X". Liet ke header truc tiep vao
# add_executable() buoc AUTOMOC nhan dien va xu ly dung.
set(GUI_HEADERS
    include/MainWindow.h
    include/PpiWidget.h
    include/TrackTableModel.h
    include/QtEventListener.h
)

add_executable(adccs_gui ${CORE_SOURCES} ${GUI_SOURCES} ${GUI_HEADERS})
target_link_libraries(adccs_gui PRIVATE Qt5::Widgets Threads::Threads)
