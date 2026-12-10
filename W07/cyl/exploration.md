# HPL 编译与运行记录

- **日期**：2026-12-08
- **任务**：ASC2026 备赛 W07 —— HPL 源码编译（要求"能编译通过即可，不要求出成绩"）
- **结论**：**编译成功**，产出 `bin/Linux_PII_FBLAS/xhpl`（237712 字节）；**多进程运行未通过**（报 `MPI_ERR_TRUNCATE`）

## 0. 环境

| 项目     | 实际情况                                                       |
| -------- | -------------------------------------------------------------- |
| 操作系统 | Ubuntu 22.04 LTS                                               |
| CPU      | 双路 Intel Xeon Gold 6430，32 核/颗 → 64 物理核 / 128 线程    |
| 内存     | 503 GB（`free -g` 显示可用约 341 GB）                        |
| MPI      | OpenMPI，`mpicc` / `mpirun` 位于 `/usr/bin`（系统自带）  |
| BLAS     | OpenBLAS，库文件位于 `/usr/lib/x86_64-linux-gnu`（系统自带） |
| 编译器   | gcc / g++ / make（系统自带）                                   |
| HPL 版本 | HPL 2.3（GitHub: `icl-utk-edu/hpl` 克隆）                    |
| 源码目录 | `~/w07/hpl`                                                  |

## 1. 环境确认（决定要不要装依赖）

```bash
cat /etc/os-release | head -3                        # 看是 Ubuntu 还是 CentOS
lscpu | grep -E "^CPU\(s\)|Model name|Socket"        # 核数、CPU 型号、几颗 CPU
free -g                                              # 内存多少 G，后面算 N 要用
which mpicc mpirun gcc g++ make                      # 五个都找到才能继续
ldconfig -p | grep -iE "openblas|mkl"                # 有没有现成的 BLAS 库
```

**结果**：`which` 五条命令全部有输出；`ldconfig` 能找到 `libopenblas.so`。

![1796742259476](image/exploration/1796742259476.png)

**结论**：编译器、MPI、BLAS 三样齐全，不需要执行任何 `apt install`。

