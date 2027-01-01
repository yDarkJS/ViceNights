@echo off
setlocal
cd /d "%~dp0"
if /i "%VSCMD_ARG_TGT_ARCH%"=="x64" goto compile
set "finder=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%finder%" goto missing
for /f "usebackq tokens=*" %%d in (`"%finder%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "vs=%%d"
if not defined vs goto missing
call "%vs%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
:compile
if not exist build mkdir build
pushd build
set "flags=/nologo /utf-8 /std:c++20 /MT /O2 /EHa /I..\src /I..\sdk"
lib /nologo /machine:x64 /def:..\src\VN.def /out:VN.lib || exit /b 2
cl %flags% /LD ..\src\ViceNights.cpp VN.lib /Fe:ViceNights.asi /link /Brepro || exit /b 3
if /i not "%~1"=="test" goto done
if not exist art mkdir art
copy /y ..\art\banner.png art\banner.png >nul
for %%t in (nightlife_test class_test privacy_test parking_test boardtest crowd_test ride_test cartest invtest motion_test notice_test pad_test pay_test reltest menu_test) do (
    cl %flags% ..\tests\%%t.cpp gdiplus.lib ole32.lib /Fe:%%t.exe || exit /b 4
    %%t.exe || exit /b 5
)
:done
popd
echo Output: build\ViceNights.asi
exit /b 0
:missing
echo Install Visual Studio Build Tools with Desktop development with C++ and Windows SDK.
exit /b 1
