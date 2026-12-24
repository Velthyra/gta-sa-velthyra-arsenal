@echo off
setlocal
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath`) do set VS=%%i
call "%VS%\VC\Auxiliary\Build\vcvarsamd64_x86.bat" >nul 2>nul
cd /d "%~dp0"
if not exist build mkdir build
cl /nologo /O2 /W4 /WX /EHsc /std:c++17 /MT /LD /Fobuild\ src\main.cpp src\savefile.cpp /Fe:build\VelthyraArsenal.asi /link /SAFESEH:NO /Brepro lib\engine.lib kernel32.lib || exit /b 1
copy /y VelthyraArsenal.ini build >nul