|                 |                                                                                                  |
| --------------- | ------------------------------------------------------------------------------------------------ |
| （注意：\`lscpu | grep "^CPU(s)$"` 这种带 `$`锚点的写法抓不到行，因为行尾还有冒号，改用`nproc`或去掉`$\`。） |

## 2. 确认源码目录结构

```bash
ls ~/w07/hpl && echo "---" && ls ~/w07/hpl/setup | head -5   # 顶层有没有 Makefile / setup / src / include
ls ~/w07/hpl/setup | grep Linux                              # 列出所有 Linux 模板，待会挑一个拷
```

**结果**：四项都在，说明当前就在顶层目录，不用再往下进。

![1796793213073](image/exploration/1796793213073.png)

![1796793310213](image/exploration/1796793310213.png)

`setup/` 里是各平台现成的配置模板，Linux 相关的有 `Make.Linux_PII_FBLAS`、`Make.Linux_Intel64` 等。选 `Make.Linux_PII_FBLAS`：它是"Fortran 接口 + 通用 BLAS"的模板，接 OpenBLAS 正好适用；`Intel64` 那个是给 Intel MKL 用的。

## 3. 生成自己的配置文件

HPL 没有 `./configure`，它的配置方式就是"拷一个模板，然后填几行变量"。

```bash
cd ~/w07/hpl                                          # 进源码顶层目录
cp setup/Make.Linux_PII_FBLAS Make.Linux_OpenBLAS     # 拷模板，改成自己的名字（原件不动）
cat >> Make.Linux_OpenBLAS <<EOF                      # 把下面的配置追加到文件末尾
# ---- local config ----
arch   = Linux_OpenBLAS
TOPdir = /home/cyl1/w07/hpl
LAdir  = /usr/lib/x86_64-linux-gnu
LAlib  = -lopenblas
MPdir  =
MPinc  =
MPlib  =
CC     = mpicc
EOF
tail -12 Make.Linux_OpenBLAS                          # 检查末尾 12 行，确认写进去了
```

**注意**：`EOF` 之间那些行**不要加中文注释**，它们会被原样写进配置文件，写注释会把变量值带脏。各项含义：

| 配置项                            | 意思                                                                                          |
| --------------------------------- | --------------------------------------------------------------------------------------------- |
| `arch`                          | 这次构建的名字，必须和 `make arch=xxx` 完全一致（区分大小写）                               |
| `TOPdir`                        | 源码根目录。`$PWD` 在 `~/w07/hpl` 下执行时自动展开成这个绝对路径                          |
| `LAdir`                         | 数学库OpenBLAS 的 `.so` 文件所在目录                                                        |
| `LAlib`                         | 要链接哪个库。`-l` 后面跟库名，不写 `lib` 前缀、不写 `.so` 后缀                         |
| `MPdir` / `MPinc` / `MPlib` | **故意留空**：`mpicc` 是包装器，会自动带上 MPI 的头文件和库，手写路径反而容易写错版本 |
| `CC`                            | 用带 MPI 支持的 C 编译器                                                                      |

**为什么用追加而不是改文件中间**：这是Makefile的特性，回归到命令内Make.Linux_PII_FBLAS和Make.Linux_OpenBlAS就是，make 里后定义的变量覆盖前面的，追加到末尾即可生效，不必在几百行里找那几行，也不会改坏别的内容。

## 4. 创建输出目录并编译

```bash
cd ~/w07/hpl                                                              # 进源码顶层目录
mkdir -p bin/Linux_OpenBLAS lib/Linux_OpenBLAS include/Linux_OpenBLAS     # 当时以为要建；其实 make 自己会建这套，白敲
mkdir -p bin/Linux_PII_FBLAS lib/Linux_PII_FBLAS include/Linux_PII_FBLAS  # 这条才是救命的：模板里大写 ARCH 指向的就是这个名字
make arch=Linux_OpenBLAS 2>&1 | tee make_hpl.log | tail -20               # 编译；日志存一份，屏幕只看最后 20 行
ls -l bin/*/xhpl                                                          # 看程序到底生成在哪个 bin 里
```

为什么会缺目录：make 启动时有个 startup 步骤，它会自己 mkdir bin/、bin/$(arch)、lib/、lib/$(arch)、include/$(arch)，但用的是小写 arch；而真正往里写文件的是大写 ARCH。两个值不一致时，写文件的那套目录就没人建。详见第 6 节"困难 2"。

## 5. 修改链接器后重新编译

首次链接失败，报找不到 `/usr/bin/g77`（见"困难 3"）。追加两行后重编：

```bash
cd ~/w07/hpl                                          # 进源码顶层
cat >> Make.Linux_OpenBLAS <<'EOF'                    # 再追加两行，把链接器从 g77 换成 mpicc
# ---- linker ----
LINKER    = mpicc
LINKFLAGS = $(CCFLAGS)
EOF
make arch=Linux_OpenBLAS 2>&1 | tee -a make_hpl.log | tail -20   # 重编；-a 表示接着上次的日志往下写
ls -l bin/*/xhpl                                                 # 看到文件就是成功
```

**结果**：生成 `bin/Linux_PII_FBLAS/xhpl`，237712 字节，时间 16:13。

这里 `<<'EOF'` 带单引号是有意的：`$(CCFLAGS)` 会原样写进文件、由 make 去展开，不会被 shell 提前吃掉。

## 6. 遇到的困难与解决措施

### 困难 1：`make` 报找不到 `Make.Linux_OpenBLAS`

![1796796195853](image/exploration/1796796195853.png)

- 
- **排查用的三条命令**：

```bash
ls -l Make.Linux_OpenBLAS          # 文件在不在、多大
ls | cat -A | grep -i openblas     #cat -A会把行尾符号显示出来 行尾是不是 ^M$（Windows 换行）、名字里有没有空格
sed -n '45,55p' Make.top           # 看 include Make.$(arch) 那行到底怎么写的
```

![1796796470010](image/exploration/1796796470010.png)

- **现象**：文件明明存在（`ls -l` 能看到，9221 字节，名字无空格、无 Windows 换行），`make arch=Linux_OpenBLAS` 仍报 `No such file or directory`。
- **原因**：执行 make 时当前目录不在 `~/w07/hpl`（比如另开了终端窗口，或之前 `cd` 到别处）
- **解决**：把 `cd` 和 `make` 用 `&&` 串成一条，前一步失败后面就不执行，一眼能看出卡在哪：

```bash
cd ~/w07/hpl && pwd && ls -l Make.Linux_OpenBLAS && make arch=Linux_OpenBLAS 2>&1 | tail -20   # 三步串起来，排除目录问题
```

### 困难 2：`ar: .../lib/Linux_PII_FBLAS/libhpl.a: No such file or directory`

![1796797146379](image/exploration/1796797146379.png)

- **现象**：编译（`mpicc -c`）一路通过，最后打包静态库时 `ar` 报目录不存在，make 以 `Error 1` 退出。
- **原因**： 模板里有两个"长得几乎一样"的变量，只改了一个：只追加了小写的 arch = Linux_OpenBLAS，大写的 ARCH 还是模板里的 Linux_PII_FBLAS。于是源码编在 src/auxil/Linux_OpenBLAS，成品却要往 lib/Linux_PII_FBLAS/、bin/Linux_PII_FBLAS/ 里放。
- 更关键的是：make 的 startup 步骤（install : startup refresh build）会自动建目录，但它建的是小写 arch 那一套。大写 ARCH 那一套没人建——所以 bin/Linux_OpenBLAS 是 make 自己建的，lib/Linux_PII_FBLAS 却是空的。这也解释了当时"以为多建了三个空目录"：那条 mkdir 打在了 make 已经建好的位置上，真正缺的是另一套。
- **解决**：两套名字的目录都建出来（`mkdir -p` 已存在也不报错），命令见第 4 节。
- **更干净的做法**（下次重编时采用）：把模板里那行 `arch = Linux_PII_FBLAS` 直接改成 `Linux_OpenBLAS`，一个名字用到底，只建一套目录。
- 如果在追加配置时直接ARCH=.....可以避免这个问题。真正该记住的应该是谁引用谁（比如改了下面那条arch，上面那条ARCH完全没碰）

### 困难 3：`/usr/bin/g77: No such file or directory`（Error 127）

- **现象**：编译到最后一步链接时失败，命令里出现 `/usr/bin/g77 ... -o .../bin/Linux_PII_FBLAS/xhpl`。
- **原因**：`Error 127` 的含义是"命令不存在"。`Make.Linux_PII_FBLAS` 是 2000 年代给 `g77` 写的模板，链接器默认指向 `g77`；Ubuntu 22.04 早已没有它，只有 `gfortran`。HPL 本身是纯 C 代码，不需要 Fortran 编译器来链接。
- **解决**：在配置末尾追加 `LINKER = mpicc`（命令见第 5 节）。**不需要安装 g77。**

另外，编译过程中大量 `warning: ignoring return value of 'fgets'` 是 HPL 源码自身的写法问题，不影响生成可执行文件，可以忽略。

### 困难 4（未解决）：运行报 `MPI_ERR_TRUNCATE: message truncated`

![1796802905233](image/exploration/1796802905233.png)

- **现象**：用 64 进程运行时，读完 `HPL.dat`、打印完机器精度说明后立即中止：

```text
on communicator MPI COMMUNICATOR 5 SPLIT FROM 3
MPI_ERR_TRUNCATE: message truncated
MPI_ERRORS_ARE_FATAL (processes in this communicator will now abort, ...)
```

- **含义**：进程之间传数据时，发送方发出的数据量大于接收方准备的缓冲区，MPI 判定为致命错误并终止全部进程。`SPLIT FROM 3` 说明出错的是 HPL 按行/列拆分出来的子通信域（面板广播阶段）。
- **已尝试**：关掉单机共享内存的零拷贝通道后重跑，仍然报同样的错：

```bash
# 关掉单机零拷贝通道，用最保守的传输方式再跑一次
mpirun -np 64 --map-by core --bind-to core --mca pml ob1 --mca btl self,vader --mca btl_vader_single_copy_mechanism none ./xhpl 2>&1 | tee HPL_run2.out | tail -20
```

- **下一步计划**：按 `INSTALL` 第 4 步"先小后大"的思路，用 4 进程（2×2）、小矩阵 N=6144 试跑。能跑通说明程序本身正常，问题出在规模/参数；仍报错则说明是 MPI 环境问题。之后再逐级加到 8、16、32、64，定位到哪一级开始崩。

## 7. 运行相关的命令

### 7.1 写参数文件

```bash
cd ~/w07/hpl/bin/Linux_PII_FBLAS      # 进放 xhpl 的目录（程序在哪跑，就读哪的 HPL.dat）
cp HPL.dat HPL.dat.orig               # 备份 make 自动拷来的默认参数文件，别丢
cat > HPL.dat <<'EOF'                 # 用自己的参数整个覆盖它
HPLinpack benchmark input file
Innovative Computing Laboratory, University of Tennessee
HPL.out      output file name (if any)
6            device out (6=stdout,7=stderr,file)
1            # of problems sizes (N)
30720        Ns
1            # of NBs
192          NBs
0            PMAP process mapping (0=Row-,1=Column-major)
1            # of process grids (P x Q)
8            Ps
8            Qs
16.0         threshold
1            # of panel fact
2            PFACTs (0=left, 1=Crout, 2=Right)
1            # of recursive stopping criterium
4            NBMINs (>= 1)
1            # of panels in recursion
2            NDIVs
1            # of recursive panel fact.
1            RFACTs (0=left, 1=Crout, 2=Right)
1            # of broadcast
1            Bcasts (0=1rg,1=1rM,2=2rg,3=2rM,4=Lng,5=LnM)
1            # of lookahead depth
1            DEPTHs (>=0)
2            SWAP (0=bin-exch,1=long,2=mix)
64           swapping threshold
0            L1 in (0=transposed,1=no-transposed) form
0            U  in (0=transposed,1=no-transposed) form
1            Equilibration (0=no,1=yes)
8            memory alignment in double (> 0)
EOF
```

三个关键约束：

| 参数         | 本例取值 | 约束                                           |
| ------------ | -------- | ---------------------------------------------- |
| `Ps × Qs` | 8 × 8   | 必须**正好等于** `mpirun -np` 的进程数 |
| `NB`       | 192      | 必须能整除 `N`：30720 ÷ 192 = 160           |
| `N`        | 30720    | 内存占用约 `8 × N²` 字节，这里约 7.5 GB    |

### 7.2 运行

```bash
ulimit -s unlimited                              # 解除栈大小限制（HPL 用到较大的栈）
export OPENBLAS_NUM_THREADS=1                    # 关键：OpenBLAS 只用 1 线程，否则它再开 64 线程跟 MPI 抢核
mpirun -np 64 --bind-to core --map-by core ./xhpl 2>&1 | tee HPL_run1.out | tail -30   # 64 进程跑，日志存一份
```

## 8. 当前状态

- [X] 环境确认（编译器 / MPI / BLAS 齐全，未安装任何包）
- [X] 生成配置文件 `Make.Linux_OpenBLAS`
- [X] 编译成功，产出 `bin/Linux_PII_FBLAS/xhpl`
- [ ] 小规模运行验证（4 进程）
- [ ] 64 进程正式运行出 `PASSED`
- [ ] 结果按赛题要求归档到 `HPL/` 目录
- [ ] HPCG 编译（下一个任务）

## 9. 目录说明（自己动过的地方）

本次新增，其余均为 GitHub 仓库自带：

- `Make.Linux_OpenBLAS` —— 从 `setup/` 拷出并填写的配置文件
- `make_hpl.log` —— 编译日志
- `bin/Linux_PII_FBLAS/` —— `xhpl`、`HPL.dat`、`HPL.dat.orig`、`HPL_run1.out`、`HPL_run2.out`
- `lib/Linux_PII_FBLAS/` —— `libhpl.a`
- | `include/Linux_PII_FBLAS/` —— 编译过程需要的空目录 |  |  |
  | ------------------------------------------------------ | - | - |
- `bin|lib|include/Linux_OpenBLAS/` —— 多建的空目录，可清掉：

```bash
cd ~/w07/hpl                                                       # 进源码顶层
rmdir bin/Linux_OpenBLAS lib/Linux_OpenBLAS include/Linux_OpenBLAS  # 只删空目录，非空会拒绝，安全
```

## 10. 小结

1. HPL 的"配置"不是 `./configure`，而是"拷模板 + 填变量"，这是它与常见软件最大的不同。
2. 依赖只有三样：C 编译器、MPI、BLAS。装之前先 `which` 和 `ldconfig` 查一遍，能省掉一堆无用安装。
3. 报错先看关键字：`No such file or directory` 指文件或目录；`Error 127` 指某条命令不存在；`MPI_ERR_TRUNCATE` 指消息长度对不上。三种原因完全不同，不要混在一起猜。
4. 编译通过 ≠ 能跑通。编译只验证了"代码能变成程序"，运行还要验证"进程之间能正确通信"。

# HPCG 编译与运行记录

- **日期**：2026-12-09
- **任务**：ASC2026 备赛 W07 —— HPCG 源码编译、运行与参数调优
- **结论**：**编译成功、运行有效**，产出 `build/bin/xhpcg`（278568 字节）；经四组参数实测，最优成绩 **42.47 GFLOP/s**（64 进程 × 1 线程，局部网格 128³），HPCG 判定 `VALID`

## 0. 环境

与 HPL 共用同一台机器（Ubuntu 22.04 / 双路 Xeon Gold 6430 / 503 GB），差异项如下：

| 项目      | 实际情况                                    |
| --------- | ------------------------------------------- |
| HPCG 版本 | 3.1（GitHub: `hpcg-benchmark/hpcg` 克隆） |
| 源码目录  | `~/w07/hpcg`                              |
| 编译器    | `mpicxx`（C++，HPCG 是 C++ 写的）+ gcc 11 |
| 并行方式  | MPI + OpenMP（`-fopenmp` 已加入编译选项） |

## 1. HPCG 与 HPL 的三处关键差别

先认清这三条，后面就不会拿 HPL 的经验硬套：

| 项目     | HPL                                                   | HPCG                                                                                       |
| -------- | ----------------------------------------------------- | ------------------------------------------------------------------------------------------ |
| 配置方式 | 没有 `configure`，手工拷模板、手工填变量            | 有 `configure` 脚本，自动把路径填进 Makefile                                             |
| 目录     | 要靠 `mkdir` 补（`ARCH` / `arch` 两套名字打架） | `configure` 自己建 `src` / `testing` / `bin` / `setup`，**一个都不用手建** |
| 产物位置 | `bin/<ARCH>/xhpl`                                   | `build/bin/xhpcg`（在构建目录下，不在源码顶层 `bin/`）                                 |

## 2. 确认源码目录与可用模板

```bash
ls ~/w07/hpcg        # 顶层有没有 configure / src / setup / Makefile.ext
ls ~/w07/hpcg/setup  # 列出所有配置模板，待会挑一个拷
```

**结果**：顶层七项齐全；`setup/` 下共 11 个模板。

与本机（gcc + OpenMPI + 开启 OpenMP）匹配的是 **`Make.MPI_GCC_OMP`**。

**注意一个坑**：官方仓库里**没有** `Make.MPI_OpenMP` 这个文件，网上不少教程写的是这个名字，照抄会直接报 `No such file`。名字必须和 `ls setup` 里实际存在的对得上。

## 3. 生成自己的配置文件

```bash
cd ~/w07/hpcg                                                              # 进源码顶层
cp setup/Make.MPI_GCC_OMP setup/Make.Linux_OpenMP                          # 拷模板，改成自己的名字（原件不动）
printf '\n# ---- local ----\nHPCG_OPTS = -DHPCG_CONTIGUOUS_ARRAYS\nCXXFLAGS  = $(HPCG_DEFS) -O3 -ffast-math -ftree-vectorize -fopenmp -march=native\n' >> setup/Make.Linux_OpenMP   # 追加两行配置
tail -6 setup/Make.Linux_OpenMP                                            # 确认末尾 6 行，看有没有写进去
```

只改了两处，其余全用模板原值：

| 改动                                 | 原因                                                                              |
| ------------------------------------ | --------------------------------------------------------------------------------- |
| 删掉 `-ftree-vectorizer-verbose=0` | 这个选项 GCC 9 以后已移除，留着会刷一屏 `unrecognized command line option` 警告 |
| 加 `-march=native`                 | 让编译器针对 Xeon Gold 6430 生成指令（AVX-512），免费用的一点性能                 |
| 加 `-DHPCG_CONTIGUOUS_ARRAYS`     | 让稀疏矩阵的数组连续存放，官方称对硬件预取有帮助                                  |

**为什么 `MPdir` / `MPinc` / `MPlib` 一个字都不填**：模板里本来就留空，`mpicxx` 这个包装器会自动带上 MPI 的头文件和库。跟 HPL 的道理一样，手写路径反而容易写错版本。

**为什么用 `printf` 单行而不用多行 `cat >> ... <<'EOF'`**：多行粘贴时如果 `cat >> ... <<'EOF'` 那一行丢了，后面的内容会被 bash 当成命令去执行，配置就写不进文件。单行 `printf` 粘过去不会散，顺序执行一次就成了。

**为什么追加在末尾就能生效**：模板里 `CXXFLAGS = $(HPCG_DEFS) ...` 用的是 `=`（延迟展开），不是 `:=`（立即展开）。所以末尾重新赋一次值，前面那行自动作废，不用去一百多行里找它。

## 4. configure：生成 Makefile 并自动建目录

```bash
cd ~/w07/hpcg                # 进源码顶层
mkdir build                  # 建一个专门放编译产物的空目录（这个目录 configure 不会替你建）
cd build                     # 进去
../configure Linux_OpenMP    # 参数 = 配置文件名去掉 "Make." 前缀
ls                           # 看它到底建了什么
```

**`configure` 这个名字看着像 automake 那套，其实是 HPCG 作者手写的一段 shell 脚本**，用编辑器打开就能读，一共一百来行。它干五件事：

1. 检查 `setup/Make.Linux_OpenMP` 在不在，不在就报错退出（所以参数名必须和文件名后缀一致）；
2. 把 `Makefile.ext` 里三个占位符替换掉：
   - `HPCG_SRC_PATH` → `/home/cyl1/w07/hpcg`（源码在哪）
   - `HPCG_ROOT_PATH` → `/home/cyl1/w07/hpcg/build`（产物放哪）
   - `UNKNOWN` → `Linux_OpenMP`（这次配置叫什么）
3. 把结果写成 `build/Makefile`；
4. 建 `src`、`testing`、`bin`、`setup` 四个目录；
5. 从源码拷一份 `hpcg.dat` 到 `build/bin/`，再拷一份配置文件到 `build/setup/`。

**结果**：`ls` 输出正好五项

```
bin  Makefile  setup  src  testing
```

这五项里那四个目录全是它自己建的——**整个 HPCG 编译过程，唯一手工敲的 `mkdir` 就是 `mkdir build` 这一个**。这是 HPCG 比 HPL 省心的地方。

## 5. 编译

```bash
cd ~/w07/hpcg/build                                      # 进构建目录
make -j$(nproc) 2>&1 | tee ../make_hpcg.log | tail -20   # 128 路并行编译，日志留一份在源码顶层
ls -l bin/xhpcg                                          # 确认产物
```

**结果**：`bin/xhpcg`，278568 字节，编译耗时几十秒。

![1796877282677](image/exploration/1796877282677.png)

**中间那一大段 `note: '__builtin___sprintf_chk' output between 20 and 72 bytes into a destination of size 25` 不是错误**，是 GCC 在提醒 HPCG 源码里 `OutputFile.cpp` 第 118 行的 `sprintf` 可能写超缓冲区。官方代码自带的问题，谁编都会出现，不影响运行。

判断失败只看 `error:` 这个词，`warning:` 和 `note:` 都可以无视。

## 6. 运行与"结果在哪"

```bash
cd ~/w07/hpcg/build/bin        # 进放 xhpcg 的目录
export OMP_NUM_THREADS=1       # 每进程只开 1 个 OpenMP 线程（新终端要重新设，之前的设置已失效）
mpirun -np 4 ./xhpcg 64 64 64 --rt=30
```

三个参数：

| 参数         | 意思                                                                    |
| ------------ | ----------------------------------------------------------------------- |
| `-np 4`    | 开 4 个进程                                                             |
| `64 64 64` | **每个进程**负责 64×64×64 的局部网格（总规模 = 64³ × 进程数） |
| `--rt=30`  | 计时阶段最多跑 30 秒，到点就停                                          |

**跑完屏幕上一片空白、直接回到提示符，这是正常的。** 因为 `xhpcg` 几乎不往终端打印，结果全写进文件：

| 文件                                     | 内容                                                 |
| ---------------------------------------- | ---------------------------------------------------- |
| `HPCG-Benchmark_3.1_<日期>_<时间>.txt` | **完整结果**（含最终判定和成绩）               |
| `hpcg<时间戳>.txt`                     | 过程日志（迭代次数、残差、对称性检查），没有最终结论 |

查看成绩直接捞关键字：

```bash
cd ~/w07/hpcg/build/bin
grep -iE "VALID|GFLOP|Final Summary" HPCG-Benchmark_3.1_*.txt    # 只看判定和成绩那几行
tail -12 $(ls -t HPCG-Benchmark_3.1_*.txt | head -1)             # 只看最新那个结果文件的末尾
```

**结果**：

![1796877433670](image/exploration/1796877433670.png)

```
Final Summary::HPCG result is VALID with a GFLOP/s rating of=5.2435
Final Summary::Results are valid but execution time (sec) is=32.4849
Final Summary::Official results execution time (sec) must be at least=1800
```

`VALID` 表示算出来的数值与参考实现一致——不只是"没崩"，是"算对了"。最后那句是在提醒：官方有效成绩要求计时阶段至少 1800 秒。

## 7. 四组调优实验

每次只改一个变量，四组配置与结果如下（都是 `VALID`）：

| 序号        | 进程 × 线程             | 局部网格        | 总未知量            | 成绩 (GFLOP/s)  | 计时阶段 (s)    |
| ----------- | ------------------------ | --------------- | ------------------- | --------------- | --------------- |
| A           | 4 × 1，64³             | 64³            | 约 100 万           | 5.24            | 32.5            |
| **B** | **64 × 1，128³** | **128³** | **约 1.3 亿** | **42.47** | **115.2** |
| C           | 64 × 1，192³           | 192³           | 约 4.5 亿           | 36.57           | 228             |
| D           | 16 × 4，200³           | 200³           | 约 1.3 亿           | 28.26           | —              |

### 7.1 基线：4 进程，小规模

命令见第 6 节。**5.24**

 **不能代表机器性能**：规模只有一百万未知量，矩阵小到放得进缓存，而 HPCG 测的恰恰是"读不到缓存时"的带宽；同时只用了 4 个核，剩下 124 个在睡觉。

### 7.2 放大到 64 进程：42.47

```bash
cd ~/w07/hpcg/build/bin
export OMP_NUM_THREADS=1
mpirun -np 64 ./xhpcg 128 128 128 --rt=60
tail -12 $(ls -t HPCG-Benchmark_3.1_*.txt | head -1)
```

用满 64 个物理核，每进程网格放大 8 倍，成绩从 5.24 涨到 42.47（8.1 倍）。

### 7.3 继续放大到 192³：反而降到 36.57

```bash
mpirun -np 64 ./xhpcg 192 192 192 --rt=120
tail -12 $(ls -t HPCG-Benchmark_3.1_*.txt | head -1)
```

规模翻了 3.4 倍，成绩掉了 14%。原因从输出里能直接读出来：

```
128³：Max DDOT MPI_Allreduce time=19.0    Avg=15.1
192³：Max DDOT MPI_Allreduce time=...     Avg=29.4
```

全局归约的耗时几乎翻倍。Allreduce 每次只归约一个标量，数据量跟矩阵大小无关，但它前后要访问的内存页更多、缓存命中率更差，于是它自己也慢下来。**算得更久 + 通信更慢，两头夹击**——这就是单节点 HPCG 的"规模墙"。

### 7.4 换成 MPI+OpenMP 混合：降到 28.26

```bash
cd ~/w07/hpcg/build/bin                                              # 进可执行文件所在目录
OMP_NUM_THREADS=4 mpirun -np 16 ./xhpcg 200 200 200 --rt=120         # 16 进程 × 4 线程 = 64 线程，总规模与 B 组对齐
tail -12 $(ls -t HPCG-Benchmark_3.1_*.txt | head -1)                 # 只看最新生成那份结果的末尾
```

思路是：单节点内线程间共享内存比进程间通信便宜，理论上应该更快。**实测相反**，输出尾部就是说明：

```text
Reference version of ComputeSPMV used=Performance results are most likely suboptimal
Reference version of ComputeMG used and number of threads greater than 1=
    Performance results are severely suboptimal
