# 嵌入式 Linux 2027 春招系统复习本（高频必背 + 易错问答）

> **使用说明**：本文件专门沉淀你在实战中问过的问题、踩过的真坑、以及每晚面试复盘的高频必背题。建议**每天早起或睡前花 5 分钟过一遍**，每学完一天持续往后追加。

---

## 一、Day 1 高频面试必背 5 题（春招真题级）

### Q1：`my_memcpy` 为什么 `src` 加 `const`？为什么必须强转成 `unsigned char *`？
- **函数原型**：`void *my_memcpy(void *dest, const void *src, size_t n)`
- **必背 3 点**：
  1. **为什么 `src` 加 `const`**：承诺函数内**只读不修改**源内存，防止误写；同时允许调用方安全传入 `const char *` 常量字符串而不触发类型警告。
  2. **为什么强转 `unsigned char *`**：`void *` 是无类型通用指针，只存首地址、没有步长信息，不能直接做 `dest[i]` 或 `dest++` 运算；转成 `unsigned char *` 是告诉编译器**按 1 字节步进**，且 `unsigned char` 无符号，避免不同平台默认 `char` 符号位差异。
  3. **为什么返回原始 `dest`**：方便链式调用（如 `printf("%s", (char *)my_memcpy(dst, src, n))`），注意不能返回自增移动后的工作指针。

---

### Q2：内存重叠经典坑（`memcpy` vs `memmove`）
- **考题场景**：`char buf[20] = "abcdefg";` 调用 `my_memcpy(buf + 2, buf, 5);`
- **为什么会出错**：
  - 从前往后拷时，第 1 步把 `buf[0]('a')` 写到 `buf[2]`，**把原本的 `'c'` 提前覆盖踩烂了**；
  - 后面读 `buf[2]` 准备写到 `buf[4]` 时，读出来的已经是刚写的 `'a'`，最终结果变成 **`ababafg`**（正确应为 `ababcde`）。
- **`memmove` 必背破局口诀**：
  - 当 **`d > s && d < s + n`**（目标起始地址落在源区域内部，向右重叠）时，**改从后往前倒着拷贝**（下标 `i` 从 `n - 1` 递减到 `0`，先把尾巴安全搬走）；
  - 其他情况正常从前往后拷贝。

---

### Q3：GCC 编译四阶段 & 头文件查找路径 & `undefined reference`
- **GCC 编译四阶段（顺序 + 选项 + 产物必须张口就来）**：
  1. **预处理（Preprocessing）**：`gcc -E main.c -o main.i` —— 展开 `#include` 头文件、替换 `#define` 宏、去掉注释；
  2. **编译（Compilation）**：`gcc -S main.i -o main.s` —— 语法/语义检查，把 C 代码翻译成汇编代码；
  3. **汇编（Assembly）**：`gcc -c main.s -o main.o` —— 把汇编翻译成二进制机器码目标文件（`.o`）；
  4. **链接（Linking）**：`gcc main.o calc.o -o calc_app` —— 把多个 `.o` 和系统库（如 `libc`）拼装，解析跨文件函数地址，生成可执行文件。
- **`#include <...>` vs `"..."` 查找区别**：
  - **`<stdio.h>`**：直接去**系统标准头文件目录**（如 `/usr/include`）查找；
  - **`"calc.h"`**：**优先在当前源代码目录**查找，找不到再去系统目录查找。
- **高频报错 `undefined reference to 'xxx'`**：
  - 发生在第 4 步 **链接阶段**（不是编译阶段！）；
  - 常见原因：忘了把实现该函数的 `.o` 文件一起链接，或忘了加第三方库链接参数（如 `-lpthread`、`-lsqlite3`、`-lmodbus`）。

---

### Q4：`Makefile` 是什么、在工程里有什么用？增量编译原理与必背符号
- **`Makefile` 是什么 & 工程里的 3 大核心作用（必背大白话）**：
  - **本质**：它是给 `make` 构建工具看的**“自动化编译施工图纸”**（纯文本配置文件，工作时直接套模板改文件名和库名，不需死记硬背从零默写）。
  - **作用 ① 一键自动化构建**：真实嵌入式工程动辄几十个 `.c` 文件和一堆编译参数（如 `-Wall -lpthread -lsqlite3 -lmodbus`），写进 `Makefile` 后只需敲两个词 **`make`** 就能全自动编译链接，不用每次手敲几十个字母的长命令。
  - **作用 ② 增量编译省时间**：改了其中 1 个 `.c` 文件，它只重编改动的那 1 个，其余几十个未改动的文件直接复用现成 `.o`，大工程编译从几分钟缩短到 1 秒。
  - **作用 ③ 一键切换交叉编译平台**：把顶部的编译器变量 `CC = gcc` 改成 `CC = aarch64-linux-gnu-gcc`，整套电脑端代码立刻切换成香橙派 ARM 板卡可执行程序。
- **为什么连敲两次 `make`，第二次提示“无需做任何事”？**
  - **4 字核心：比时间戳**。`make` 比较**目标文件**（如 `main.o`）和**依赖文件**（如 `main.c`、`calc.h`）的最后修改时间（`mtime`）；只有当任意依赖比目标更新、或目标不存在时，才重新执行编译命令。
- **为什么只改了 `calc.h` 也会自动重编？**
  - 因为规则里写了 `%.o: %.c calc.h`，把 `calc.h` 显式写进了依赖列表。
- **必背 4 个高频写法**：
  - `$@`：代表冒号左边的**目标文件**（如 `main.o`）；
  - `$<`：代表冒号右边**第 1 个依赖文件**（如 `main.c`）；
  - `.PHONY: all clean`：声明伪目标（命令动作而非磁盘文件，防止目录里有同名文件 `clean` 导致失效）；
  - **铁律**：每条命令前必须是真实的 **`Tab` 键**，用空格会报 `missing separator`。

---

### Q5：`-g` 编译选项的作用 & 现场半夜偶发崩溃如何事后排错？
- **为什么 GDB 调试前编译必须加 `-g`？**
  - 不加 `-g` 的程序只剩机器指令和内存地址；加 `-g` 后 GCC 会写入 **DWARF 调试符号表**（机器码地址 ↔ 源码文件名、行号、变量名的对照表），GDB 才能定位具体行号和打印变量。
- **嵌入式设备半夜无人值守偶发段错误，怎么事后还原现场？（必背加分题！）**
  - 用 Linux 的 **`Core Dump`（核心转储）** 机制：
    1. 运行前开启转储：**`ulimit -c unlimited`**（`ulimit` 是用户资源限制，`-c` 控制 `core` 转储文件大小上限——Linux 默认是 `0` 不生成，设为 `unlimited` 即不限大小允许落盘；若 Ubuntu 默认被 `apport` 拦截不在当前目录生成，执行一次 `echo core | sudo tee /proc/sys/kernel/core_pattern` 即可）；
    2. 程序崩溃瞬间，内核自动将当时的内存镜像、寄存器和调用栈保存为 `core` 文件；
    3. 事后执行 **`gdb ./程序名 core`**，输入 **`bt`** 即可 100% 还原崩溃当晚死在哪一行、调用链是什么。

---

## 一（续）、Day 2 高频面试必背 5 题（堆栈内存 + 指针传参 + Valgrind）

