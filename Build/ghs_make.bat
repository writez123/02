@echo off
chcp 936 >nul
rem ============================================================
rem  ghs_make.bat   同步 gpj 工程树并编译（自包含，无外部脚本依赖）
rem
rem  用法：
rem    Build\ghs_make.bat                自动使用 Build 下唯一的 .gpj（多个则报错）
rem    Build\ghs_make.bat YJC501.gpj     显式指定工程文件
rem
rem  说明：
rem    - 同步阶段复用 ghs_create.ps1（顶层 gpj 已存在时只同步不重建）
rem    - 全量重建：先执行 ghs_clean.bat，再执行本脚本
rem    - 并行任务数：预先 set JOBS=1 可单线程编译
rem    - 编译输出保存为 Build\ghs_last.log
rem ============================================================
setlocal EnableExtensions
set "GHS_COMP=C:\ghs\comp_202314"
if not defined JOBS set "JOBS=8"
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
for %%A in ("%GPJ%") do set "NAME=%%~nA"
set "BUILD=%~dp0"
set "LOG=%BUILD%ghs_last.log"
cd /d "%BUILD%"

if not exist "%GHS_COMP%\gbuild.exe" goto :no_tool
if not exist "%GPJ%" goto :no_proj

echo ============================================================
echo  Project : %GPJ%
echo  Tool    : %GHS_COMP%\gbuild.exe
echo  Jobs    : %JOBS%
echo ============================================================

echo [STEP 1/2] 同步 gpj 工程树
powershell -NoProfile -ExecutionPolicy Bypass -File "%BUILD%ghs_create.ps1" -Name "%NAME%"
if errorlevel 1 goto :fail

echo.
echo [STEP 2/2] 编译 %GPJ%
"%GHS_COMP%\gbuild.exe" -top "%GPJ%" -parallel=%JOBS% > "%LOG%" 2>&1
set "RC=%ERRORLEVEL%"
rem gbuild 输出为 CR-only 行结尾，用 Get-Content 拆行回显并统计
powershell -NoProfile -Command "$f='%LOG%'; [Console]::OutputEncoding=[System.Text.Encoding]::GetEncoding(936); $L=Get-Content -LiteralPath $f -Encoding Default; $L | ForEach-Object { Write-Host $_ }; $c=@($L | Where-Object { $_ -match 'Compiling \S+ because' }).Count; $a=@($L | Where-Object { $_ -match 'Assembling \S+' }).Count; $w=@($L | Where-Object { $_ -match 'warning #' }).Count; Write-Host ''; Write-Host ('     compiled: ' + $c + '  assembled: ' + $a + '  warnings: ' + $w)"
if "%RC%"=="0" echo [OK] finished
if not "%RC%"=="0" echo [FAILED] build failed, full log: %LOG%
exit /b %RC%

:fail
echo [FAILED] 同步失败，中止编译
exit /b 1

:no_tool
echo [ERROR] gbuild.exe not found: %GHS_COMP%\gbuild.exe
exit /b 1

:no_proj
echo [ERROR] project file not found: %CD%\%GPJ%
exit /b 1