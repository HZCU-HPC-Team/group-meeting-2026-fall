## 本周要做什么

### 新生

**规则不变**：先问 AI → 动手去做 → 做成后把收获留档。

**本次主题**：把 HPL、HPCG 的跑测结果归档，写一份 proposal；顺便读一下集群设计那道题。

**本周作业：**

- [ ] **1. HPL / HPCG 归档**

  - 把 W11 跑测的结果按赛题要求的目录名放好：`W12/<你的缩写>/HPL/`、`W12/<你的缩写>/HPCG/`
  - 目录里放：实际运行的命令、参数、基线、最好成绩、校验结果、日志
  - 赛题原文：*The output results of HPL and HPCG must be saved in directories named "HPL" and "HPCG"*

- [ ] **2. 写一份 proposal**

  - 文件：`W12/<你的缩写>/hpl-hpcg-proposal-20261217.md`
  - 按赛题 III.2 的五点写：软件环境 / 优化与测试方法 / 性能测量方法 / 问题识别与解决 / 算法与源码分析（加分项）
  - 具体要求和写法见 `W12/instructor/materials/w12-proposal-requirements.md`
  - 篇幅 1–2 页，不要写成参数流水账

- [ ] **3. 读一下「集群设计」那道题（只读，先不做方案）**

  - 赛题 III.1「Design of AI&HPC system」，15 分；原文在 `W07/instructor/materials/w07-asc2026-problem.pdf`
  - 把硬约束列成一页：至少 3 个计算节点、单节点 ≤2000 W、整体 ≤5000 W、≤15 页、要架构图和每个主要部件的功耗标注
  - 下次组会（W13）再按这些约束做一版自己的设计

**提交**：截止下次组会前，PR 到 `W12/<你的缩写>/`，放：

- `HPL/`、`HPCG/` 归档目录
- `hpl-hpcg-proposal-20261217.md`

**提示：**

- 赛题要求英文 proposal；本周先用中文写清思路，定稿时再翻英文
- `HPL`、`HPCG` 两个目录名赛题规定了大写，照抄
- 归档不是把文件堆进去：命令、日志、结果要能对上

**下次组会（W13）**：集群设计——在 5000 W 约束下做一版自己的方案。