### Q6：栈（Stack） vs 堆（Heap）三大核心区别 & 为什么绝对不能 `return` 局部变量地址？
- **三大区别（必背）**：
  1. **生命周期（管理方式）**：**栈**存放函数局部变量，进函数自动分配，**函数一 `return` 栈帧当场自动销毁**；**堆**由程序员手动 `malloc` 申请、手动 `free` 释放，跨函数依然存活。
  2. **空间大小**：**栈很小**（Linux 默认约 **8MB**，超大局部数组或深递归会触发 **栈溢出 Stack Overflow**）；**堆很大**（受物理内存限制，可达数百 MB）。
  3. **分配效率**：栈极快（仅移动栈顶寄存器，无碎片）；堆较慢（需查找空闲内存块，易产生碎片）。
- **为什么不能返回局部变量地址（如 `SensorNode node; return &node;`）**：函数结束瞬间该栈帧已被回收，返回的地址变成**悬空野指针**，外部再去读写会导致数据错乱或段错误。

---

### Q7：嵌套结构体双层 `malloc` 的“错误回滚”与“释放顺序”铁律
- **创建时（先外层、后内层 + 失败回滚 + 入参判空）**：
  1. 函数进门第 1 行先校验入参指针（如 `if (name == NULL) return NULL;`），合格后再动 `malloc`；
  2. 若第 1 次 `malloc(外层结构体)` 成功，但第 2 次 `malloc(内层成员指针)` 返回 `NULL`，**在 `return NULL` 前必须先 `free(外层结构体)` 回滚**，否则外层内存直接泄漏！
- **销毁时（先内层、后外层，严防 `Use-After-Free`）**：
  - 必须**先 `free(node->name)`（内层成员指针），再 `free(node)`（外层结构体）**！
  - 如果反过来先 `free(node)`，外层大房子已归还系统，再去读 `node->name` 就犯了致命的 **`Use-After-Free`（释放后使用）** 错误！（*术语注意：C 语言没有类，不要说“父类/子类”，要说“外层结构体 / 内层成员指针”*）。

---

### Q8：为什么在 `destroy_node(SensorNode *node)` 内部写 `node = NULL;` 不能让外面的 `s` 变成 `NULL`？（必考指针陷阱！）
- **结论**：**完全不会！外面的 `s` 依然记着旧门牌号（悬空指针）！**
- **底层原因**：C 语言函数传参永远是**值传递（传复印件）**。调用 `destroy_node(s)` 时，只是把 `s` 存的地址值复印了一份给形参变量 `node`；在函数内写 `node = NULL;` 只是把**复印件擦空了**，`main` 函数里的原件 `s` 毫发无损。
- **正确做法**：调用方在 `destroy_node(s);` 之后**亲自在外面写一句 `s = NULL;`**（或者函数参数改传二级指针 `SensorNode **node` 解引用置空）。

---

### Q9：给字符串 `const char *name` 分配内存，为什么要 `strlen(name) + 1`？写成 `sizeof(name)` 会怎样？（送命题！）
1. **为什么要 `+ 1`（不是 `+1` 会溢出，而是“不 `+1` 才会堆越界溢出”！）**：
   - C 字符串末尾必须有占 **1 字节** 的结束符 **`'\0'`**；`strlen` 只统计可见字符数（不含 `'\0'`）。漏写 `+ 1` 会导致拷贝 `'\0'` 时直接写穿堆边界（**Heap Buffer Overflow**）。
2. **写成 `sizeof(name)` 是多少字节？**
   - `name` 的类型是 `const char *`（**指针变量**）！在 **64 位 Linux 系统**（包括你的 Ubuntu 与 64 位香橙派 H618）中，**任何指针的 `sizeof` 永远固定是 `8` 字节**（32 位系统固定 `4` 字节；只有 `sizeof(char)` 才是 `1` 字节！）。若名字长 20 字节却只按 `sizeof(name)` 借了 8 字节，拷贝时当场越界崩溃！

---

### Q10：线上排错双神器对比 —— 慢性内存泄漏 vs 半夜偶发段错误闪退
- **故障 A（程序没崩，跑十几个小时内存被吃光 → 查内存泄漏）**：
  - 工具与命令：**`valgrind --leak-check=full ./程序名`**（重点盯 `definitely lost: 0 bytes` 和 `ERROR SUMMARY: 0 errors`）。
- **故障 B（现场无人值守，半夜偶发段错误闪退 → 事后尸体解剖）**：
  - 工具与命令：**`Core Dump` + `GDB`**（运行前 `ulimit -c unlimited` 开启转储 → 崩溃生成 `core` 文件 → 事后 **`gdb ./程序名 core`** 输入 **`bt`** 还原崩溃行号）。
- **共同前提**：GCC 编译时**必须加上 `-g` 参数**（写入调试符号表），否则两个工具都只能打印十六进制机器地址，看不到具体 `.c` 文件名和行号！

---

## 一（续二）、Day 3 高频面试必背 5 题（大小端 + 结构体对齐 + 函数指针回调）

### Q11：什么是大端和小端？两种手写检测原理 & Modbus 收到大端字节怎么转？
- **8 字必背口诀**：**小端低存低，大端高存低（网络字节序 / Modbus 寄存器是大端）**。
  - **小端（Little-Endian）**：数据的**低位字节**放在内存**低地址**（x86_64、香橙派 ARM64 默认）；如 `0x12345678` 低→高地址依次存 `78 56 34 12`。
  - **大端（Big-Endian）**：数据的**高位字节**放在内存**低地址**；如 `0x12345678` 低→高地址依次存 `12 34 56 78`。
- **两种手写检测原理**：
  1. **指针强转法**：定义 `uint32_t x = 0x12345678;`，把 `&x` 强转为只读单字节指针 `const uint8_t *p = (const uint8_t *)&x;`，读取最低地址第 1 字节 `*p` —— 等于 `0x78` 是小端，等于 `0x12` 是大端。
  2. **联合体 `union` 法**：联合体所有成员**共用同一块起始内存地址**，定义含 `uint32_t u32` 和 `uint8_t u8` 的 `union`，给 `u32 = 0x12345678` 赋值后直接读 `u8` 即可取出最低地址第 1 字节。
- **Modbus 实战避坑**：小端香橙派收到大端 2 字节 `0x01, 0x04`（原意 `0x0104 = 260`），不转换直接按 `uint16_t` 读会变成 **`0x0401`**！必须用位运算 **`(uint16_t)((val >> 8) | (val << 8))`**（或网络字节序库函数 `ntohs()`）把高低 8 位对调。

---

### Q12：CPU 为什么要做结构体内存对齐？如何手算 `sizeof` 与无 `pack` 省内存？
- **底层原因**：32/64 位 CPU 按字长（4/8 字节）整块访存。若变量跨边界存放，CPU 需读两次总线再拼接导致性能暴跌，部分严格对齐芯片甚至直接触发硬件 **Bus Error** 崩溃，因此编译器自动填充空洞（**Padding**）。
- **手算 `sizeof` 3 条铁律（64 位默认对齐）**：
  1. 第 1 个成员固定放偏移 `0`；
  2. 后续每个成员的起始偏移量，必须是**自身大小**的整数倍（不够就在前面填 Padding）；
  3. 结构体总大小，必须是**所有成员中最大基本类型大小**的整数倍（不够就在末尾补 Padding）。
