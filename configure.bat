@echo off
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_C_COMPILER=C:/mingw64/bin/gcc.exe -DCMAKE_CXX_COMPILER=C:/mingw64/bin/g++.exe -DCMAKE_TLS_CAINFO=C:/mingw64/etc/ssl/cacert.pem -DCMAKE_TLS_VERIFY=ON
if errorlevel 1 exit /b %errorlevel%