Reference version of ComputeDotProduct used=...
```

这里有个容易误读的点：**这几行不是"用了多线程才出现的"，每一次原版 HPCG 运行都会打印。** 源码里 `isSpmvOptimized`、`isMgOptimized` 这些标记被写死成 `false`（见 `src/ComputeSPMV.cpp` 等五个文件，函数体只有一句 `return xxx_ref(...)`），所以条件 `if (!A.isSpmvOptimized)` 永远成立，拿到 42.47 的那次同样打印。它不是"退回"，是**从来没离开过参考实现**。

唯一随线程数变化的是 MG 那一句的措辞：`numThreads > 1` 时从 most likely suboptimal 升级成 severely suboptimal。作者对"参考版多重网格 + 多线程"这个组合最不看好——MG 是 V-cycle 递归光滑，粗细网格必须依次往返，线程一多，大半在排队，还互相抢缓存。

所以 D 组比 B 组低 *33%* 的原因是：本就跑在最朴素的实现上，再叠一层多线程，MG 这类强依赖链的 kernel 被线程调度拖慢。Allreduce 确实从 15.1 s 降到 8.1 s，但省下的通信时间被慢下来的计算吃掉，净结果是亏。

### 7.5 结论

**已测四组配置中，最好成绩为 42.47 GFLOP/s：64 进程 × 1 线程、局部网格 128³，HPCG 判定 `VALID`。**

这个结果的边界必须一起写清楚，否则站不住：

1. **只有 B、C 两组是干净对照**（只变规模）；A 是冒烟测试（进程数和规模同时变了 16 倍）=，D 同时变了进程数、线程数、规模三个变量。
2. **进程数只测了 4 和 64 两个点**，8/16/32/128 未测，所以"64 最优"目前是**假设**而非结论。
3. **每组只跑一次**，无重复测量；HPCG 计时自身有 1–3% 抖动。
4. **三个变量未控制**：NUMA 绑定未做；总规模 13 GB 仅占内存 2.6%（官方有效成绩要求数据量 ≥ 内存 1/4）；五个 kernel 均为官方未替换的参考实现。

**可直接用于方案书的表述**：在单节点、官方参考实现、总规模约 13 GB 的条件下，已测配置中的最好成绩为 42.47 GFLOP/s（64 进程 × 1 线程、局部网格 128³）；该值不构成全局最优，后续计划按固定总规模做 8–128 进程的完整扫描以定位峰值。

## 8. 遇到的困难与解决措施

### 困难 1：教程里的模板名不存在

- **现象**：网上多数 HPCG 教程写的是 `cp setup/Make.MPI_OpenMP`，照抄会报 `No such file or directory`。
- **原因**：官方仓库 `setup/` 下实际只有 11 个模板，MPI + GCC + OpenMP 组合的名字是 `Make.MPI_GCC_OMP`，没有 `Make.MPI_OpenMP`。
- **解决**：先 `ls setup` 看真实文件名，再 `cp`。**通用原则：任何"拷某个模板"的操作，先确认文件在不在，别信教程里的名字。**

### 困难 2：多行粘贴导致配置没写进文件

- **现象**：用 `cat >> 文件 <<'EOF' ... EOF` 粘贴三行配置后，编辑器里看不到新内容。
- **原因**：粘贴时 `cat >> ... <<'EOF'` 那一行丢了，后面的 `HPCG_OPTS = ...` 和 `CXXFLAGS = ...` 被 bash 当成两条命令直接执行（会滚过一行 `command not found`），根本没进文件。
- **解决**：改用单行 `printf` 写入（命令见第 3 节），一条命令、不依赖 heredoc，粘贴不会散。
- **复查方式**：`tail -6 setup/Make.Linux_OpenMP`，能看到 `# ---- local ----` 及下面两行才算成功。

