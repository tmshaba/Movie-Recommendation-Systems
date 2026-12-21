cmake_minimum_required(VERSION 3.16)
project(MovieRecommender LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Общая библиотека с логикой проекта (чтобы не пересобирать файлы для каждого теста)
add_library(mr_core STATIC
    src/utils/StringUtils.cpp
    src/models/Movie.cpp
    src/models/User.cpp
    src/repositories/FileMovieRepository.cpp
    src/repositories/FileUserRepository.cpp
    src/services/TasteAnalyzer.cpp
    src/services/ContentRecommender.cpp
    src/services/PopularityRecommender.cpp
    src/services/CatalogService.cpp
    src/ui/ConsoleUI.cpp
)

target_include_directories(mr_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(mr_core PUBLIC /utf-8 /W4)
else()
    target_compile_options(mr_core PUBLIC -Wall -Wextra -Wpedantic)
endif()

# Основное консольное приложение
add_executable(movie_recommender src/main.cpp)
target_link_libraries(movie_recommender PRIVATE mr_core)

# Автономные модульные тесты
enable_testing()

add_executable(test_models tests/test_models.cpp)
target_link_libraries(test_models PRIVATE mr_core)
add_test(NAME TestModels COMMAND test_models)

add_executable(test_analyzer tests/test_analyzer.cpp)
target_link_libraries(test_analyzer PRIVATE mr_core)
add_test(NAME TestAnalyzer COMMAND test_analyzer)

add_executable(test_recommenders tests/test_recommenders.cpp)
target_link_libraries(test_recommenders PRIVATE mr_core)
add_test(NAME TestRecommenders COMMAND test_recommenders)