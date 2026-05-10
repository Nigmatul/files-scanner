cmake_minimum_required(VERSION 3.16)

project(yadro_media_scanner VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(nlohmann_json 3.2.0 REQUIRED)
find_package(Threads REQUIRED)

add_executable(media_scanner
  main.cpp
  src/Config.cpp
  src/FileOutput.cpp
  src/FileUtils.cpp
  src/FilesScanner.cpp
  src/JsonSerializer.cpp
  src/ScannerServer.cpp
)

target_include_directories(media_scanner PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(media_scanner PRIVATE
  nlohmann_json::nlohmann_json
  Threads::Threads
)

target_compile_options(media_scanner PRIVATE
  $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
)

install(TARGETS media_scanner RUNTIME DESTINATION bin)