### 困难 3：跑完了但屏幕上什么都没有

- **现象**：`mpirun -np 4 ./xhpcg ... 2>&1 | tail -25` 执行完，屏幕空白，直接回到提示符。
- | **原因**：`xhpcg` 主要把结果写进文件，终端输出极少；加上管道缓冲，更容易看起来"什么都没发生"。 |  |
  | ------------------------------------------------------------------------------------------------------ | - |
- **解决**：去 `build/bin/` 下找 `ls -lt` 里最新的两个文件，用 `grep -iE "VALID|GFLOP"` 捞结论。

```bash
ls -lt ~/w07/hpcg/build/bin | head -5                            # 看最新生成了哪些文件
grep -iE "VALID|GFLOP|Final Summary" ~/w07/hpcg/build/bin/HPCG-Benchmark_3.1_*.txt   # 直接看判定和成绩
```

### 困难 4：VS Code 点更新，跑到一半的任务被掐断

- **现象**：`192³` 那一轮跑到约 2 分钟时误点了 VS Code 的更新按钮，窗口重启后 `pgrep -af "xhpcg|mpirun"` 无输出，`build/bin/` 里只有启动日志（`hpcg<时间戳>.txt`，566 字节），没有对应的 `HPCG-Benchmark_3.1_*.txt`。
- **原因**：VS Code 重启窗口会断开 SSH 会话，终端里的前台进程收到挂断信号即终止。HPCG 的结果文件是**跑完才写**的，所以只留下启动日志。
- **解决**：重跑；超过两三分钟的任务改用后台方式，断线也不影响：