- **经典真题速记**：`struct Packet { uint8_t type; uint64_t id; uint16_t len; };`
  - **原始乱序**：`type(0)` + 7B 空洞 + `id(8~15)` + `len(16~17)` + 6B 空洞 = **`24` 字节**；
  - **不靠 `pack` 优化（按成员大小从大到小重排：`id → len → type`）**：`id(0~7)` + `len(8~9)` + `type(10)` + 5B 空洞 = **`16` 字节**（立省 8 字节！⚠️ 切记总大小绝不可能小于单个成员自身大小！）。

---

### Q13：为什么不能全局写 `#pragma pack(1)`，而必须用 `push` / `pop` 精准包裹？
- **作用**：`#pragma pack(push, 1)` 先把默认对齐系数压栈保存，再临时改为 1 字节紧凑对齐（0 空洞），专门用于串口/Modbus/网络通信帧 1:1 映射；定义完立刻用 `#pragma pack(pop)` 恢复默认对齐。
- **全局 `pack(1)` 的 2 大工程代价**：
  1. 会让文件里**所有普通结构体都失去对齐**，CPU 读写高频业务结构体时频繁跨边界二次访存，导致整体性能大幅下降；
  2. 在部分严格对齐的嵌入式架构（如部分 ARM/RISC-V）直接访问未对齐多字节成员可能触发硬件 **Bus Error 崩溃**。
- **补充铁律**：`#pragma pack(1)` **只消灭空洞，不改变大小端**！跨机通信前多字节整数仍须转字节序。

---

### Q14：指针函数 vs 函数指针的区别？回调函数（Callback）的核心价值是什么？
- **本质区分（看词尾落脚点 + 括号位置，严禁说成“返回字符类型/返回地址”！）**：
  - **指针函数**：本质是**函数**，只是返回值是某种**指针**。写法：`int *func(int a);`（如 `SensorNode *create_node(...)`）。
  - **函数指针**：本质是**指针变量**，存放的是某个**函数的入口地址**。写法：`int (*fp)(int a);`（`(*fp)` 被括号抱住）。工程必用 `typedef` 起别名：`typedef void (*SensorCallback)(int id, double temp);`。
- **回调函数核心价值（解耦 + 扩展性）**：把**底层采集/通信框架**与**上层业务策略**彻底解耦——底层框架一行不改，调用方按需传入日志、告警、MQTT 上报等不同回调函数即可动态切换行为（常见实战：Paho MQTT 收消息回调、`pthread_create` 线程入口、`signal` 信号处理）。

---

### Q15：空函数指针隐患 & 为什么 Git 仓库严禁提交二进制编译产物？
1. **不判 `if (cb == NULL)` 的后果**：外部传入 `NULL` 时直接执行 `cb(...)` 会跳去 `0x0` 非法地址，瞬间触发**段错误（Segmentation Fault）崩溃**。
   - *边界口诀*：**只对指针入参判 `NULL`；普通数值参数（如 `0` 号传感器、`0.0℃` 温度）不要瞎判 `0`**。
2. **严禁提交二进制可执行文件的 3 大原因**：
   - ① 二进制体积大且无法做文本 `git diff`，每次重编都整包变动撑爆仓库；
   - ② **平台强绑定**（x86_64 编出来的二进制丢到香橙派 ARM64 上完全跑不了）；
   - ③ 源码 + `Makefile` 随时能一键重新编译，仓库只存源码不存产物。
   - **误 `git add` 无损撤回命令**：`git restore --staged <路径>`（只撤出暂存区，绝不删源码），再 `make clean` 清掉产物重新提交。

---

## 一（续三）、Day 4 高频面试必背 5 题（Linux 无缓冲文件 IO：`open/read/write/close/lseek/ioctl`）

### Q16：Linux 系统调用（`open/read/write`）vs C 标准库（`fopen/fread/fwrite`）区别？为什么调硬件必须用系统调用？
- **核心区别（必背 3 点）**：
  1. **有无用户态缓冲区（最核心！）**：
     - **系统调用 `open/read/write`**：**无用户态缓冲区**，每次调用直接触发用户态→内核态切换；
     - **标准库 `fopen/fread/fwrite`**：自带**用户态缓冲区**（默认 4KB/8KB），先在用户态攒够一块再批量调系统调用，普通文件读写快，但断电/崩溃可能丢失未刷盘的缓冲数据。
  2. **返回值不同**：`open` 返回整数文件描述符 **`fd`**（`0/1/2` 默认为 `stdin/stdout/stderr`，自开从 `3` 起）；`fopen` 返回 **`FILE *`** 结构体指针。
  3. **可移植性**：`fopen` 跨平台（Windows/Linux 通用）；`open` 是 Linux/POSIX 专属。
- **为什么香橙派操作 `/dev/i2c-*` 和串口必须用 `open/read/write/ioctl`？**
  1. 硬件通信要求**实时直达驱动**，不能被标准库用户态缓冲攒着不发；
  2. 硬件专属配置（如设置 I2C 从机地址、串口波特率）必须靠系统调用 **`ioctl(fd, request, ...)`** 完成，标准库做不到。

---

### Q17：`read()` 返回值为什么必须是 `ssize_t`？3 种返回值含义与“短读误判 EOF”大坑！
- **为什么必须用 `ssize_t`（不能用 `size_t`）？**
  - `ssize_t` 是**有符号整数**（`signed size_t`），才能表示失败时的 **`-1`**；若错用无符号 `size_t`，`-1` 会变成超大无符号正数，导致 `< 0` 永远不成立引发死循环或崩溃。
- **3 种返回值必背**：
  - **`> 0`**：实际读到的字节数（可能小于请求的 `count`）；
  - **`== 0`**：读到文件末尾 **EOF（End Of File）**，说明数据全部读完；
  - **`== -1`**：发生错误，查 `errno` / `perror`。
- **⚠️ 致命大坑**：**绝对不能用 `bytes_read < count` 来判断是否读完！** 在串口、管道、Socket 或被信号打断时，经常出现 `0 < bytes_read < count`（短读），后面还有数据。**判断读完（EOF）的唯一标准永远是 `read(...) == 0`**！

---

### Q18：工业级文件/设备 IO 三大防护（短写 `write_all`、`EINTR`、防 `fd` 泄漏）
1. **为什么要封装 `write_all` 循环（防 Short Write 短写）？**
   - 在串口、Socket、管道或磁盘紧张时，`write(fd, buf, 4096)` 可能一次只写进去部分字节（如 `2000`）就返回；必须用 `while (total_written < count)` 不断把剩余 `count - total_written` 字节从偏移 `p + total_written` 接着写完。
2. **遇到 `errno == EINTR` 为什么要 `continue` 重试？**
   - `EINTR`（Error Interrupted）表示慢速阻塞系统调用（`read`/`write`/`accept`/`epoll_wait`）在等待期间被**系统信号**临时打断（注意：面试要说“被**信号**打断”，不是硬件中断），并非真正出错，重调即可。
3. **网关连跑三天报 `Too many open files` 是什么 Bug？**
   - **文件描述符泄漏（fd leak）**！单进程默认最多开 **1024** 个 `fd`（`ulimit -n` 查看）。常见原因是在子函数或出错分支（如打开第 2 个文件失败时）**漏写 `close(src_fd)`**，日积月累撑爆上限。

---

