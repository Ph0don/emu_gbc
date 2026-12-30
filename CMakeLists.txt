cmake_minimum_required(VERSION 4.0)

set(CMAKE_CXX_STANDARD 23)

project(emu_gbc)

add_executable(emu_gbc)
target_sources(emu_gbc PRIVATE 
	src/main.cpp
	src/registers.cpp)


