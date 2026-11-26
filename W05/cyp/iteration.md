# W05 迭代记录：加 OpenMP 并行

> 机器：`hzcu-hpct`（Xeon Gold 6430 / gcc 12.3.0 / `taskset -c 0-15`），数据为 3 次中位数。
> 口径：程序打印的 `Using time`。`diff` 列：`result.txt` 与 `refer-2dim-5h.txt` 逐字节比较。

| 版本 | 线程数 | 编译选项 | 耗时（ms） | 相对上一版 | diff |
|---|---|---|---|---|---|
| v0 baseline | 1 | `gcc -O2 pivot.c -lm` | **71995** | — | SAME |
| v1 W04 距离矩阵 | 1 | `gcc -O2 pivot_opt.c -lm` | **31085** | 2.32× | SAME |
| v2 W04 + OpenMP | 8 | `gcc -O2 -fopenmp pivot_opt.c -lm` | **3909** | 7.95× | SAME |
| v3 W05 作业写法 | 1 | `gcc -O2 -fopenmp pivot_omp.c -lm` | **54555** | 1.32× vs v0 | SAME |
| v3 W05 作业写法 | 2 | 同上 + `OMP_NUM_THREADS=2` | **26557** | 2.05× | SAME |
| v3 W05 作业写法 | 4 | 同上 + `OMP_NUM_THREADS=4` | **13289** | 2.05× | SAME |
| v3 W05 作业写法 | 8 | 同上 + `OMP_NUM_THREADS=8` | **6736** | 1.97× | SAME |

## 说明

- **v3 比 v1 慢是设计如此**：W05 的任务是"只在已有代码上加并行，不改算法"，所以 `pivot_omp.c` 直接从原始 `pivot.c` 出发，**没有**带 W04 的距离矩阵优化。它的 1 线程 54.6 s 相对原版 72.0 s 快 1.32×，只来自"去掉每次评估的 `printf` 迭代日志 + `pow(x,2)` 改 `x*x` + 选优改成一次性排序"这些实现细节，不是算法级改动。
- **并行收益看"相对上一版"那一列**：v3 从 1 线程到 8 线程是 8.10×（1→2→4→8 单调接近 2 倍/档）。
- 所有版本都保留参考程序的浮点求和顺序：内层 `i`/`j` 的累加顺序不变，`reduction` 在默认（嵌套并行关闭）下退化为单累加器，所以输出逐字节一致。
- 选优从"边算边插入"改成"存全部 `C(n,k)` 个得分再排序"，用**枚举序号做 tie-break**（得分相同时序号小的在前），复现原插入法"先到先得"的顺序，`diff` 全过。

## 数据

- [data/bench-server.tsv](data/bench-server.tsv)：27 行原始记录（3 个程序 × 多个线程数 × 3 次）
- [bench.md](bench.md)：扩展性主表与效率
- [amdahl.md](amdahl.md)：串行占比、理论上限、为什么差在哪
