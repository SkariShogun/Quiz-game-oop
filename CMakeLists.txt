cmake_minimum_required(VERSION 3.21)

project(cvik_qt_1 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets)

qt_add_executable(cvik_qt_1
	main.cpp
	cvik_qt_1.cpp
	cvik_qt_1.h
	cvik_qt_1.ui
	cvik_qt_1.qrc
)

target_link_libraries(cvik_qt_1 PRIVATE Qt6::Widgets)

if (WIN32)
	set_target_properties(cvik_qt_1 PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

include(GNUInstallDirs)
install(TARGETS cvik_qt_1
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
