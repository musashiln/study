# 02 用 GDB 断点调试删除学生

用成绩管理项目的 `remove_by_name` 练习。先预测删除时哪些记录会移动、人数何时变化，再用断点核对。

## 1. 编译调试版并启动 GDB

在 PowerShell 中运行：

```powershell
Set-Location 'D:/Code/study/c/17-综合项目'
gcc -std=c17 -g -O0 score_manage.c score.c -o score_debug.exe
gdb .\score_debug.exe
```

`-g` 生成调试信息，让 GDB 能显示源码行和变量名。`-O0` 关闭优化，方便按源码单步执行。把两个 `.c` 文件一起交给 GCC，才能链接出完整的程序。

## 2. 打断点并复现

看到 `(gdb)` 提示符后，输入：

```text
break score.c:15
run
```

第 15 行是 `remove_by_name` 中左移记录的 `for` 循环。如果源码行号变了，可以用 `break remove_by_name` 停在函数入口，再用 `next` 走到循环。

以空成绩表开始，用菜单选项 `2` 依次录入 `Alice 85`、`Bob 92`、`Carol 78`，再选 `5` 删除 `Bob`。程序停在断点后会重新显示 `(gdb)`。

## 3. 单步核对

```text
print index
print *count
print students[1]
print students[2]
```

- 刚停在循环时，`index` 应是 `1`，`*count` 应是 `3`。`count` 存的是人数变量的地址，`*count` 读取实际人数。
- 用 `next` 逐行走到 `(*count)--;`，再执行 `print students[1]`。此时下标 `1` 已经是 `Carol 78`，人数仍是 `3`。**GDB 显示的当前语句还没执行。**
- 再执行一次 `next`，用 `print *count` 确认人数变成 `2`。`print students[2]` 仍能看到原来的 `Carol 78`。删除通过左移和缩短有效长度完成，查看名单时只读取下标 `0` 和 `1`。

## 4. 继续或退出

`continue` 让程序继续运行。`quit` 退出 GDB，程序仍在运行时按提示确认。只做这次练习时，可以在断点处用 `quit` 结束，避免菜单选项 `6` 把练习数据写进项目的 `score.txt`。
