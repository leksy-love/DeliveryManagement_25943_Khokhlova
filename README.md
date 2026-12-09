# Order Delivery Management

A small C++17 desktop application for creating delivery orders, maintaining a courier list, assigning couriers, and tracking delivery stages. The graphical interface uses FLTK.

## Features

- Create orders with a customer name, delivery address, and order contents.
- View active orders separately from completed deliveries.
- Add couriers and see whether each courier is available or busy.
- Assign only an unassigned order to an available courier.
- Keep a courier assigned to the same order until delivery is completed.
- Prevent a courier from receiving a second active order.
- Follow the status sequence: `Waiting for courier` -> `Courier assigned` -> `In transit` -> `Delivered`.
- Move delivered orders to the separate `Delivered` tab. The courier becomes available again.

All data is kept in memory while the application is running. Closing the application clears the data. File storage, accounts, route planning, maps, and databases are intentionally outside this project's scope.

## Requirements

- Windows 11 (64-bit)
- MinGW-w64 with `g++`, `gcc`, and `mingw32-make` available in `PATH`
- CMake 3.20 or newer
- Internet connection for the first configuration (FLTK is downloaded automatically)

The project commands below use the MinGW-w64 installation at `C:\\mingw64\\bin`.

## Build from Windows Command Prompt (`cmd`)

Open `cmd`, change to the project directory, and run:

```bat
configure.bat
build.bat
```

Or run the commands directly:

```bat
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_C_COMPILER=C:/mingw64/bin/gcc.exe -DCMAKE_CXX_COMPILER=C:/mingw64/bin/g++.exe
cmake --build build --parallel
```

The first CMake configuration downloads the pinned FLTK 1.4.5 source archive and configures it as part of this build. No separate FLTK or Git installation is required. Later builds reuse the downloaded source in the `build` directory.

If your CMake/MinGW distribution does not have a configured CA certificate store and the FLTK download fails with an SSL certificate error, download the CA bundle from <https://curl.se/ca/cacert.pem>, save it as `C:\\mingw64\\etc\\ssl\\cacert.pem`, then configure with:

```bat
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_C_COMPILER=C:/mingw64/bin/gcc.exe -DCMAKE_CXX_COMPILER=C:/mingw64/bin/g++.exe -DCMAKE_TLS_CAINFO=C:/mingw64/etc/ssl/cacert.pem -DCMAKE_TLS_VERIFY=ON
```

Run the application:

```bat
build\\DeliveryManagement.exe
```

If CMake reports that it cannot find `mingw32-make`, check that it is available:

```bat
where mingw32-make
```

If you change compiler versions or compiler locations, delete the `build` directory before configuring again. CMake caches the compiler selected on the first configuration.

## Generate API documentation

Doxygen is optional and is not required to build or run the application. If Doxygen is installed, run:

```bat
cmake --build build --target project_docs
```

Generated HTML documentation is placed in `docs/html`.

## Project structure

```text
DeliveryManagement_FLTK/
|-- CMakeLists.txt
|-- Doxyfile
|-- README.md
|-- configure.bat
|-- build.bat
|-- src/
|   |-- main.cpp
|   |-- model/
|   |   |-- order.h / order.cpp
|   |   |-- courier.h / courier.cpp
|   |   `-- delivery_system.h / delivery_system.cpp
|   `-- ui/
|       `-- main_window.h / main_window.cpp
`-- docs/
```

## Design notes

The model is separated from the FLTK interface. `Order` and `Courier` represent the main domain objects. `DeliverySystem` owns their collections and enforces assignment availability and valid status transitions. The interface calls these operations and refreshes the displayed lists.

The implementation uses namespaces, separate header/source files, private data members, constructors with initializer lists, const getters, `std::vector`, and standard algorithms. No design pattern is introduced because the current requirements do not need one.