### Q19：`lseek` 三个起点与测文件大小技巧 & 为什么串口/Socket 不能 `lseek`？
- **函数原型**：`off_t lseek(int fd, off_t offset, int whence);`（失败返回 `(off_t)-1`）。
- **三个起点 `whence`**：
  - `SEEK_SET`：从文件头 `0` 算起（跳到第 `k` 条定长结构体：`lseek(fd, (off_t)(k * sizeof(Record)), SEEK_SET)`）；
  - `SEEK_CUR`：从当前内核读写游标算起；
  - `SEEK_END`：从文件尾算起（**一行测文件总大小**：`off_t size = lseek(fd, 0, SEEK_END);`）。
- **为什么不能对串口 `/dev/ttyUSB0`、I2C、管道、Socket 调用 `lseek`？**
  - 它们都是**流式设备/字节流**，数据滑过去就没了，没有磁盘随机寻址能力、不能倒带重读；强行调用返回 `-1` 且 `errno == ESPIPE`。

---

### Q20：`0644` 权限前导 `0`、退出码 `-1` vs `1`、二进制落盘字节序隐患
1. **为什么 `open(..., O_CREAT, 0644)` 的 `0` 不能省？**
   - C 语言里 **`0` 开头代表八进制**，`0644` 对应权限 `rw-r--r--`（本人读写、同组/其他人只读）；去掉 `0` 会变成十进制 `644`（八进制 `01204`），创建出的文件权限全乱套！
2. **为什么子函数出错 `return -1`，`main` 函数出错 `return 1`？**
   - C 子函数（`open`/`read`/`write_all`）给代码自己看，`0` 和正数被正常值占满，故用负数 **`-1`** 表失败；
   - `main` 返回给 Linux Shell（`echo $?`），退出码规范是 **`0~255` 无符号整数**（`0` 成功、`1` 失败；写 `return -1` 会被截断成 `255`）。
3. **二进制结构体直接 `write` 落盘的隐患**：本机同架构读写没问题，但若把 `.bin` 文件拷到大端机器上读，多字节整数会错乱，跨平台存储/传输前必须统一字节序（如 `htonl`/`htons`）。

---

## 二、我的真实疑问与亲手踩过的坑（按日持续沉淀）

### 【Day 1 实录】

#### 1. `size_t` 是什么函数？
- **纠正**：它**不是函数**，是一个**无符号整数数据类型**（定义在 `<stddef.h>`，64 位 Linux 下等价于 `unsigned long`，永远 `>= 0`）。⚠️ *Day 2 面试复盘二次提醒：千万戒掉“size_t 是函数”的口误！它和 `int` 一样是数据类型！*
- **工程铁律**：表示长度、字节数、数组循环下标时优先用 `size_t`；不要用有符号 `int i` 去和 `size_t n` 比较，否则 `-Wextra` 会报有符号/无符号混比告警。

### 2. `NULL` 大小写与关键词拼写
- C 语言严格区分大小写：空指针宏必须全大写 **`NULL`**（需 `#include <stddef.h>` 或 `<stdio.h>`）；
- 无符号关键字拼写是 **`unsigned`**（不是 `unsighed`）。

### 3. 函数定义 vs 函数调用（变量顺序 & 括号规则）
- **不能在函数调用的括号 `()` 里声明变量**：必须先单独定义 `char dst1[32] = {0};`，再把变量名 `dst1` 传给函数；
- **定义变量的先后顺序无所谓，但传参顺序必须严格对齐函数签名**：C 标准库内存/字符串函数（`memcpy` / `strcpy` / `sprintf`）统一遵循**左目标、右源头**（`dest` 在前，`src` 在后）。

### 4. `memcpy` 拷贝长度的 2 个经典坑
- **字符串**：传 **`strlen(s) + 1`**（`strlen` 不含末尾结束符 `'\0'`，不 `+1` 打印可能乱码）；
- **`int` 数组 / 结构体**：传 **`sizeof(arr)`**（总字节数），**绝不能传元素个数**（4 个 `int` 是 `16` 字节，不是 `4` 字节）。

### 5. `printf(dst)` 为什么不规范？
- 必须写 **`printf("%s\n", dst);`**；
- 原因：① 直接 `printf(变量)` 如果内容含 `%` 会引发格式化字符串漏洞（`-Wall` 直接警告）；② 末尾加 `\n` 才会换行并立刻刷新行缓冲输出。

### 6. 看 GCC 满屏红字报错的铁律
- **永远只看第 1 条报错并先修它**！后面 80% 都是被第 1 条连累的雪崩报错（例如多打一个 `}` 导致编译器误判 `main()` 提前结束，瞬间爆出 8 条假错）。

### 7. 多文件 C 拆分铁律（“饭店点菜”模型）
- **`.h` 头文件（菜单）**：只放函数声明、结构体/宏定义，并套 `#ifndef XXX_H` / `#define XXX_H` / `#endif` 防重复包含；**不放函数体实现**；
- **`.c` 源文件（后厨）**：顶部 `#include "calc.h"`，写具体函数实现；
- **`main.c`（入口）**：只 `#include "calc.h"`，**绝对不要 `#include "calc.c"`**。

### 8. 工程与嵌入式环境 4 条实用常识
- **SSH 免密原理**：**公钥**（`.pub`）放到远端（GitHub / Ubuntu / 香橙派 `~/.ssh/authorized_keys`），**私钥**严格留在自己电脑本地；代理拦截 22 端口时，GitHub 可在 `~/.ssh/config` 配 `ssh.github.com:443` 走 443 端口；
- **Git 工作流向**：工作区 → `git add`（暂存区）→ `git commit`（本地仓库）→ `git push`（远程仓库）；二进制文件和 `.o` 必须写进 `.gitignore`，绝不推上仓库；
- **交叉编译与镜像选型**：1GB 内存开发板必选无桌面 `server` 版；目标板 Linux 的 `glibc` 版本应 **大于等于** 编译主机（如 Ubuntu 22.04 `glibc 2.35` 编译程序丢给同代 `Jammy` / `Debian 12` 零兼容问题）；
- **香橙派烧录与供电**：TF 卡拔下来插读卡器烧录；插回板子后用 **5V/2A–3A 充电头（优先 USB-A 转 C 线）**独立供电，不插电脑 USB 口；插拔排针/TF 卡前先断电，网线支持热插拔。

---

### 【Day 2 上半场实录：Shell 进程环境、指针步长与 `my_memmove`】

#### 9. `export DEBUG=1` 是什么意思？为什么要加 `export`？
- `DEBUG=1` 是约定的“调试开关变量”（注意 `=` 两边**绝对不能有空格**）。
- **不加 `export`**：只是当前终端父进程自己的私房局部变量，启动的子程序看不见；
- **加上 `export`**：导出为**环境变量**，从当前终端启动的所有子进程（脚本、`make`、C 程序 `getenv("DEBUG")`）都能继承读到它（关掉当前终端即失效，永久生效才写进 `~/.bashrc`）。