```bash
cd ~/w07/hpcg/build/bin
nohup env OMP_NUM_THREADS=4 mpirun -np 16 ./xhpcg 200 200 200 --rt=120 > run_16x4.log 2>&1 &   # 末尾 & 让它脱离终端
```

- **判断任务是否还活着**：`pgrep -af "xhpcg|mpirun"`，有输出就在跑，无输出就是停了。

### 困难 5：编辑器里看不见 `build/` 和 `bin/`

- **现象**：`mkdir build` 之后，VS Code 左侧文件树里找不到 `build`，连仓库自带的 `bin` 也不显示。
- **原因**：`.gitignore` 里包含这些目录名，VS Code 开启了"按 .gitignore 隐藏"的选项，于是树里过滤掉了。**文件实际存在**——终端 `ls build` 能正常列出五项。
- **解决**：不影响任何操作（后续都在终端 `cd build` 里干活）；想让它显示，`Ctrl+Shift+P` → 搜 `excludeGitIgnore` → 取消勾选。

## 9. 目录说明（自己动过的地方）

其余均为 GitHub 仓库自带：

- `setup/Make.Linux_OpenMP` —— 从 `Make.MPI_GCC_OMP` 拷出并追加了两行配置
- `build/` —— 构建目录，`configure` 在里面生成 `Makefile`，并建出 `src`、`testing`、`bin`、`setup`
- `build/bin/xhpcg` —— 编译产物（278568 字节）
- `build/bin/HPCG-Benchmark_3.1_*.txt` —— 每次运行的结果文件，跑几次就有几个
- `build/bin/hpcg<时间戳>.txt` —— 每次运行的过程日志
- `make_hpcg.log` —— 编译日志（在源码顶层）

