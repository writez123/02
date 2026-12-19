@echo off
chcp 936 >nul
rem ============================================================
rem  ghs_clean.bat   清除上次构建输出（自包含，无外部脚本依赖）
rem
rem  用法：
rem    Build\ghs_clean.bat                自动使用 Build 下唯一的 .gpj（多个则报错）
rem    Build\ghs_clean.bat YJC501.gpj     显式指定工程文件
rem
rem  说明：清除后重新编译执行 ghs_make.bat
rem ============================================================
setlocal EnableExtensions
set "GHS_COMP=C:\ghs\comp_202314"
set "GPJ=%~1"
if not "%GPJ%"=="" goto :gpj_ok
rem 未指定工程文件：自动使用 Build 下唯一的 .gpj（多个则报错）
set /a GPJ_COUNT=0
for %%f in ("%~dp0*.gpj") do (
    set /a GPJ_COUNT+=1
    set "GPJ=%%~nxf"
)
if %GPJ_COUNT% gtr 1 (
    echo [ERROR] Build 目录下存在 %GPJ_COUNT% 个 .gpj 工程文件，请明确指定其中一个：
    for %%f in ("%~dp0*.gpj") do echo           %%~nxf
    exit /b 1
)
if %GPJ_COUNT% equ 0 (
    echo [ERROR] Build 目录下未找到 .gpj 工程文件，请先用 ghs_create.ps1 创建
    exit /b 1
)
:gpj_ok
set "BUILD=%~dp0"
set "LOG=%BUILD%ghs_last.log"
cd /d "%BUILD%"

if not exist "%GHS_COMP%\gbuild.exe" goto :no_tool
if not exist "%GPJ%" goto :no_proj

echo ============================================================
echo  Project : %GPJ%
echo  Tool    : %GHS_COMP%\gbuild.exe
echo  Action  : clean
echo ============================================================
echo [INFO] cleaning, please wait ...

"%GHS_COMP%\gbuild.exe" -clean -top "%GPJ%" > "%LOG%" 2>&1
set "RC=%ERRORLEVEL%"
rem gbuild 输出为 CR-only 行结尾，用 Get-Content 拆行回显
powershell -NoProfile -Command "$f='%LOG%'; [Console]::OutputEncoding=[System.Text.Encoding]::GetEncoding(936); Get-Content -LiteralPath $f -Encoding Default | ForEach-Object { Write-Host $_ }"
if "%RC%"=="0" echo [OK] cleaned
if not "%RC%"=="0" echo [FAILED] clean failed, full log: %LOG%
exit /b %RC%

:no_tool
echo [ERROR] gbuild.exe not found: %GHS_COMP%\gbuild.exe
exit /b 1

:no_proj
echo [ERROR] project file not found: %CD%\%GPJ%
exit /b 1