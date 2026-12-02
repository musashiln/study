# 04 用 VS Code 调试多文件项目

继续用成绩管理项目里的「删除 Bob」练习设断点、单步执行和查看变量。命令行做法见 [02 用 GDB 断点调试删除学生](02-GDB断点调试删除学生.md)。

## 1. 编译调试版

工作区已配置自动编译：在 VS Code 的「运行和调试」选「调试成绩管理」，按 **Ctrl+F5** 编译后直接运行，或按 **F5** 编译后调试。下面的命令可用来复现构建过程。

用 VS Code 打开 `D:/Code/study/c`，确认安装了 Microsoft 的 C/C++ 扩展。在 PowerShell 终端中运行：

```powershell
New-Item -ItemType Directory -Force -Path 'D:/Code/study/c/.build/score-debug' | Out-Null
Set-Location -LiteralPath 'D:/Code/study/c/17-综合项目'
gcc -std=c17 -g -O0 -finput-charset=UTF-8 -fexec-charset=GBK score_manage.c score.c -o 'D:/Code/study/c/.build/score-debug/score_debug.exe'
```

`-g` 生成调试信息，`-O0` 关闭优化，方便按源码单步。两个 `.c` 文件要一起编译和链接。

## 2. 添加调试配置

打开 `D:/Code/study/c/.vscode/launch.json`。在 `configurations` 数组中保留原配置，用逗号隔开，再添加这个对象：

```json
{
  "name": "调试成绩管理",
  "type": "cppdbg",
  "request": "launch",
  "program": "${workspaceFolder}/.build/score-debug/score_debug.exe",
  "cwd": "${workspaceFolder}/.build/score-debug",
  "preLaunchTask": "编译成绩管理",
  "MIMode": "gdb",
  "miDebuggerPath": "D:/Develop/tools/Compiler/c/mingw64/bin/gdb.exe",
  "externalConsole": true
}
```

`preLaunchTask` 对应 `.vscode/tasks.json` 里名为「编译成绩管理」的任务，启动前先用 GCC 编译两个源文件。`program` 指向生成的程序。原来的 `Debug active file` 只编译当前文件，可能因为少链接一个 `.c` 文件而报错。`cwd` 决定程序从哪里读写 `./score.txt`。菜单输入在弹出的控制台中完成。

## 3. 用断点观察删除过程

1. 打开 `D:/Code/study/c/17-综合项目/score.c`，在 `remove_by_name` 中负责左移记录的 `for` 循环旁点出红色断点（当前第 15 行）。
2. 在「运行和调试」中选择「调试成绩管理」，按 **F5**。如果调试目录里没有 `score.txt`，程序会从空表开始。用菜单 `2` 依次录入 `Alice 85`、`Bob 92`、`Carol 78`，再选 `5` 删除 `Bob`。
3. 程序暂停后，在「监视」中添加 `index`、`*count`、`students[1]` 和 `students[2]`。按 **F10** 单步（对应 GDB 的 `next`）。

| 停在哪里 | 应看到什么 |
| --- | --- |
| 刚到左移循环 | `index` 是 `1`，`*count` 是 `3` |
| 黄色高亮停在 `(*count)--;` | 下标 `1` 已是 Carol；这行还没执行，`*count` 仍是 `3` |
| 再按一次 F10 | `*count` 变成 `2`；下标 `2` 仍存着 Carol，但查看名单只读下标 `0` 和 `1` |

如果接着新增 David，他会写入下标 `2`，人数变回 `3`。按 **F5** 继续运行；只做练习时，可以按 **Shift+F5** 停止调试，避免通过菜单 `6` 保存练习数据。

## 4. 排错：GDB 无法进入中文目录

**现象：** 按 F5 后弹出 `Unable to start debugging`。报错里的命令是 `-environment-cd`，路径含有 `17-综合项目`，末尾是 `No such file or directory`。

**定位：** `-environment-cd` 是 GDB 切换到 `cwd` 的命令。用 PowerShell 的 `Test-Path -LiteralPath 'D:/Code/study/c/17-综合项目'` 确认目录存在后，用本机的 MinGW GDB 复现：同一个路径，用 UTF-8 传入会失败，用 GBK 传入则成功。错误发生在程序启动前。GCC 的 `-fexec-charset=GBK` 影响程序里的字符串，不能改变 GDB 接收路径的编码。

**解决：** 按第 1 节重新编译，把 `score_debug.exe` 输出到不含中文的 `.build/score-debug`；再按第 2 节同时更新 `program`（可执行文件）和 `cwd`（运行目录）。如果工作区的上级路径也含中文，这两项就要用不含中文的绝对路径。源码不用搬，断点仍打在原来的 `score.c` 上。

**留意成绩文件：** `./score.txt` 跟着 `cwd` 走。现在调试时读写的是 `.build/score-debug` 里的文件，原项目目录里的成绩文件不会被覆盖。

## 5. 用 `--test` 只运行测试

**PowerShell：** 修改源码后，先在 VS Code 的“终端 → 运行任务”中选择“编译成绩管理”，然后执行：

```powershell
cd 'D:/Code/study/c/.build/score-debug'
.\score_debug.exe --test
```

`--test` 是传给程序的参数：此时 `argc == 2`，`argv[1]` 是 `"--test"`。程序运行六组测试后退出，不显示菜单。想使用菜单，在同一目录运行 `.\score_debug.exe` 即可。

如果终端在工作区根目录，也可以运行 `.\.build\score-debug\score_debug.exe --test`。这种写法不会切换工作目录，测试文件 `test.txt` 会写到工作区根目录；先 `cd` 的写法则与 F5 使用相同的工作目录。

**VS Code：** 在 `.vscode/launch.json` 的 `configurations` 数组中复制整项“调试成绩管理”，两项之间用逗号隔开。把副本的 `name` 改为 `调试成绩管理测试`，并在 `name` 下一行添加 `"args": ["--test"],`。保留原有的 `program`、`cwd`、`preLaunchTask` 和 GDB 设置。

在“运行和调试”下拉框中选“调试成绩管理测试”：按 **F5** 可以打断点跑测试，按 **Ctrl+F5** 直接跑测试。要打开成绩菜单，选回“调试成绩管理”。