#### 10. 返回码 `$?`、`make && ./my_memmove` 与进程信号/`kill` 真坑
- **返回码 `$?`**：查看上一条命令的退出状态——Linux 铁律 **`0` 代表成功，非 `0` 代表失败**。
- **`make && ./my_memmove`**：`&&` 是短路与，**只有左边 `make` 编译 0 报错成功，才自动运行右边的 `./my_memmove`**（`./` 代表当前目录），防止编译失败还误跑旧程序。
- **信号与 `kill` 踩坑**：
  - `Ctrl+C` 发 `SIGINT`（可被 C 程序捕获做优雅退出）；`Ctrl+Z` 发 `SIGTSTP`（暂停挂起）；
  - **真坑 ①**：用 `fg` 把程序拉回前台后，终端被占住（左边没有 `$` 提示符），此时敲任何命令都是白打字；想一开始就不占终端，命令末尾加 **`&`**（如 `sleep 100 &`）直接后台运行并打印数字 PID；
  - **真坑 ②**：**`kill` 只认纯数字 PID（如 `kill 15842`），不认程序名 `sleep`**；普通 `kill` 发 `SIGTERM` 礼貌劝退，卡死不退才用 `kill -9 <PID>` 发 `SIGKILL` 强制绝杀。

#### 11. `void *dest` 和强转后的 `unsigned char *d` 地址一样吗？在函数里等同吗？
- **存的地址数值完全一样**：指向同一块内存的同一个起点，改 `d[i]` 就是在改 `dest` 那块内存。
- **但在编译器眼里不等同（不能直接写 `dest[i]`）**：
  - `dest` 是 `void *`（无类型指针），只知起点、**没有步长说明书**，编译器不知道 `dest[1]` 该跳 1 字节还是 4 字节，直接写必报错；
  - `d` 是 `unsigned char *`，明确规定**每一步精确偏移 1 字节**；且 `d` 和 `dest` 是两个独立指针变量，就算移动 `d` 也不会弄丢 `dest` 原始首地址。

#### 12. `my_memmove` 倒序循环的 2 个核心避坑点
- **坑 ① 无符号 `size_t` 倒数下溢**：`size_t` 永远 `>= 0`，绝不能写 `for (size_t i = n - 1; i >= 0; i--)`（`0 - 1` 会下溢变成超大整数 `18446744073709551615` 导致段错误）。
  - **安全倒序标准写法**（“进门先减 1，再拷贝”）：
    ```c
    while (n > 0) {
        n--;          // 必须先减 1！例如 n=5 进来先变 4，最后一圈变 0，不越界也不漏 0 号格
        d[n] = s[n];  // 方括号里只放纯数字下标 n，绝不能加指针 s！
    }
    ```
- **坑 ② 为什么下标直接写 `d[n] = s[n]` 不用自己加偏移？**
  - 因为外部调用 `my_memmove(dest1 + 2, dest1, 5)` 时，传入的 `d` **起点本身就已经站在 `dest1 + 2` 上了**，`d[4]` 自动就是 `dest1[6]`。

#### 13. 手敲 C 代码暴露的 4 个高频语法提醒
1. **空指针拦截用“或 `||`”**：`if (dest == NULL || src == NULL)`（只要任意一个为空就拦下，别写成 `&&`）；
2. **循环变量必赋初值**：`for (size_t i = 0; i < n; i++)`（漏写 `= 0` 会读到栈上随机垃圾值）；
3. **字符串数组别漏 `[]`**：`char buf[32] = "abcdefg";`（不加 `[32]` 只是 1 字节单字符）；
4. **为什么定义了变量没调用它反而报错（`unused variable`）？** 因为编译开了工业级严格参数 **`-Wall -Werror`**，编译器怀疑你漏写逻辑或白占栈内存，把所有警告强制升级为报错拦下，逼自己养成零废代码习惯。

#### 14. Git 提交与排查高频实战细节（Day 2 晚间手敲实录）
- **`git add` 必须带目标**：写 `git add .`（`.` 代表当前目录下所有改动）或 `git add 具体路径`，光敲 `git add` 会报错。
- **防误提交三步习惯**：先 `git status` 看改了谁 → 发现意外改动先用 `git diff 文件名` 查看（**看到左下角 `(END)` 按 `q` 键退出浏览界面**；若是误改用 `git restore 文件名` 一键还原）→ `git add` 后再敲一次 `git status` 确认绿字清单里没有混入无后缀二进制文件。
- **`git commit -m "..."` 与 `git push` 区别**：
  - `commit` 是封箱存入**本地 Ubuntu 历史库**，`-m` 后面紧跟备注（漏写 `-m` 会弹编辑器卡住）；前缀规范：`feat`（新功能/代码）、`fix`（修 Bug）、`docs`（改笔记文档）；
  - `push` 才是通过网络把本地存档**上传同步到 GitHub 云端网页**。

---

### 【Day 3 实录：二级指针图解、大小端、对齐打包与回调】

#### 15. 二级指针 `SensorNode **pp` 置空原理解谜（“便签纸”模型）
- 一级指针 `SensorNode *s` 是一张**便签纸**（位于栈地址 `0x2000`），纸上写着堆地址 `0x5000`；
- 传 `destroy(s)` 只把 `0x5000` **复印一份**给形参 `node`，写 `node = NULL` 只涂白了复印件，原件 `s` 没变；
- 传 `destroy(&s)`（形参 `SensorNode **pp`）把**原件便签纸本身的地址 `0x2000`** 传进去，函数内写 `*pp = NULL;` 就能顺着地址把 `main` 里的原件 `s` 真正涂成 `NULL`！
- **口诀**：改普通变量 `a` 传 `&a`（一级指针）；改指针变量 `s` 自己传 `&s`（二级指针）。

#### 16. 字符串分配常见口误纠偏（必防！）
- 正确写法永远是 **`malloc(strlen(name) + 1)`**：
  - 函数名叫 **`strlen`**（不是 `length`）；
  - 外面**绝对不要套 `sizeof(...)`**（`sizeof(strlen(name)+1)` 永远等于 `8` 字节，等于白算！）；
  - C 字符串结束符是 **`'\0'`**（反斜杠+零），**不是 `/n` 或 `\n`**。

#### 17. `(const uint8_t *)&x` 强转拆解（从右往左剥洋葱）
- `&x` 取变量/结构体首地址 → `(const uint8_t *)` 强行套上“**只读 1 字节数组**”眼镜 → 必须用**带 `*` 的同类型指针变量**接住（`const uint8_t *p = (const uint8_t *)&x;`），不能漏写左边的 `const` 或 `*`！之后就能用 `p[0] ~ p[n-1]` 逐字节查看原始内存。

#### 18. Day 3 手敲 C 语言 5 个高频实战避坑点
1. **Windows vs Ubuntu 终端区分**：看到提示符 `PS C:\Users\...>` 说明人还在 Windows PowerShell，没进 Ubuntu！要先用 VS Code Remote-SSH 连 `ubuntu2204` 或敲 `ssh ubuntu2204`，看到 `wang@ubuntu:...$` 才在 Linux 里；
2. **纯 C 不能省 `struct`/`union` 关键字**：没写 `typedef` 时，定义变量必须带 `struct`/`union`（如 `union EndianCheck ec;`），且**不能把变量声明和 `.成员赋值` 挤在同一行**；
3. **位运算强转优先级坑**：强转 `(uint16_t)` 优先级高于移位和按位或，16 位翻转必须套满括号：**`(uint16_t)((val >> 8) | (val << 8))`**；
4. **`printf` 常用格式化占位符速查**：
   - `%zu`：专打 `size_t`（`sizeof`、`offsetof` 返回值）；
   - `0x%02X` / `0x%04X`：大写十六进制，固定 2 位 / 4 位，不足左补 0；
   - `%.1f`：打印 `double/float` 保留 1 位小数；
   - **绝不能用 `%s` 打印整数**（`%s` 只认字符串地址，传整数必段错误！）；
