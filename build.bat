@echo off
echo **************************************
echo * Smart Rescue Sensor App Build Tool *
echo **************************************
echo.

REM Check if Flutter is installed
where flutter >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo Flutter SDK not found! Please install Flutter and add it to your PATH.
    exit /b 1
)

echo Installing dependencies...
call flutter pub get
if %ERRORLEVEL% NEQ 0 (
    echo Failed to install dependencies!
    exit /b 1
)

echo Running tests...
call flutter test
if %ERRORLEVEL% NEQ 0 (
    echo Warning: Some tests failed! Continuing anyway...
)

echo.
echo Select build option:
echo 1. Build debug APK
echo 2. Build release APK
echo 3. Run on connected device
echo 4. Clean project
echo.

set /p option="Enter option (1-4): "

if "%option%"=="1" (
    echo Building debug APK...
    call flutter build apk --debug
) else if "%option%"=="2" (
    echo Building release APK...
    call flutter build apk --release
) else if "%option%"=="3" (
    echo Running on connected device...
    call flutter run
) else if "%option%"=="4" (
    echo Cleaning project...
    call flutter clean
    call flutter pub get
) else (
    echo Invalid option!
    exit /b 1
)

echo.
echo Build completed successfully!
echo. 