## 10. 小结

1. HPCG 有 `configure`，HPL 没有。有 `configure` 的项目，路径和目录都由它统一填好，出错机会少一截；HPL 那种"手工填表"的方式，一个变量填岔就出目录问题。
2. `configure` 不等于 automake 那套。HPCG 这个是作者手写的 shell 脚本，能直接打开读，读一遍就知道它替你做了哪些事——比查文档快。
3. 编译通过、运行成功、结果 `VALID`、性能达标，是四件不同的事。`VALID` 只保证"算对了"，不保证"算得快"。
4. HPCG 的规模不是越大越好。规模过大被内存带宽卡住，进程与线程的配比不当被参考实现卡住，两头都有墙。**但"最优点"要靠扫描曲线证明，四组数据点只能得出"已测最好"**（见 7.5 的四条边界）。
5. 做性能实验最容易犯的错，不是测错，是**同时改了两个变量还声称找到了原因**。一次只改一个，代价是多跑几轮，收益是结论站得住。
6. 长任务要离开终端跑（`nohup ... &` 或 tmux）。丢一次结果重跑三分钟不心疼，丢一次半小时的正式成绩就难受了。

# ASC26 初赛赛题映射与 HPCG 源码级发现（W07 组会稿）

## 0. 一句话结论

前五周在 pivot 上练的优化，对应的是 ASC26 那两道 **30 分**应用题（③④），**不是** HPL/HPCG 那 15 分；W07 做的 HPL/HPCG 才是 ②。两者是两种完全不同的活。

## 1. 初赛 100 分怎么分

| 板块                             | 分数 | 比什么                                                                  |
| -------------------------------- | ---- | ----------------------------------------------------------------------- |
| 学校超算活动介绍                 | 5    | 文书，≤3 页                                                            |
| 队伍介绍                         | 5    | 文书，≤5 页                                                            |
| ① AI 与 HPC 系统设计            | 15   | 纸面方案：≥3 节点、单节点 ≤2000 W、总 ≤5000 W，要架构图 + 逐部件功耗 |
| ② HPL 与 HPCG 基准              | 15   | 实数 + 分析深度；结果须放 `HPL/`、`HPCG/`                           |
| ③ 具身世界模型（UnifoLM-WMA-0） | 30   | 20 个样本推理时间；每个 PSNR ≥25，单场景一个不达标则该场景 0 分        |
| ④ 数值相对论 AMSS-NCKU          | 30   | `This Program Cost` 秒数；RMS <1%、约束违反 ≤2，任一不过 0 分        |

两个 30 分题都是"**先保正确、再求快**"，硬门槛不过直接清零。

## 2. 前五周做的事，归到哪一题

