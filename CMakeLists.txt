cmake_minimum_required(VERSION 3.16)
project(CryptographyApplication)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(OpenSSL REQUIRED)
find_package(Boost REQUIRED COMPONENTS system)

# Include directories
include_directories(${OPENSSL_INCLUDE_DIR})
include_directories(${Boost_INCLUDE_DIRS})
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/crypto/encryption.cpp
    src/crypto/hashing.cpp
    src/crypto/digital_signature.cpp
    src/crypto/secure_storage.cpp
    src/gui/main_window.cpp
    src/gui/encryption_widget.cpp
    src/gui/decryption_widget.cpp
    src/gui/signature_widget.cpp
    src/main.cpp
)

# Create executable
add_executable(CryptographyApp ${SOURCES})

# Link libraries
target_link_libraries(CryptographyApp 
    ${OPENSSL_LIBRARIES}
    ${Boost_LIBRARIES}
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
)

# Qt5 MOC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
find_package(Qt5 COMPONENTS Core Gui Widgets REQUIRED)
