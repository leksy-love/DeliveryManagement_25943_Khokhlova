@echo off
cmake --build build --parallel
if errorlevel 1 exit /b %errorlevel%
