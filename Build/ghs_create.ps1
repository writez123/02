<#
=====================================================================
 ghs_create.ps1   创建 .gpj 工程
---------------------------------------------------------------------
 功能：
   1) 在 $Root（默认为脚本所在位置，即 Build\）下生成顶层 <Name>.gpj
      （编译选项/宏/链接脚本模板，UTF-8 无 BOM + LF，与现有 gpj 格式一致）
   2) 内置工程树同步：扫描 ASW/BSW/RTE/CPU 源码树，重建 _SubProjects\ 分层 gpj，
      并回填顶层 -I 段与子工程引用段（本脚本自包含，无外部脚本依赖）

   用法（在本脚本所在目录或任意路径均可执行）：
   powershell -File ghs_create.ps1 -Name YJC501-00-03              # 必须指定工程名
   powershell -File ghs_create.ps1 -Name xxx -Force                # 覆盖已存在的同名顶层 gpj
   powershell -File ghs_create.ps1 -Name xxx -Preview              # 只预览同步计划，不写盘
   powershell -File ghs_create.ps1 -Name xxx -Root D:\xxx\Build    # 显式指定工程目录

   说明：
   - 工程名必填（-Name），不填直接报错退出
   - 工程根目录默认为脚本所在位置（Build\），可用 -Root 覆盖
   - 顶层 gpj 是唯一手工模板；-I 段与 _SubProjects 引用由本脚本自动填充
   - 已存在同名顶层 gpj 时默认跳过创建（安全），加 -Force 才覆盖
   - ghs_make.bat 复用本脚本做同步（gpj 已存在时只同步、不重建）
=====================================================================
#>
[CmdletBinding()]
param(
    [string]$Name    = 'YJC501X-BASIC',      # 工程名（必填，不填报错退出）
    [string]$Root    = '',      # 工程根目录（顶层 gpj 所在目录）；默认=脚本所在位置（Build\）
    [switch]$Force,
    [switch]$Preview
)

$ErrorActionPreference = 'Stop'
$NL = "`n"
$enc = New-Object System.Text.UTF8Encoding($false)   # UTF-8 无 BOM

# ---- 工程名必填校验 ----
if (-not $Name) {
    Write-Host "[ERROR] 必须通过 -Name 指定工程名，例如：" -ForegroundColor Red
    Write-Host "        powershell -File ghs_create.ps1 -Name YJC501X-BASIC-00-01"
    exit 1
}