5. **`Makefile` 注释避坑**：注释必须**单独占一行**，**绝不要跟在变量赋值行尾**（如 `TARGETS = a b   # 注释`），否则 `make` 会把 `#` 前面的空格一并吞进变量值里，拼路径时会报错！

---

### 【Day 4 实录：头文件速查、双引号、`read` 游标双读与手敲排错】

#### 19. 头文件要不要死背？嵌入式 6 个常客头文件 & 6 个常用 `printf` 占位符
- **不用死背！** 忘了随时在 Linux 终端敲 `man 2 open` / `man 2 read` 顶部就有。日常混脸熟的 **6 个头文件**：
  - `<stdio.h>`：`printf`、`fprintf`、`perror`
  - `<unistd.h>`：`read`、`write`、`close`、`lseek`
  - `<fcntl.h>`：`open` 及 `O_RDONLY`/`O_RDWR`/`O_CREAT`/`O_TRUNC` 宏（⚠️ **`O_CREAT` 没有字母 `E`！**）
  - `<sys/stat.h>`：文件权限/状态定义（配合 `open` 使用）
  - `<errno.h>`：`errno`、`EINTR`
  - `<stdint.h>`：`uint8_t`/`int16_t`/`uint16_t`/`uint32_t`
- **6 个高频 `printf` 占位符**：`%d`（有符号整数）｜ `%u`（无符号整数）｜ `%ld`（`long`/强转后的 `off_t`）｜ `%zu`（`size_t`） / **`%zd`（`ssize_t`）**｜ `0x%02X`/`%x`（十六进制）｜ `%.1f`（1 位小数） / `%s`（字符串）。

#### 20. `"sensor_data.bin"` 为什么要加双引号？
- 不加引号（如 `fd`、`logs`）编译器当**变量名**；加双引号 `"..."` 才是**字符串常量（`const char *`）**。`open` 第 1 参数要字符串路径，直接写死文件名必加双引号；写 `open(argv[1], ...)` 不加引号是因为 `argv[1]` 本身就是字符串指针变量。

#### 21. 什么时候要判断 `errno == EINTR`？
- 拼写是 **`EINTR`**（Error Interrupted，不是 `EINSET`）。凡是**可能长时间阻塞等数据**的系统调用（串口/Socket 的 `read`/`write`、`accept`、`epoll_wait`）必须防 `EINTR`；本地磁盘普通文件的 `open()` 是瞬间返回的，通常无需写 `EINTR` 重试。

#### 22. `write(fd, logs, sizeof(logs))` 与 `return (ssize_t)total_written;` 含义
- `write(fd, logs, sizeof(logs))`：把结构体数组 `logs` 的全部原始二进制字节（如 `3 × 8 = 24B`）直接写进 `fd`，成功返回实际写入字节数 `24`，失败返回 `-1`，用 `written != (ssize_t)sizeof(logs)` 验货。
- `return (ssize_t)total_written;`：模仿原生 `write()` 成功返回写入总数、失败返回 `-1` 的风格；显式强转 `(ssize_t)` 是因为函数返回有符号 `ssize_t` 而计数变量是无符号 `size_t`。

#### 23. Day 4 亲手踩出的 4 个经典实战坑
1. **双 `read` 推进内核游标真坑**：`lseek` 跳到下标 `1` 后，因忘了删前面一行裸写的 `read(fd, &rec, sizeof(rec));`，下面又写了一遍 `if (read(...) != ...)`，结果第 1 次 `read` 悄悄把第 2 条（`seq=2`）读走并把内核游标推到字节 `16`，第 2 次直接读出 `seq=3`！——亲眼印证内核打开文件表的游标自动递增机制。
2. **`return` 错放进 `while` 循环内**：`write_all` 把 `return (ssize_t)total_written;` 写进 `while` 大括号里面，导致第 1 次短写完直接退出函数，根本循环不了第 2 次！
3. **内外双 `perror` 冲掉 `errno`**：子函数内部不要既 `perror` 又让 `main` 再 `perror`，标准库输出本身可能覆盖全局 `errno`。
4. **忘按 `Ctrl+S` 与手误**：改完代码忘记在 VS Code 按 `Ctrl+S` 保存再 `make` 导致报旧错；写完随手 `Shift+Alt+F` 排版 + `Ctrl+S` 保存。

#### 24. 网页端补充精粹（位掩码、权限算法、`perror` 对比、`argc/argv`、`ESPIPE`）
1. **`open()` vs `read()` 一句话秒分**：`open()` 返回 `int`（**发门牌号 `fd`**，自开从 `3` 起）；`read()` 返回 `ssize_t`（**报字节数**，`>0` 实际字节、`0` EOF、`-1` 错）。
2. **标志位 `O_WRONLY | O_CREAT | O_TRUNC` 为什么能用 `|` 拼接？**
   - 底层是**位掩码（Bitmask）**，每个宏占不同二进制位，按位或 `|` 互不干扰；读写模式（`O_RDONLY`/`O_WRONLY`/`O_RDWR`）**必选且单选**，附加开关（`O_CREAT`/`O_TRUNC`/`O_APPEND`）按需叠加。
3. **八进制权限速算（`r=4` 读、`w=2` 写、`x=1` 执行；位序：本人 / 同组 / 其他人）**：
   - **`0644`（`-rw-r--r--`）**：普通文件/配置/日志（本人 `4+2=6`，其余 `4`）；
   - **`0755`（`-rwxr-xr-x`）**：可执行程序/脚本/目录（本人 `4+2+1=7`，其余 `4+1=5`）。
4. **`printf` vs `perror` vs `fprintf(stderr, ...)` 三者对比**：
   - `printf` → `stdout`（有缓冲），支持 `%d/%s`，不自动翻译 `errno`；
   - `perror` → `stderr`（无缓冲立刻显示），**自动翻译 `errno`**，不支持 `%d/%s`（⚠️ **必须紧跟在出错系统调用后**，防 `errno` 被后续调用覆盖）；
   - `fprintf(stderr, ...)` → `stderr`（无缓冲），支持 `%d/%s`，配合 **`strerror(errno)`** 可输出带变量的精准错误日志。
5. **`main(int argc, char *argv[])` 防段错误铁律**：`argc` = argument count（含程序名 `argv[0]`），`argv` = argument vector；**必须先校验 `argc` 再访问 `argv[1]`/`argv[2]`**，否则越界段错误。
6. **`lseek` 副作用与 `ESPIPE` 拆词记忆**：
   - 用 `lseek(fd, 0, SEEK_END)` 测完文件大小后，**游标停在末尾**，继续 `read()` 前必须先 `lseek(fd, 0, SEEK_SET)` 倒带回开头；
   - **`ESPIPE`** = `E`（Error）+ `S`（Seek）+ `PIPE`（管道）= **Illegal seek（非法定位）**，对串口/I2C/管道/Socket 调 `lseek` 即触发。

---

## 三、日常高频速查小抄（每天手敲，不复制）

