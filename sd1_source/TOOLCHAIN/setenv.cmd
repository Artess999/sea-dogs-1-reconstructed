@echo off
rem ---------------------------------------------------------------------------
rem  Sea Dogs 1 build environment.
rem
rem  Toolchain: Visual C++ 6.0 SP3 command line (zach2good/vc6-sp3-toolchain)
rem    C2.DLL  12.00.8447  - back end, writes @comp.id; LINK copies it into the
rem                         Rich header, and this is what the reference carries.
rem    C1/C1XX 12.00.8472  - CL itself stays 12.00.8168; SP3 ships no CL.EXE.
rem    LINK    6.00.8447
rem    VC98\LIB  RTM       - no service pack rebuilt the CRT.
rem
rem  Three targets are exceptions and need the RTM back end, because their
rem  module objects carry 0x0b/8168 and not 0x0b/8447: ENGINE, NAVIGATOR,
rem  RANSACK.  Build those with  set SD1_TC=rtm  before invoking build.ps1.
rem
rem  Usage (from cmd.exe):  call TOOLCHAIN\setenv.cmd
rem ---------------------------------------------------------------------------
set "TC=%~dp0"
if /i "%SD1_TC%"=="rtm" goto rtm
set "PATH=%TC%vc6-sp3\VC98\BIN;%TC%vc6-sp3\Common\MSDev98\Bin;%PATH%"
echo [SD1] toolchain: SP3 12.00.8447, C1/C1XX 12.00.8472
goto done

:rtm
set "PATH=%TC%VC98\BIN_RTM;%TC%vc6-sp3\VC98\BIN;%TC%vc6-sp3\Common\MSDev98\Bin;%PATH%"
echo [SD1] toolchain: RTM 12.00.8168

:done
set "INCLUDE=%TC%DX81SDK\include;%TC%vc6-sp3\VC98\INCLUDE"
set "LIB=%TC%DX81SDK\lib;%TC%VC98\LIB"
echo   INCLUDE  = %INCLUDE%
echo   LIB      = %LIB%
