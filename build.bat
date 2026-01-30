@echo off
setlocal

if "%1"=="clean" goto clean
if "%1"=="help" goto help

if not exist build mkdir build
if not exist bin mkdir bin

where gcc >nul 2>&1
if %errorlevel%==0 (
    echo Building with GCC...
    gcc -Wall -Wextra -O2 -I common -c common/argparse.c -o build/argparse.o
    gcc -Wall -Wextra -O2 -I common -c common/common.c -o build/common.o
    gcc -Wall -Wextra -O2 -I common -c cmds/ls/ls.c -o build/ls.o
    gcc -o bin/ls.exe build/ls.o build/argparse.o build/common.o
    echo Build complete: bin\ls.exe
    goto end
)

where cl >nul 2>&1
if %errorlevel%==0 (
    echo Building with MSVC...
    cl /nologo /O2 /W3 /I common /c common/argparse.c /Fobuild/argparse.obj
    cl /nologo /O2 /W3 /I common /c common/common.c /Fobuild/common.obj
    cl /nologo /O2 /W3 /I common /c cmds/ls/ls.c /Fobuild/ls.obj
    cl /nologo /Febin/ls.exe build/ls.obj build/argparse.obj build/common.obj
    echo Build complete: bin\ls.exe
    goto end
)

echo Error: No C compiler found.
echo Please install one of the following:
echo   - MinGW-w64 (gcc)
echo   - Visual Studio Build Tools (cl)
goto end

:clean
if exist build rmdir /s /q build
if exist bin rmdir /s /q bin
echo Cleaned.
goto end

:help
echo Usage: build.bat [clean^|help]
echo   build.bat       - Build the project
echo   build.bat clean - Remove build artifacts
echo   build.bat help  - Show this help
goto end

:end
endlocal
