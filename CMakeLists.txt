# CMakeList.txt: проект CMake для CPP_Tasks; 
#
cmake_minimum_required (VERSION 3.16)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("CPP_Tasks")

add_executable (CPP_Tasks "task1.cpp" "task1.h" "task3.cpp" "task2.h" "task3.h" "main.cpp" "src/contactdialog.cpp" "src/contactdialog.h" "src/database.cpp" "src/database.h" "src/main.cpp" "src/mainwindow.cpp" "src/mainwindow.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET CPP_Tasks PROPERTY CXX_STANDARD 20)
endif()

