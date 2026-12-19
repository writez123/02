# Build 目录说明（GHS 工程）

本目录是 GHS（Green Hills）工程的构建目录，**所有构建操作均可用命令行完成，无需 GHS IDE**。

## 一、目录内容

| 文件 | 类型 | 说明 |
|---|---|---|
| `ghs_create.ps1`   | PowerShell | **创建 .gpj 工程**：生成顶层 gpj 模板 + 内置工程树同步（重建 `_SubProjects\`、回填 `-I` 与子工程引用） |
| `ghs_make.bat`     | 批处理     | **同步并编译**：先同步 gpj 工程树，再调 `gbuild.exe` 增量编译 |
| `ghs_clean.bat`    | 批处理     | **清除**：调 `gbuild -clean` 删除上次构建输出 |
| `ghs_runall.bat`   | 批处理     | **一键运行**：创建工程 → 同步 → 编译（任一步失败即中止） |
| `*.gpj`            | 工程文件   | 顶层工程（如 `YJC501.gpj`）；`_SubProjects\` 下的分层 gpj 由脚本生成，可随时重建 |
| `z_Build_<工程名>\` | 输出目录   | 编译产物：`bin\`（elf/hex）、`objs`、`lst`、`output` 等 |
| `ghs_last.log`     | 日志       | 最近一次 gbuild 的完整输出（UTF-8，失败时排查用） |

依赖：编译器安装在 `C:\ghs\comp_202314`（脚本内 `GHS_COMP` 变量）。

## 二、常用命令

```bat
:: 1. 创建新工程（工程名必填，会在当前目录生成 <名称>.gpj 并同步工程树）
powershell -File ghs_create.ps1 -Name YJC501-00-03

:: 2. 同步 + 增量编译（自动使用本目录下唯一的 .gpj）
ghs_make.bat

:: 3. 指定工程文件
ghs_make.bat YJC501-00-03.gpj
ghs_clean.bat YJC501-00-03.gpj

:: 4. 清除构建输出
ghs_clean.bat

:: 5. 一键：创建工程 → 同步 → 编译
ghs_runall.bat
```

工程文件选择规则（`ghs_make` / `ghs_clean`）：

- 带参数：使用指定 `.gpj`
- 不带参数：本目录下**恰好一个** `.gpj` 时自动使用；**多个则报错**并列出，需显式指定；**没有则报错**（提示先用 `ghs_create.ps1` 创建）

其他选项：

- `set JOBS=1` 后再运行 `ghs_make.bat`：单线程编译（默认 8）
- 全量重建：`ghs_clean.bat` → `ghs_make.bat`

## 三、`ghs_create.ps1` 参数

| 参数 | 说明 |
|---|---|
| `-Name <工程名>` | **必填**，不填报错退出。生成 `<工程名>.gpj` |
| `-Root <目录>`   | 工程目录，默认 = 脚本所在位置（本 `Build\`） |
| `-Force`         | 覆盖已存在的同名顶层 gpj |
| `-Preview`       | 只打印同步计划，不写盘 |

工作流程：① 生成顶层 gpj 模板（编译选项、宏、`Reset_Handler` 入口、链接脚本、hex 转换）→ ② 扫描 `..\ASW / BSW / RTE / CPU` 源码树，重建 `_SubProjects\` 分层 gpj → ③ 回填顶层 gpj 的 `-I` 段与 `_SubProjects\*.gpj` 引用。

同步规则要点：

- 源码扩展名：`.c / .thm / .s / .asm`；跳过 `iar/gcc/tasking/hightec/.git/.svn`
- 排除不参与编译的文件：`ASW\FCPrintf\UART.c`、`BSW\Memory\EEIf\EEIf.c`、`CPU\cirq_buffer.c`
- 额外注入：`BSW\Config\BSW_Config\FC7240Fxx\Os_Linker.ld`（OS 内存保护段符号）
- 顶层 gpj 除 `-I` 段和子工程引用段外，其余内容原样保留（可放心手工改编译选项/宏）

## 四、典型场景

| 场景 | 操作 |
|---|---|
| 新增/删除源文件、调整目录结构 | `ghs_make.bat`（自动同步后再编译） |
| 修改编译选项、宏、链接脚本 | `ghs_make.bat` |
| 想先看工程树会怎么变 | `powershell -File ghs_create.ps1 -Name <工程名> -Preview` |
| 全新工程 | `ghs_create.ps1 -Name xxx` → `ghs_make.bat` |
| 编译结果异常、怀疑中间产物 | `ghs_clean.bat` → `ghs_make.bat` |

## 五、注意事项

- **编码**：`.ps1` 为 UTF-8 with BOM，`.bat` 为 GBK + CRLF。请勿用记事本随意另存，建议 VS Code 修改
- **工程名/版本号**：顶层 gpj 第 2 行 `macro ProjectName=xxx`，输出目录与产物名（`z_Build_xxx\bin\xxx.elf|hex`）全部跟随它，改一处即全局生效
- `_SubProjects\` 是可再生产物，删掉后跑一次同步即可恢复
- 修改顶层 gpj 的 `-I` 或子工程引用段无意义——每次同步会按源码树重写这两段
