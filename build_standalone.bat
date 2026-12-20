@echo off
rem Builds DeadCityStandalone.asi — the SAME dead city WITHOUT Kerosene. Same source (src\deadcity.cpp),
rem compiled with /DDC_STANDALONE: instead of the Kerosene addon page it registers two script fibers
rem (the main one runs the simulation and draws an F5 menu, the worker one runs the spawn jobs) and a
rem keyboard handler, and it keeps your settings in DeadCity.ini next to the DLL. Drop it in the mods
rem folder next to ViceHook.dll and press F5 in game. build.bat builds the Kerosene addon (DeadCity.asi)
rem — keep both. It uses the ViceHook SDK vendored in .\sdk\vicehook; set VICEHOOK_SDK to use another.
setlocal
cd /d "%~dp0"
echo %CMDCMDLINE% | findstr /I /C:"/c " >nul && set "PAUSE_AT_END=1"
rem The compiler: from an x64 Native Tools prompt, or found with vswhere like Kerosene's own build.bat.
where cl >nul 2>&1 && goto have_cl
set "VCVARS="
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto no_vswhere
rem Delayed expansion (!VSWHERE!) keeps the "Program Files (x86)" path from breaking the command line.
setlocal EnableDelayedExpansion
for /f "usebackq delims=" %%I in (`""!VSWHERE!" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath"`) do if exist "%%I\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%%I\VC\Auxiliary\Build\vcvars64.bat"
endlocal & set "VCVARS=%VCVARS%"
:no_vswhere
if not defined VCVARS (echo Visual Studio's C++ compiler was not found: install "Desktop development with C++", or run this from an x64 Native Tools prompt. & goto fail)
call "%VCVARS%" >nul
where cl >nul 2>&1 || (echo cl.exe is still not available. & goto fail)
:have_cl

if "%VICEHOOK_SDK%"=="" set "VICEHOOK_SDK=%~dp0sdk\vicehook"
if not exist "%VICEHOOK_SDK%\inc\natives.h" (echo Can't find %VICEHOOK_SDK%\inc\natives.h & goto fail)
rem ViceHook.lib: the SDK's own if it has one, otherwise made here from its export list.
set "VHLIBDIR="
if exist "%VICEHOOK_SDK%\ViceHook.lib" set "VHLIBDIR=%VICEHOOK_SDK%"
if exist "%VICEHOOK_SDK%\lib\ViceHook.lib" set "VHLIBDIR=%VICEHOOK_SDK%\lib"
if defined VHLIBDIR goto have_lib
lib /nologo /machine:x64 /def:"%VICEHOOK_SDK%\ViceHook.def" /out:ViceHook.lib >nul || goto fail
set "VHLIBDIR=%CD%"
:have_lib
cl /nologo /std:c++17 /O2 /EHsc /MT /LD /utf-8 /D_CRT_SECURE_NO_WARNINGS /DDC_STANDALONE /Iinclude /I"%VICEHOOK_SDK%\inc" src\deadcity.cpp /Fe:DeadCityStandalone.asi /link /NOLOGO /LIBPATH:"%VHLIBDIR%" ViceHook.lib user32.lib
if errorlevel 1 goto fail
del src\deadcity.obj deadcity.obj DeadCityStandalone.exp DeadCityStandalone.lib ViceHook.lib ViceHook.exp 2>nul
echo Built DeadCityStandalone.asi
goto done
:fail
echo Build stopped.
set "FAILED=1"
:done
if defined PAUSE_AT_END pause
if defined FAILED exit /b 1
exit /b 0