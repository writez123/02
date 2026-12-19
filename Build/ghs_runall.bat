@echo off
chcp 936 >nul
rem ============================================================
rem  ghs_runall.bat   一键运行：从创建 gpj 工程到同步并编译
rem
rem  流程：
rem    步骤 1/2  创建 .gpj 工程（ghs_create.ps1：顶层 gpj 已存在则跳过创建，仅同步）
rem    步骤 2/2  同步并编译（ghs_make.bat）
rem
rem  用法：
rem    Build\ghs_runall.bat                    默认工程 YJC501.gpj
rem    Build\ghs_runall.bat YJC502-00-01.gpj   指定工程文件
rem
rem  说明：
rem    - 全量重建：先执行 ghs_clean.bat，再执行本脚本
rem    - 并行任务数：预先 set JOBS=1 可单线程编译
rem ============================================================
setlocal EnableExtensions
set "GPJ=%~1"
if "%GPJ%"=="" set "GPJ=YJC501X-BASIC.gpj"
set "NAME=%~n1"
if "%NAME%"=="" set "NAME=YJC501X-BASIC"

rem 本脚本就在 Build\ 目录中，直接在此目录执行
set "BUILD=%~dp0"
cd /d "%BUILD%"

echo ============================================================
echo  一键运行  Project : %GPJ%
echo ============================================================

echo.
echo [STEP 1/2] 创建 .gpj 工程（顶层 gpj 已存在则跳过创建，仅同步）
if exist "%GPJ%" (
    powershell -NoProfile -ExecutionPolicy Bypass -File "%BUILD%ghs_create.ps1" -Name "%NAME%"
) else (
    powershell -NoProfile -ExecutionPolicy Bypass -File "%BUILD%ghs_create.ps1" -Name "%NAME%" -Force
)
if errorlevel 1 goto :fail

echo.
echo [STEP 2/2] 同步并编译
call "%BUILD%ghs_make.bat" "%GPJ%"
set "RC=%ERRORLEVEL%"
if "%RC%"=="0" echo.
if "%RC%"=="0" echo [ALL DONE] %GPJ% 构建完成
exit /b %RC%

:fail
echo.
echo [FAILED] 中途失败，中止后续步骤
exit /b 1
