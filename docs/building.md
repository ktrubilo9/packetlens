# Installing and building

## Requirements

- Linux
- C++20 compiler
- CMake 3.19 or newer
- Git

Live capture requires root privileges or `CAP_NET_RAW`.

## Install

Build and install the Debian package on Ubuntu or Debian:

```sh
sudo apt update
sudo apt install -y cmake g++ dpkg-dev git

git clone --recurse-submodules https://github.com/ktrubilo9/packetlens.git
cd packetlens

cmake -S . -B build-deb \
    -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_TESTING=OFF

cmake --build build-deb --parallel
cd build-deb
cpack -G DEB

sudo apt install ./packetlens_*.deb
```

Verify the installation:

```sh
packetlens --version
man packetlens
```

Live packet capture requires root privileges or `CAP_NET_RAW`.

## Build

```sh
git clone --recurse-submodules https://github.com/ktrubilo9/packetlens.git
cd packetlens
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
```

For an existing clone, fetch fmt and Catch2 with `git submodule update --init --recursive`.
To build without tests, add `-DBUILD_TESTING=OFF` to the CMake configuration command.
