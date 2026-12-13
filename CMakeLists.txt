# CMakeLists.txt
# Author: Justin Thoreson
# Date: Fall 2026

cmake_minimum_required(VERSION 4.2.3)

project(War)
add_executable(War
	war.cpp
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
	target_compile_options(War PRIVATE
		-std=c++23
		-Wall -Werror -Wextra -Wpedantic
		-Wshadow -Wconversion -Wsign-conversion -Wnull-dereference
		$<$<CONFIG:Debug>:-ggdb>
		$<$<CONFIG:Release>:-O3>
		#-DPLAYER_INPUT
	)
elseif(MSVC)
	target_compile_options(War PRIVATE
		/std:c++latest
		/Wall /WX /EHsc # /O2
		#/wd4514 # Unreferenced inline function has been removed (/O2 only)
		/wd4710 # Function marked inline was not inlined (/O2 only)
		/wd4711 # Function was marked inline automatically (/O2 only)
		/wd5045 # Compiler may insert a Spectre mitigation
		#/D PLAYER_INPUT
	)
endif()
