@echo off
setlocal
set "VSCMD_SKIP_SENDTELEMETRY=1"
cd /d "%~dp0.."
if not exist "dist" mkdir "dist"
if not exist "build" mkdir "build"
if not exist ".tools\vise.hpp" (
  echo Run scripts\setup.ps1 first.
  exit /b 1
)
for /f "tokens=*" %%i in ('"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath') do set "VSROOT=%%i"
if not defined VSROOT exit /b 1
call "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
set "CXXFLAGS=/nologo /std:c++20 /utf-8 /O2 /W4 /WX /EHsc /MT /I.tools /Fo:build\"
cl %CXXFLAGS% /LD plugin\ViceLink.cpp /link /Brepro /OUT:dist\ViceLink.asi /IMPLIB:build\ViceLink.lib || exit /b 1
cl %CXXFLAGS% tests\Host.cpp /Fe:build\Host.exe || exit /b 1
cl %CXXFLAGS% /TC tests\Protocol.c /Fe:build\Protocol.exe || exit /b 1
set "CSC=%WINDIR%\Microsoft.NET\Framework64\v4.0.30319\csc.exe"
set "FRAMEWORK=%WINDIR%\Microsoft.NET\Framework64\v4.0.30319"
set "WINMD=%WindowsSdkDir%UnionMetadata\%WindowsSDKVersion%Windows.winmd"
if not exist "%WINMD%" (
  echo Windows SDK metadata is required.
  exit /b 1
)
set "WINREF=/r:%FRAMEWORK%\System.Runtime.WindowsRuntime.dll /r:%FRAMEWORK%\System.Runtime.dll /r:%FRAMEWORK%\System.Runtime.InteropServices.WindowsRuntime.dll /r:%FRAMEWORK%\System.Threading.Tasks.dll"
set "CSFLAGS=/nologo /win32icon:pc\ViceLink.ico /resource:pc\ViceLink.ico,ViceLink.ico /platform:x64 /optimize+ /warnaserror+ /codepage:65001 /r:System.Windows.Forms.dll /r:System.Drawing.dll /r:System.Core.dll /r:System.Web.Extensions.dll"
"%CSC%" %CSFLAGS% %WINREF% /r:"%WINMD%" /target:winexe /out:dist\ViceLink.exe pc\*.cs || exit /b 1
"%CSC%" %CSFLAGS% %WINREF% /r:"%WINMD%" /target:exe /main:Tests /out:build\Tests.exe pc\*.cs tests\Tests.cs || exit /b 1