### 1. Git 每日收工 4 步（每天亲手盲敲！）
```bash
git status                        # 1. 看改了什么，确认没有二进制/临时文件混入
git add <改动的文件>               # 2. 加入暂存区
git commit -m "feat(dayXX): ..."  # 3. 提交到本地仓库
git push                          # 4. 推上 GitHub
```

### 2. GDB 抓段错误 4 键
```bash
gdb ./程序名
(gdb) r       # run：运行程序直到崩溃停住
(gdb) bt      # backtrace：打印完整函数调用栈和精准行号
(gdb) p 变量  # print：打印变量/指针值（如看到 0x0 就是 NULL）
(gdb) q       # quit：退出
```

### 3. `vim` 极简 8 键（临时改配置文件够用）
- `i` 进入打字 ｜ `o` 下行新建并打字 ｜ `Esc` 回普通模式
- `dd` 删整行 ｜ `yy` 复制行 ｜ `p` 粘贴 ｜ `u` 撤销
- `:wq` 保存退出 ｜ `:q!` 不保存强退 ｜ 插入模式 `Ctrl+N` 自动补全单词

### 4. Windows 重启后连不上 `ubuntu2204` 必敲（PowerShell 后台启停虚拟机）
```powershell
K:\vm\vmrun.exe -T ws start G:\VMs\Ubuntu2204\Ubuntu2204.vmx nogui            # 后台无窗口开机（等15秒再SSH）
K:\vm\vmrun.exe -T ws list                                                    # 查当前运行中的虚拟机
K:\vm\vmrun.exe -T ws getGuestIPAddress G:\VMs\Ubuntu2204\Ubuntu2204.vmx      # 万一IP变了查真实IP
K:\vm\vmrun.exe -T ws stop G:\VMs\Ubuntu2204\Ubuntu2204.vmx soft              # 学完关电脑前正常软关机
```

### 5. `tmux` 保命 4 招（拼写：`t-m-u-x`，前缀先按 `Ctrl+b` 松手再按单键）
- 开会话：`tmux new -s work` ｜ 查后台：`tmux ls` ｜ 重新接回：`tmux a -t work`
- 左右分屏：`Ctrl+b` 松手按 `%` ｜ 左右切光标：`Ctrl+b` 松手按 `←/→` ｜ 挂回后台：`Ctrl+b` 松手按 `d`

### 6. 万能单文件练习 `Makefile` 模板（不用背，复制改 `TARGET` 填空位；命令前用真 `Tab`）
```makefile
CC = gcc
CFLAGS = -Wall -Wextra -Werror -g
TARGET = my_memmove

all: $(TARGET)

$(TARGET): $(TARGET).c
	$(CC) $(CFLAGS) $< -o $@

.PHONY: all clean
clean:
	rm -f $(TARGET) core*
```

### 7. Valgrind 抓内存泄漏 & Windows 同步复习本到 Ubuntu
```bash
valgrind --leak-check=full ./程序名
```
- `valgrind`：Linux 动态内存检测工具（全程监控每一次 `malloc`/`free` 和内存读写）；
- `--leak-check=full`：双横杠 `--` 代表完整英文长参数，`leak-check` 即泄漏检查，`=full` 开启**全细节模式**（不加它默认只报总共漏了多少字节，加了 `=full` 并配合编译 `-g` 才会揪出具体是哪个 `.c` 文件第几行漏的）；
- `./程序名`：把当前目录下的可执行程序交给 `valgrind` 托管运行（验收标准：`definitely lost: 0 bytes` 且 `0 errors`）。

```powershell
scp G:\gemini\embeddedliunx\review_notes.md ubuntu2204:~/embedded-linux-2027/   # Windows PowerShell：同步最新复习本进仓库
```

### 8. 多目标 `Makefile` 模板 & Git 误加二进制无损撤回
```makefile
# 注释务必单独占一行，不要跟在变量赋值行尾！
CC = gcc
CFLAGS = -Wall -Wextra -Werror -g
TARGETS = endian_demo struct_align_demo callback_demo

all: $(TARGETS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

.PHONY: all clean
clean:
	rm -f $(TARGETS) core*
```
```bash
git restore --staged day03/   # 只把误加的文件撤出暂存区，绝不删源码
make -C day03 clean           # 临时切进 day03 目录执行 clean 删除二进制产物
```

### 9. Day 4 文件 IO 验证与排查 3 个高频命令
```bash
cmp file1 file2    # 逐字节对比两个文件（含二进制），100% 相同则静默返回 0
ulimit -n          # 查看当前进程允许打开的最大文件描述符 fd 数量（默认通常 1024）
man 2 open         # 查 Linux 系统调用手册（2 代表系统调用，按 q 退出；可换 read/write/lseek/ioctl）
```

---

## 四、每日核心知识点与极简语法骨架卡（防遗忘全量复盘版）

> **设计定位**：前三节管“面试怎么答、坑怎么避、命令怎么敲”，本节专门补齐**每天学过的所有核心语法骨架与底层模型**（每块只留 5~10 行精华），隔几周翻开 30 秒就能把当天全部手艺捡回来。

### 【Day 1 完整骨架卡】GCC 编译选项 + 头文件保护 + `my_memcpy`
- **GCC 常用参数逐词拆解**：
  - `-Wall`：打开绝大多数常见警告；`-Wextra`：打开额外严格警告（如有符号/无符号混比）；`-Werror`：把所有警告升级为报错（零容忍）；`-g`：写入 DWARF 调试符号表（GDB / Valgrind 必备）；`-o <名>`：指定输出文件名。
- **头文件防重复包含（Header Guard）标准写法**：
  ```c
  #ifndef CALC_H
  #define CALC_H
  int add(int a, int b);   // .h 只放函数声明、宏、结构体，绝不放函数体实现
  #endif
  ```
- **`my_memcpy` 核心骨架**（入口判空 → 强转 `unsigned char *` 按 1 字节步进 → 返回原始 `dest`）：
  ```c
  void *my_memcpy(void *dest, const void *src, size_t n) {
      if (dest == NULL || src == NULL) { return NULL; }
      unsigned char *d = (unsigned char *)dest;
      const unsigned char *s = (const unsigned char *)src;
      for (size_t i = 0; i < n; i++) { d[i] = s[i]; }
      return dest;
  }
  ```

### 【Day 2 完整骨架卡】Linux 进程信号 + `my_memmove` + 嵌套动态结构体安全模板
- **Linux 进程与信号速查表**：
  | 操作 / 命令 | 对应信号 | 含义与工程用途 |
  |---|---|---|
  | `Ctrl + C` | `SIGINT` | 中断退出（C 程序可捕获做关闭文件/释放资源等优雅退出） |
  | `Ctrl + Z` | `SIGTSTP` | 暂停挂起放后台（`fg` 拉回前台，`命令 &` 一开始就后台跑） |
  | `kill <PID>` | `SIGTERM` | 礼貌劝退（默认信号，只认数字 PID，不认程序名） |
  | `kill -9 <PID>` | `SIGKILL` | 内核强杀（无法被捕获忽略，进程彻底卡死时最后手段） |
- **`my_memmove` 防重叠核心分支**：
  ```c
  if (d > s && d < s + n) {
      while (n > 0) { n--; d[n] = s[n]; }   // 向右重叠：无符号 size_t 安全倒序
  } else {
      for (size_t i = 0; i < n; i++) { d[i] = s[i]; }
  }
  ```
