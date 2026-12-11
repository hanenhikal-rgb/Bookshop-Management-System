
cmake_minimum_required(VERSION 3.16)
project(BookshopManagementSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(BookshopManagementSystem
    include/BookshopApp.h

    src/main.cpp
    src/Book.cpp
    src/Customer.cpp
    src/Inventory.cpp
    src/OrderItem.cpp
    src/Sale.cpp
    src/User.cpp
    src/StorageManager.cpp
    src/BookshopApp.cpp
)

target_include_directories(BookshopManagementSystem PRIVATE include)
target_link_libraries(BookshopManagementSystem PRIVATE Qt6::Widgets)
