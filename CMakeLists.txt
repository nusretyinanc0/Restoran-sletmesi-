cmake_minimum_required(VERSION 3.20)

project(RestoranYonetimProjesi)



set(CMAKE_CXX_STANDARD 17)





include_directories(include)

include_directories(include/models)

include_directories(include/repository)

include_directories(include/service)

include_directories(utils)





add_executable(restoran_yonetim main.cpp)