- **双层动态结构体创建（失败回滚）与销毁（先内后外）骨架**：
  ```c
  // 创建：先判入参 -> 申请外层判空 -> 申请内层失败必须 free(外层) 回滚
  SensorNode *node = malloc(sizeof(SensorNode));
  if (node == NULL) { return NULL; }
  node->name = malloc(strlen(name) + 1);
  if (node->name == NULL) { free(node); return NULL; }
  memcpy(node->name, name, strlen(name) + 1);

  // 销毁：先判空 -> 先 free 内层 -> 再 free 外层 -> 外部调用方亲自 s = NULL
  if (node == NULL) { return; }
  free(node->name);
  free(node);
  ```

### 【Day 3 完整骨架卡】定宽整数 + 大小端 + 对齐打包 + 函数指针回调
- **`<stdint.h>` 嵌入式协议定宽整数表**（做寄存器/通信帧禁用裸 `int`/`long`）：
  | 类型 | 固定大小 | 常见嵌入式用途 |
  |---|---|---|
  | `uint8_t` | 1 字节 | 原始字节流数组、I2C 命令字、帧头/校验和 |
  | `uint16_t` | 2 字节 | Modbus 单个 16 位寄存器、端口号 |
  | `uint32_t` | 4 字节 | 32 位时间戳、IPv4 地址、20 位传感器原始值拼接 |
  | `uint64_t` | 8 字节 | 64 位设备唯一 ID、高精度毫秒/微秒计数 |
- **大小端双检测法 + 16 位字节翻转核心骨架**：
  ```c
  // ① 指针强转法
  uint32_t x = 0x12345678;
  const uint8_t *p = (const uint8_t *)&x;          // 小端 *p == 0x78，大端 *p == 0x12
  // ② 联合体法（所有成员起始偏移均为 0）
  union { uint32_t u32; uint8_t u8; } ec;
  ec.u32 = 0x12345678;                             // 小端 ec.u8 == 0x78
  // ③ 16 位高低字节翻转（强转和移位必须套满括号）
  uint16_t swapped = (uint16_t)((val >> 8) | (val << 8));
  ```
- **结构体紧凑打包 + `offsetof` 验证骨架**：
  ```c
  #pragma pack(push, 1)              // 压栈保存默认对齐，临时改 1 字节零空洞
  struct SensorFramePacked { uint8_t head; uint32_t ts; uint16_t temp; uint8_t crc; };
  #pragma pack(pop)                  // 弹出恢复默认对齐，避免拖慢后续普通结构体
  // 验证成员偏移（<stddef.h>），打印一律用 %zu
  size_t off = offsetof(struct SensorFramePacked, ts);
  ```
- **函数指针 `typedef` 别名与回调 4 步骨架**：
  ```c
  typedef void (*SensorCallback)(int id, double temp);            // 1. 起回调类型别名
  void on_log(int id, double temp) { printf("%d %.1f\n", id, temp); } // 2. 写业务函数
  void dispatch(int id, double temp, SensorCallback cb) {         // 3. 接收并判空回调
      if (cb == NULL) { return; }                                 //    只对指针判 NULL
      cb(id, temp);
  }
  dispatch(1, 26.5, on_log);                                      // 4. 传函数名（不加括号）
  ```

### 【Day 4 完整骨架卡】Linux 无缓冲文件 IO（`open/read/write/close/lseek/ioctl`）
- **5 大系统调用返回值与权限速查表**（`fd` 默认占用 `0` stdin / `1` stdout / `2` stderr，自开从 `3` 起）：
  | 系统调用 | 返回类型 | 成功返回值 | 失败返回值 | 核心注意事项 |
  |---|---|---|---|---|
  | `open(path, flags[, mode])` | `int` | `>= 0`（文件描述符 `fd`） | `-1` | 带 `O_CREAT` 必传八进制权限（`0644` 普通文件 / `0755` 可执行） |
  | `read(fd, buf, count)` | `ssize_t` | `> 0` 实际字节 / **`0` EOF** | `-1` | 唯一 EOF 标准是 `== 0`；绝不能用 `< count` 判读完；防 `EINTR` |
  | `write(fd, buf, count)` | `ssize_t` | `>= 0` 实际写入字节 | `-1` | 可能发生短写（Short Write），工程必须用 `write_all` 循环写满 |
  | `lseek(fd, offset, whence)` | `off_t` | 移动后新偏移量 | `(off_t)-1` | `SEEK_SET`/`SEEK_CUR`/`SEEK_END`（流式设备串口/Socket 报 `ESPIPE`） |
  | `close(fd)` / `ioctl(fd, req, ...)` | `int` | `0`（或驱动约定非负） | `-1` | 出错分支必回滚 `close` 防 `fd` 泄漏；`ioctl` 用于 I2C/串口等硬件控制 |
- **防短写 `write_all` + `EINTR` 重试核心骨架**（`buf` 判空 → 强转 `const unsigned char *` → 循环补齐剩余字节）：
  ```c
  static ssize_t write_all(int fd, const void *buf, size_t count) {
      if (buf == NULL) { return -1; }
      const unsigned char *p = (const unsigned char *)buf;
      size_t total = 0;
      while (total < count) {
          ssize_t n = write(fd, p + total, count - total);
          if (n < 0) { if (errno == EINTR) { continue; } return -1; }
          if (n == 0) { return -1; }
          total += (size_t)n;
      }
      return (ssize_t)total;
  }
  ```
- **4KB 缓冲安全拷贝核心骨架**（打开失败回滚 `close` + `read == 0` 退循环 + `write_all` 传实际读到的 `bytes_read`）：
  ```c
  int src_fd = open(argv[1], O_RDONLY);
  if (src_fd < 0) { perror("open src"); return 1; }
  int dst_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (dst_fd < 0) { perror("open dst"); close(src_fd); return 1; } // 失败必回滚防 fd 泄漏

  unsigned char buf[4096];
  while (1) {
      ssize_t n = read(src_fd, buf, sizeof(buf));
      if (n == 0) { break; }                                       // 唯一 EOF 判定
      if (n < 0) { if (errno == EINTR) { continue; } perror("read"); break; }
      if (write_all(dst_fd, buf, (size_t)n) < 0) { perror("write"); break; }
  }
  close(src_fd); close(dst_fd);
  ```
- **`lseek` 定长二进制结构体随机定位 & 第 4 周香橙派硬件对接骨架**：
  ```c
  // ① 二进制定长结构体落盘 + O(1) 定位（跨平台存储需统一字节序）
  write(fd, logs, sizeof(logs));                                   // 整块落盘
  off_t size = lseek(fd, 0, SEEK_END);                             // 一行测大小（游标停末尾！）
  lseek(fd, (off_t)(1 * sizeof(SensorRecord)), SEEK_SET);          // 瞬移到下标 1
  read(fd, &rec, sizeof(rec));                                     // 精准读出 1 条

  // ② 第 4 周香橙派 I2C/串口 5 行同源骨架（总线号与芯片地址上板前以 i2cdetect & Datasheet 核对）
  int fd = open("/dev/i2c-X", O_RDWR);
  ioctl(fd, I2C_SLAVE, dev_addr);
  write(fd, cmd, cmd_len);
  read(fd, rx, rx_len);
  close(fd);
  ```
