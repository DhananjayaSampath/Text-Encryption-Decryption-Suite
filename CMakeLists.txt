cmake_minimum_required(VERSION 3.16)

project(TextEncryptDecryptSuite LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/CaesarCipher.cpp
    src/AtbashCipher.cpp
    src/VigenereCipher.cpp
    src/SubstitutionCipher.cpp
    src/ColumnarTranspositionCipher.cpp
    src/XORCipher.cpp
    src/FileHandler.cpp
)

set(HEADERS
    src/MainWindow.h
    src/Cipher.h
    src/CaesarCipher.h
    src/AtbashCipher.h
    src/VigenereCipher.h
    src/SubstitutionCipher.h
    src/ColumnarTranspositionCipher.h
    src/XORCipher.h
    src/FileHandler.h
)

set(UIS
    src/MainWindow.ui
)

add_executable(${PROJECT_NAME}
    ${SOURCES}
    ${HEADERS}
    ${UIS}
)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets)
