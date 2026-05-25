# Installation Guide

## System Requirements

- **OS**: Linux, macOS, or Windows
- **Compiler**: GCC 7+, Clang 5+, or MSVC 2019+
- **CMake**: 3.16 or higher
- **RAM**: 2 GB minimum
- **Disk Space**: 500 MB for dependencies and build

## Step-by-Step Installation

### Linux (Ubuntu/Debian)

#### 1. Install Dependencies

```bash
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    git \
    libssl-dev \
    libboost-all-dev \
    qt5-qmake \
    qt5-default \
    libqt5core5a \
    libqt5gui5 \
    libqt5widgets5 \
    libqt5opengl5
```

#### 2. Clone or Download the Project

```bash
git clone <repository-url>
cd CryptographyApplication
```

#### 3. Build the Project

```bash
chmod +x build.sh
./build.sh
```

#### 4. Run the Application

```bash
cd build
./CryptographyApp
```

### Linux (Fedora/RHEL)

#### 1. Install Dependencies

```bash
sudo dnf install -y \
    gcc-c++ \
    cmake \
    git \
    openssl-devel \
    boost-devel \
    qt5-qtbase-devel \
    qt5-qtbase-gui
```

#### 2. Build and Run

```bash
chmod +x build.sh
./build.sh
cd build
./CryptographyApp
```

### macOS

#### 1. Install Homebrew (if not installed)

```bash
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
```

#### 2. Install Dependencies

```bash
brew install cmake openssl boost qt5
```

#### 3. Build the Project

```bash
chmod +x build.sh
./build.sh
```

#### 4. Run the Application

```bash
cd build
./CryptographyApp
```

### Windows

#### 1. Install Visual Studio

- Download Visual Studio 2019 or later from https://visualstudio.microsoft.com/
- Install with C++ development tools

#### 2. Install CMake

- Download from https://cmake.org/download/
- Add to PATH during installation

#### 3. Install OpenSSL

- Download from https://slproweb.com/products/Win32OpenSSL.html
- Install to `C:\OpenSSL-Win64` (or similar)
- Add to PATH

#### 4. Install Qt5

- Download from https://www.qt.io/download
- Install to `C:\Qt\5.15.x` (or similar)
- Add to PATH

#### 5. Install Boost

- Download from https://www.boost.org/
- Or use vcpkg: `vcpkg install boost:x64-windows`

#### 6. Build the Project

```cmd
build.bat
```

#### 7. Run the Application

```cmd
cd build
CryptographyApp.exe
```

## Troubleshooting Installation

### CMake not found

**Linux/macOS:**
```bash
sudo apt-get install cmake  # Ubuntu/Debian
brew install cmake          # macOS
```

**Windows:**
- Download from https://cmake.org/download/
- Add to PATH: `C:\Program Files\CMake\bin`

### OpenSSL not found

**Linux:**
```bash
sudo apt-get install libssl-dev
```

**macOS:**
```bash
brew install openssl
export OPENSSL_DIR=$(brew --prefix openssl)
```

**Windows:**
- Download from https://slproweb.com/products/Win32OpenSSL.html
- Set environment variable: `OPENSSL_DIR=C:\OpenSSL-Win64`

### Qt5 not found

**Linux:**
```bash
sudo apt-get install qt5-qmake qt5-default libqt5core5a libqt5gui5 libqt5widgets5
```

**macOS:**
```bash
brew install qt5
export Qt5_DIR=$(brew --prefix qt5)
```

**Windows:**
- Download from https://www.qt.io/download
- Set environment variable: `Qt5_DIR=C:\Qt\5.15.x\msvc2019_64`

### Boost not found

**Linux:**
```bash
sudo apt-get install libboost-all-dev
```

**macOS:**
```bash
brew install boost
```

**Windows:**
```cmd
vcpkg install boost:x64-windows
```

## Verifying Installation

### Test Build

```bash
cd build
cmake --version
make --version  # or nmake on Windows
```

### Test Run

```bash
./CryptographyApp
```

The application window should open with three tabs: Encryption, Decryption, and Digital Signatures.

## Advanced Configuration

### Custom OpenSSL Location

```bash
cmake -DOPENSSL_ROOT_DIR=/path/to/openssl ..
```

### Custom Qt5 Location

```bash
cmake -DQt5_DIR=/path/to/qt5 ..
```

### Custom Boost Location

```bash
cmake -DBOOST_ROOT=/path/to/boost ..
```

### Build Options

```bash
# Debug build
cmake -DCMAKE_BUILD_TYPE=Debug ..

# Release build with optimizations
cmake -DCMAKE_BUILD_TYPE=Release ..

# With verbose output
cmake --build . --verbose
```

## Docker Installation (Optional)

Create a `Dockerfile`:

```dockerfile
FROM ubuntu:20.04

RUN apt-get update && apt-get install -y \
    build-essential cmake git \
    libssl-dev libboost-all-dev \
    qt5-qmake qt5-default libqt5core5a libqt5gui5 libqt5widgets5

WORKDIR /app
COPY . .

RUN chmod +x build.sh && ./build.sh

EXPOSE 6000
CMD ["./build/CryptographyApp"]
```

Build and run:

```bash
docker build -t crypto-app .
docker run -it crypto-app
```

## Uninstallation

### Linux/macOS

```bash
cd build
make uninstall  # if installed with make install
rm -rf build
```

### Windows

- Delete the project folder
- Remove environment variables if set

## Next Steps

1. Read [README.md](README.md) for feature overview
2. Read [USAGE.md](USAGE.md) for detailed usage guide
3. Check [API Documentation](README.md#api-usage) for programming examples
4. Review [Security Considerations](README.md#security-considerations)

## Support

For installation issues:
1. Check the troubleshooting section above
2. Verify all dependencies are installed
3. Check CMake output for specific errors
4. Review OpenSSL, Qt5, and Boost documentation
5. Check system PATH and environment variables