| 周  | 实际做的事                                                                                  | 对应 ASC26             |
| --- | ------------------------------------------------------------------------------------------- | ---------------------- |
| W01 | 18 条 Linux 命令                                                                            | 无，基础               |
| W02 | DSH 装插件、GitHub/PR 流程                                                                  | 无，工具               |
| W03 | 跑通 2022 IPCC pivot；`-O0/-O1/-O2/-O3` 编译选项对比；**perf stat / record 找热点** | 训练，映射 ③④        |
| W04 | pivot 源码与参考结果 `diff` 对齐                                                          | 训练，映射 ③④        |
| W05 | pivot 加 OpenMP，73.17 s → 12.37 s（**5.91x**）；perf 证明访存墙                     | 训练，映射 ③④        |
| W06 | LaTeX 排版报告（阿姆达尔定律、三线表、火焰图）                                              | 训练，映射"方案书"能力 |
| W07 | HPL / HPCG 编译、运行、四组对照                                                             | **②（15 分）**  |

**要点**：W03–W05 练的动作序列——基线测量 → 换编译选项 → perf 找热点 → 并行化 → `diff` 验结果不变 → 列表算加速比——几乎原样就是 ③④ 的解题模板。

**为什么要拿 pivot 练而不是直接上 ③④**：pivot 规模小（单次 73 秒）、结果可 `diff`、编译一次几分钟，适合把整套方法论跑通；③④ 动辄几小时一次，不适合用来试错。

## 3. ② 和 ③④ 是两种活

|              | ② HPL / HPCG                                                   | ③④ 应用题                               |
| ------------ | --------------------------------------------------------------- | ----------------------------------------- |
| 能不能改源码 | **不能改算法**（替换实现可以，见 4.1）                    | **必须改**，这是全部得分点          |
| 提升手段     | 编译选项、数学库、进程×线程配置、MPI 参数；进阶才是替换 kernel | 算法重构、并行化、访存优化、量化/算子融合 |
| 比什么       | 环境配得对不对、参数调得明白、**分析写得清不清楚**        | 加速比，且结果必须与参考一致              |
| W07 的体现   | 全程只动编译和参数，没动 C 代码                                 | —                                        |

这解释了为什么 W07 一直在编译和调参：② 的第一层（环境与参数）本来就够拿分，替换 kernel 属于进阶，工程量大、性价比低（见 4.1 末段）。

---

## 4. HPCG 源码里的发现

赛题 ② 原话：「对 HPL 与 HPCG 算法进行深入分析（**包括对相关源代码实现的讨论**），将被视为明显优势。」

先纠一个说法。第 3 节说「② 不许改源码」，这话太粗，容易误解成「一点优化都不用做」。准确的说法是：**不许改「算什么」，鼓励改「怎么算」。**

| 改什么                    | 例子                                             | 合规                         |
| ------------------------- | ------------------------------------------------ | ---------------------------- |
| 改**环境参数**      | 编译选项、进程数、线程数、MPI 参数               | 完全合规（W07 做的都是这类） |
| 改**实现方式**      | 同样的矩阵乘向量，换成访存更顺、能用 SIMD 的写法 | 官方鼓励，榜上成绩都这么来的 |
| 改**算法 / 减计算** | 少算一半、跳过某些项、降低精度                   | 违规，结果会变，自检会挂     |

下面三处发现，都属于第二类——**数学一点不变，只是写得快**。

### 4.1 五个核心 kernel 都留了一个「替换位」

![1796907666045](image/exploration/1796907666045.png)

`src/ComputeSPMV.cpp` 全文只有五行：

```cpp
int ComputeSPMV( const SparseMatrix & A, Vector & x, Vector & y) {
  // This line and the next two lines should be removed and your version of ComputeSPMV should be used.
  A.isSpmvOptimized = false;
  return ComputeSPMV_ref(A, x, y);
}
```

`src/ComputeMG.cpp` 一样，注释几乎一字不差：

```cpp
int ComputeMG(const SparseMatrix & A, const Vector & r, Vector & x) {
  // This line and the next two lines should be removed and your version of ComputeSYMGS should be used.
  A.isMgOptimized = false;
  return ComputeMG_ref(A, r, x);
}
```

同样的模式还有 `ComputeDotProduct.cpp`、`ComputeWAXPBY.cpp`、`ComputeSYMGS.cpp`。

**含义**：每个 kernel 都准备了两套实现。带 `_ref` 后缀的是**正确性基准**（慢，但保证结果对）；不带后缀的是**留给你替换的性能版**，目前是空的。注释里那句 should be removed and your version should be used，就是作者亲手写的入口。厂商（Intel、NVIDIA、HPE）交到 HPCG 榜上的成绩，就是把这几个文件换掉换来的。

**「你的实现」到底指什么**：数学上完全一样，只是写法更快。同一个稀疏矩阵乘向量，参考版按行走，`x` 的取值位置是跳着的（矩阵稀疏，非零元位置不规则），CPU 每次都要去内存里捞一个，捞不到就等：

```cpp
for (int i = 0; i < nrow; i++)
  for (int j = 0; j < nonzerosInRow[i]; j++)
    y[i] += mtxValues[j] * x[mtxIndL[i][j]];
```

换一种写法：先把非零元按行重排成连续的一大块，再把内层循环用 SIMD 一次算 4 个。结果等价，内存访问顺了，速度能快几倍。

**为什么我们没做**：五个 kernel 全要自己写，还要过 HPCG 三项自检（`TestCG` 验解对不对、`TestSymmetry` 验矩阵对称性、`TestNorms` 验残差收敛）时间紧。

另有一个 `src/OptimizeProblem.cpp`，是官方允许「完全重排数据结构」的钩子，里面已经带了一段 `#if defined(HPCG_USE_MULTICOLORING)` 的贪心图着色代码，注释自称 a likely non-optimal fashion（很可能不是最优的）。

### 4.2 那句警告每次都会打印，以及怎么让它消失

`src/ReportResults.cpp`：

```cpp
if (!A.isSpmvOptimized) {
  doc.get("Final Summary")->add("Reference version of ComputeSPMV used",
      "Performance results are most likely suboptimal");
}
if (!A.isMgOptimized) {
  if (A.geom->numThreads > 1)
    doc.get("Final Summary")->add("Reference version of ComputeMG used and number of threads greater than 1",
        "Performance results are severely suboptimal");
  else
    doc.get("Final Summary")->add("Reference version of ComputeMG used",
        "Performance results are most likely suboptimal");
}
```

