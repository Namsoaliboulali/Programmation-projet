cmake_minimum_required(VERSION 3.16)
project(MangaManager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(manga
    main.cpp
    Manga.cpp
    Bibliotheque.cpp
    Application.cpp
)

if(WIN32)
    target_link_libraries(manga PRIVATE shell32)
endif()