# ---- 工程根目录：默认 = 脚本所在位置（Build\）----
if (-not $Root) {
    $Root = $PSScriptRoot
}
$Root = ([System.IO.Path]::GetFullPath($Root)).TrimEnd('\')
if (-not (Test-Path $Root)) { throw "工程根目录不存在：$Root" }

$topGpjPath = Join-Path $Root "$Name.gpj"

# ---- 1. 生成顶层 gpj 模板 ----
$WasCreated = $false
if ((Test-Path $topGpjPath) -and -not $Force) {
    Write-Host "[SKIP] 顶层工程已存在，不覆盖：$topGpjPath  （如需重建请加 -Force）" -ForegroundColor Yellow
}
else {
    $tpl = @(
        '#!gbuild',
        "macro ProjectName=$Name",
        'primaryTarget=arm_standalone.tgt',
        '#component top_level_project',
        '[Program]',
        "`t:postexec='gsrec -hex386 z_Build_`$ProjectName/bin/`$ProjectName.elf -o z_Build_`$ProjectName/bin/`$ProjectName.hex'",
        "`t-bsp generic",
        "`t-cpu=cortexm7",
        "`t-fsingle",
        "`t-fpu=vfpv5_d16",
        "`t-align8",
        "`t-littleendian",
        "`t-G",
        "`t-Onone",
        "`t--incorrect_pragma_warnings",
        "`t-Wimplicit-int",
        "`t-Wshadow",
        "`t-Wtrigraphs",
        "`t--unsigned_chars",
        "`t--unsigned_fields",
        "`t--no_commons",
        "`t--ghstd=last",
        "`t--no_exceptions",
        "`t--prototype_errors",
        '',
        "`t-keeptempfiles",
        "`t-list",
        '',
        "`t:sourceDir=.",
        "`t-object_dir=z_Build_`$ProjectName/objs",
        "`t-list_dir=z_Build_`$ProjectName/lst",
        "`t:outputDir=z_Build_`$ProjectName/output",
        "`t:binDir=z_Build_`$ProjectName/bin",
        '',
        "`t-DDEBUG",
        "`t-D__TARGET_USE_FPU",
        "`t-DOS_ENABLE_FPU",
        "`t-DENABLE_I_D_CACHE",
        '',
        "`t-preprocess_assembly_files",
        "`t--gnu_asm",
        "`t-nostartfiles",
        "`t-e Reset_Handler",
        "`t-map",
        "`t-Mn",
        "`t-keepmap",
        "`t-delete",
        "`t-dwarf2",
        "`t-paddr_offset=0",
        "`t{optgroup=GhsCommonOptions} -o `$ProjectName.elf",
        '',
        '# Include Folder',
        '',
        '#Subproject',
        "`t-DUART_PRINTF",
        '..\src\CPU\Startup\FC7240_2M.ld'
    )
    [System.IO.File]::WriteAllText($topGpjPath, ($tpl -join $NL) + $NL, $enc)
    Write-Host "[OK] 已生成顶层工程模板：$topGpjPath" -ForegroundColor Green
    $WasCreated = $true
}

# ---- 2. 同步 gpj 工程树（重建 _SubProjects 分层 gpj + 回填顶层 -I 与子工程引用段）----
# 可配置项
[string[]]$SrcDirs      = @('src\ASW','src\BSW','src\RTE','src\CPU','src\CommmonInclude')
[string[]]$SkipDirNames = @('iar','gcc','tasking','hightec','.git','.svn')
[string[]]$SrcExt       = @('.c','.thm','.s','.asm')
# 原工程未参与编译的源文件（目录全扫会误收，导致编译/链接报错）
[string[]]$ExcludeFiles = @(
    'src\BSW\Cdd\Printf\UART.c',  # 孤立模块，全工程无人引用（原 ASW\FCPrintf\UART.c，已归 Cdd\Printf）
    'src\BSW\Memory\EEIf\EEIf.c', # 未纳入编译（编译后会报 FlsConfigSet 未定义）
    'src\CPU\cirq_buffer.c'       # 未纳入编译
)
# 非 .c/.thm/.s 但必须参与编译的条目（如 OS 链接脚本），注入所属子 gpj
[string[]]$ExtraFiles   = @(
    'src\BSW\Config\BSW_Config\FC7240Fxx\Os_Linker.ld'   # 定义 _OS_* 内存保护段符号，缺则链接 unresolved
)

Write-Host ""
Write-Host "===== 步骤 2：同步 gpj 工程树 =====" -ForegroundColor Cyan

$subRoot = Join-Path $Root '_SubProjects'
# 源码树根目录 = Build 的上级目录（ASW/BSW/RTE/CPU 所在位置）
$srcRoot = Split-Path -Parent $Root
if (-not $srcRoot -or -not (Test-Path $srcRoot)) { throw "无法从 $Root 推断源码树根目录（Build 的上一级）" }

# ---------------- 2.1 扫描源码树 ----------------
$script:tree = @{}

function Scan-SrcDir {
    param([string]$Abs, [string]$Rel)
    $files = @(Get-ChildItem $Abs -File -ErrorAction SilentlyContinue |
               Where-Object { $SrcExt -contains $_.Extension } |
               Where-Object { $ExcludeFiles -notcontains "$Rel\$($_.Name)" } |
               Sort-Object Name | ForEach-Object { $_.Name })
    $subs = @()
    foreach ($d in (Get-ChildItem $Abs -Directory -ErrorAction SilentlyContinue | Sort-Object Name)) {
        if ($SkipDirNames -contains $d.Name.ToLower()) { continue }
        $childRel = "$Rel\$($d.Name)"
        Scan-SrcDir -Abs $d.FullName -Rel $childRel
        if ($script:tree[$childRel].HasContent) { $subs += $d.Name }
    }
    $script:tree[$Rel] = @{
        Files      = $files
        Subs       = $subs
        HasContent = ($files.Count -gt 0 -or $subs.Count -gt 0)
    }
}

$entries = @()
foreach ($s in $SrcDirs) {
    $abs = Join-Path $srcRoot $s
    if (-not (Test-Path $abs)) { Write-Warning "源码目录不存在，跳过：$s"; continue }
    Scan-SrcDir -Abs $abs -Rel $s
    if ($script:tree[$s].HasContent) { $entries += $s }
}

# ---------------- 2.2 注入额外条目（.ld 等非源码文件） ----------------
foreach ($ef in $ExtraFiles) {
    $dirRel = Split-Path $ef -Parent
    if (-not $script:tree.ContainsKey($dirRel)) {
        Write-Warning "ExtraFiles 所在目录不在扫描树中，已跳过：$ef"
        continue
    }
    $leaf = Split-Path $ef -Leaf
    $script:tree[$dirRel].Files = @(@($script:tree[$dirRel].Files) + $leaf | Sort-Object -Unique)
    $script:tree[$dirRel].HasContent = $true
}

# ---------------- 2.3 生成单个 gpj 文本 ----------------
function New-GpjText {
    param([string]$Rel)
    $info = $script:tree[$Rel]
    # 到 Build 目录的回退前缀：_SubProjects 一层 + 本目录在 _SubProjects 下的深度
    $pfx   = '..\' * (1 + ($Rel -split '\\').Count)
    $lines = @('#!gbuild', '[Subproject]')
    foreach ($f in $info.Files) { $lines += "$pfx$Rel\$f" }
    $curDir = Split-Path $Rel -Parent
    foreach ($sd in $info.Subs) {
        $childGpj = "$Rel\$sd.gpj"
        $lines += $(if ($curDir) { $childGpj.Substring($curDir.Length + 1) } else { $childGpj })
    }
    return ($lines -join $NL) + $NL
}

# ---------------- 2.4 扫描含 .h 的目录（生成 -I） ----------------
$script:incDirs = New-Object System.Collections.ArrayList

function Scan-IncDir {
    param([string]$Abs, [string]$Rel)
    if (@(Get-ChildItem $Abs -File -Filter *.h -ErrorAction SilentlyContinue).Count -gt 0) {
        [void]$script:incDirs.Add($Rel)
    }
    foreach ($d in (Get-ChildItem $Abs -Directory -ErrorAction SilentlyContinue | Sort-Object Name)) {
        if ($SkipDirNames -contains $d.Name.ToLower()) { continue }
        Scan-IncDir -Abs $d.FullName -Rel "$Rel\$($d.Name)"
    }
}

foreach ($s in $SrcDirs) {
    $abs = Join-Path $srcRoot $s
    if (Test-Path $abs) { Scan-IncDir -Abs $abs -Rel $s }
}
$incList = @($script:incDirs | Sort-Object)

# ---------------- 2.5 改写顶层 gpj ----------------
$topPath = Join-Path $Root "$Name.gpj"
if (-not (Test-Path $topPath)) { throw "未找到顶层 gpj：$topPath" }

$topLines = [System.IO.File]::ReadAllText($topPath) -split $NL
# 剔除旧的 -I 行与旧的 _SubProjects 引用行（其余内容全部原样保留）
$kept = @($topLines | Where-Object { $_ -notmatch '^\s+-I' -and $_ -notmatch '^_SubProjects\\' })

$out = New-Object System.Collections.ArrayList
$done = $false
foreach ($ln in $kept) {
    [void]$out.Add($ln)
    if (-not $done -and $ln -match '^\s*#\s*Include Folder') {
        foreach ($d in $incList) { [void]$out.Add("`t-I../" + ($d -replace '\\','/')) }
        $done = $true
    }
}
if (-not $done) {
    Write-Warning "顶层 gpj 未找到 '# Include Folder' 标记，-I 段追加到末尾"
    foreach ($d in $incList) { [void]$out.Add("`t-I../" + ($d -replace '\\','/')) }
}
while ($out.Count -gt 0 -and $out[$out.Count-1].Trim() -eq '') { $out.RemoveAt($out.Count-1) }
foreach ($e in $entries) { [void]$out.Add("_SubProjects\$e.gpj") }
$topText = ($out -join $NL) + $NL

# ---------------- 2.6 生成变更计划 ----------------
$plan = New-Object System.Collections.ArrayList
foreach ($rel in @($script:tree.Keys | Sort-Object)) {
    if (-not $script:tree[$rel].HasContent) { continue }
    $p   = Join-Path $subRoot "$rel.gpj"
    $new = New-GpjText $rel
    $old = if (Test-Path $p) { [System.IO.File]::ReadAllText($p) } else { $null }
    $act = if ($null -eq $old) { 'NEW' } elseif ($old -ne $new) { 'MOD' } else { 'SAME' }
    [void]$plan.Add(@{ Path = $p; Text = $new; Action = $act })
}
$oldTop = [System.IO.File]::ReadAllText($topPath)
[void]$plan.Add(@{ Path = $topPath; Text = $topText
                   Action = $(if ($oldTop -ne $topText) { 'MOD' } else { 'SAME' }) })

$want  = @($plan | ForEach-Object { [System.IO.Path]::GetFullPath($_.Path) })
$stale = @(Get-ChildItem $subRoot -Recurse -Filter *.gpj -File -ErrorAction SilentlyContinue |
           Where-Object { $want -notcontains [System.IO.Path]::GetFullPath($_.FullName) })

# ---------------- 2.7 输出 / 落盘 ----------------
foreach ($it in $plan) {
    if ($it.Action -eq 'SAME') { continue }
    Write-Host ("  [{0}] {1}" -f $it.Action, $it.Path.Substring($Root.Length + 1))
}
foreach ($f in $stale) { Write-Host ("  [DEL] {0}" -f $f.FullName.Substring($Root.Length + 1)) }

$nNew  = @($plan | Where-Object { $_.Action -eq 'NEW'  }).Count
$nMod  = @($plan | Where-Object { $_.Action -eq 'MOD'  }).Count
$nSame = @($plan | Where-Object { $_.Action -eq 'SAME' }).Count
Write-Host ("  小计：新增 {0}，修改 {1}，不变 {2}，清理 {3}" -f $nNew, $nMod, $nSame, $stale.Count)

if ($Preview) {
    Write-Host ""
    Write-Host "[预览模式] 未写盘。确认无误后去掉 -Preview 执行。" -ForegroundColor Yellow
    return
}

foreach ($it in $plan) {
    if ($it.Action -eq 'SAME') { continue }
    $dir = Split-Path $it.Path -Parent
    if (-not (Test-Path $dir)) { New-Item -ItemType Directory -Force -Path $dir | Out-Null }
    [System.IO.File]::WriteAllText($it.Path, $it.Text, $enc)
}
foreach ($f in $stale) { Remove-Item $f.FullName -Force }

Write-Host ""
Write-Host "[完成] gpj 已同步" -ForegroundColor Green

# 源码目录里残留的 gpj（不在编译链中，建议手工清理）
$stray = @(foreach ($s in $SrcDirs) {
    $abs = Join-Path $srcRoot $s
    if (Test-Path $abs) { Get-ChildItem $abs -Recurse -Filter *.gpj -File -ErrorAction SilentlyContinue }
})
if ($stray.Count -gt 0) {
    Write-Host ""
    Write-Warning "源码目录里发现残留 gpj（已不在编译链中，建议手工删除）："
    $stray | ForEach-Object { Write-Host ("    " + $_.FullName.Substring($srcRoot.Length + 1)) }
}

if (-not $WasCreated) {
    Write-Host "[完成] 工程 $Name 已就绪，编译执行：  ghs_make.bat $Name.gpj" -ForegroundColor Green
}