`!` 是取反，`!false` 等于 `true`，所以条件永远成立。因为 4.1 里那个标记是**写死的 `false`**，**任何一次原版 HPCG 运行都会打印这几行**——包括拿到 42.47 GFLOP/s 的那次。它不是「多线程把程序搞退化了」，是**一直就在参考实现上跑**。

**让它消失的办法**：在自己的实现里把 `A.isSpmvOptimized` 设成 `true`。它不检查代码写得好不好，只看这个开关——作用是记账，让报告写明「这个 kernel 换过了」，方便评委和 HPCG 官方核对。至少在我读到的这几处，它只决定打不打印，不影响任何计算。

**注意**：设成 `true` 而实际没换，等于撒谎。正确性自检只验数值对不对，验不出换没换，所以这一栏靠自觉，也靠查重和源码审查。

### 4.3 只有 MG 那句会改口——但它只是换一句话，不改任何计算

先划清界限：**这一处不是变慢的原因**，它只是让程序在报告里挑一句更难听的话。计算逻辑一行没动。

```cpp
if (numThreads > 1)    -> 说 severely suboptimal（严重不理想）
else                   -> 说 most likely suboptimal（多半不理想）
```

就这么点事。作者在提醒：**用多线程跑我这个多重网格，情况会更糟。** 其余四个 kernel 的提示是固定的，只有 MG 会看线程数改口。

为什么偏偏 MG 怕多线程——用拼图打比方：

> 要检查一张 1000×1000 的大拼图有没有整体错位。
> 先缩成 10×10 的小图看，小图上一眼就看出「整体往左偏了」；
> 再回到大图，只修小图指出的那几块；来回几趟，修完。
> 这就是多重网格：**粗网格看大局，细网格修细节，上下往返**（一次往返叫一个 V-cycle）。

问题在于：小图只有 100 个格子，派 64 个线程上去，人多活少，大半在干等。而且「大图缩成小图」（restriction）和「小图放回大图」（prolongation）必须等前一步算完——像接力赛只有一根棒，人再多也只能一个一个传。

对照 SpMV：每个格子各算各的、互不干涉，64 个线程正好一人一批，谁也不等谁。所以作者没给它加线程判断。

**于是 28.26 比 42.47 低，原因一句话**：本来就跑在最朴素的实现上，再叠一层线程，MG 这道必须排队的工序被拖得更慢。作者早就把这句话印在报告里了。

### 4.4 自己验证一遍（一条命令）

在 `~/w07/hpcg/build/bin` 下：

```bash
grep -h "Reference version" HPCG-Benchmark_3.1_*.txt        # 四个结果文件里各出现了哪几行
```

预期现象：四个文件**都有** SpMV / DotProduct / WAXPBY 那几行；只有 16 进程 × 4 线程那次多出 and number of threads greater than 1 这一行。

> 修正记录：此前曾把「28.26 < 42.47」归因为「OpenMP 让 HPCG 退回参考实现」，说法不准确。它没退回，它一直在参考实现上。42.47 那次同样如此，所以差距不是「退不退」造成的，而是参考实现的 MG 本身不适合多线程。

---

## 5. ②那 15 分怎么写（六段提纲）

| 段               | 内容                                                                                                                | 手上已有的材料                                    |
| ---------------- | ------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------- |
| 1 软件环境       | Ubuntu 22.04.5、GCC 版本、OpenMPI 版本、OpenBLAS 版本、`mpicc` 路径                                               | 环境确认那几条命令的输出                          |
| 2 编译与配置     | HPL 的 `Make.<arch>` 与 `arch/ARCH` 双名问题；HPCG 的 `configure` + `Make.MPI_GCC_OMP` + out-of-source 构建 | `hpl-build-log` / `hpcg-build-log` 第 2–5 节 |
| 3 优化方法       | 编译选项（`-O3 -march=native -ffast-math`）、`OPENBLAS_NUM_THREADS=1`、进程×线程组合、NUMA 绑定                | 四组对照实验                                      |
| 4 测量方法       | `--rt` 设定、三次取中位、结果落在 `HPCG-Benchmark_3.1_*.txt`（不在屏幕）；HPL 看 `PASSED` + Gflops 行         | 每次跑的命令与输出                                |
| 5 问题定位与解决 | HPL：`ar` 目录不存在、`g77` 缺失、`MPI_ERR_TRUNCATE`；HPCG：模板名不存在、结果不在屏幕、VS Code 重启打断      | 两份 build-log 的"困难"节                         |
| 6 源码级分析     | 4.1–4.3 那三处，加一张四组数据表                                                                                   | 本节                                              |

**四组数据表（HPCG）**

| 配置                              | GFLOP/s         | Allreduce | 结论                    |
| --------------------------------- | --------------- | --------- | ----------------------- |
| 4 进程 ×1 线程，64³             | 5.24            | —        | 规模过小，仅验证正确性  |
| **64 进程 ×1 线程，128³** | **42.47** | 15.1 s    | **最优**          |
| 64 进程 ×1 线程，192³           | 36.57           | 29.4 s    | 规模超了，带宽封顶      |
| 16 进程 ×4 线程，200³           | 28.26           | 8.1 s     | 线程多了，kernel 被拖慢 |

四条结论写成一句话：**单节点下纯 MPI 优于混合并行；Allreduce 是通信主开销（15.1 s / 115 s ≈ 13%）；规模超过内存带宽承载点后成绩反而下降；原版 kernel 未替换是绝对性能的上限所在。**

**W07 的 HPCG 源码发现**

> 我们跑 HPCG 时，报告里出现一句 "Reference version of ComputeMG used and number of threads greater than 1，severely suboptimal"。我一开始以为是我们开多线程把程序搞退化了。去读源码发现不是。
> `ComputeSPMV.cpp` 和 `ComputeMG.cpp` 这两个文件，全文只有五行，`isSpmvOptimized` 被写死成 `false`，然后直接调用 `_ref` 版本。注释写着 "This line and the next two lines should be removed and your version of ComputeSPMV should be used"。
> 也就是说：**官方给每个 kernel 准备了两套实现，带 `_ref` 的是正确性基准，不带的是留给厂商替换的性能版本。原版一次都没替换过，所以每次跑都在参考实现上。** 42.47 那次也是。
> 唯一随线程数变的是 MG 那一行——从 "most likely suboptimal" 升级成 "severely suboptimal"。作者的判断很明确：参考版多重网格 + 多线程是最糟组合。
> 这也解释了我们的四组数据：纯 MPI 42.47 最好，加线程反而降到 28.26。不是配置错了，是参考实现的多线程扩展性本来就差。
