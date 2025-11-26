cmake_minimum_required(VERSION 4.2.0)
project(chatbot_module LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
# Fetch nlohmann/json (header-only)
FetchContent_Declare(
  json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.12.0
)
FetchContent_MakeAvailable(json)

add_library(chatter
    src/chatbot.cpp
    src/detectLanguage.cpp
    src/processInput.cpp
)

target_include_directories(chatter PUBLIC include)
target_link_libraries(chatter PUBLIC nlohmann_json::nlohmann_json)

# demo executable
add_executable(chatbot_demo demo/main.cpp)
target_link_libraries(chatbot_demo PRIVATE chatter)

# install rules and binaries
install(DIRECTORY rules/ DESTINATION bin/rules)
install(TARGETS chatter chatbot_demo DESTINATION bin)
