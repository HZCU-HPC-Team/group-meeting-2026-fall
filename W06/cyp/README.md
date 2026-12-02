# W06 · 蔡源培（cyp）· LaTeX 作业

## 1. 装环境 + 跑通一份 PDF

环境：**TeX Live 2026**（`scheme-basic`，装到 `D:\DevTools\texlive\2026`），缺的宏包用 `tlmgr` 按需补，
编译器用 **XeLaTeX**（中文文档最省事）。

提供的模板用的是 [Theigrams/quick-LaTeX](https://github.com/Theigrams/quick-LaTeX) 的 `main.tex`，
跑通结果在 [template/main.pdf](template/main.pdf)（10 页，含参考文献）。

```bash
xelatex main.tex
bibtex  main
xelatex main.tex
xelatex main.tex
```

> `template/` 里只放了 `main.tex`、`quicklatex.sty`、`ref.bib` 和成品 PDF；原仓库的 `img/`（6 张 jpg）与
> `code/detr.py` 没有搬过来，要重新编译请从上游仓库取这两个目录。
> 我按作业要求**自己补了一节内容**（`\section{补充：本周跑通记录}`），写的是这次装环境和缺包的实测过程。

## 2. 实验报告（主要交付物）

文件：[report.tex](report.tex) / [report.pdf](report.pdf)（4 页）

内容是前几周的 pivot 赛题实验：编译优化 6 档对比、perf 热点定位、OpenMP 并行与阿姆达尔分析。

### 六要素对照

| # | 要求 | 在 `report.tex` 里的位置 |
|---|---|---|
| 1 | 标题 + 作者 | `\title`（第 21 行）、`\author`（第 23 行） |
| 2 | 至少两个章节 | 第 37 / 74 / 101 / 125 / 164 行，共 **5 个** `\section` |
| 3 | 至少一个行间公式 | 第 46 行目标函数 `S(P)=∑∑max|d(x_i,p_a)-d(x_j,p_a)|`；另有第 42、51、118 行三处 `\[ ... \]` |
| 4 | 至少一个列表 | `itemize`（第 110 行，并行改造的三个位置）、`enumerate`（第 166 行，四条结论） |
| 5 | 至少一张图片 | `\includegraphics`（第 145、156 行：图 1 扩展性曲线、图 2 分阶段耗时，图源在 `figs/`） |
| 6 | 至少一个表格 | `tabular` + `booktabs`（第 61、83、131 行：表 1 环境、表 2 编译选项、表 3 扩展性） |

## 3. 编译方式（复现）

```bash
# 只编报告
cd report && xelatex report.tex && xelatex report.tex

# 只编模板
cd template && xelatex main.tex && bibtex main && xelatex main.tex && xelatex main.tex
```

需要 `ctex`（ctexart 文档类）、`amsmath`、`booktabs`、`graphicx`、`geometry`、`xcolor`、`caption`、
`enumitem`、`hyperref`、`fontspec`（等宽字体用 Consolas）、`natbib`、`algorithm2e`、`mathrsfs`(jknapltx)、
`relsize` 等。缺包时：

```bash
tlmgr search --global --file /缺的包名.sty     # 反查它属于哪个宏包
tlmgr install <包名>
```

## 4. 这周踩到的坑

1. **缺包报错要按名字反查**：`mathrsfs.sty` 不在名为 `mathrsfs` 的包里，而在 `jknapltx` 里；
   `tlmgr install mathrsfs` 直接报 "not present in repository"，用 `tlmgr search --file` 才查得到。
2. **编译顺序**：只跑 `xelatex` 一遍，参考文献全是 `[?]`；必须 `xelatex → bibtex → xelatex → xelatex`。
3. **`-O0` 在等宽字体里像 `-00`**：文本层其实正确（复制出来是 `-O0`），只是 Latin Modern Mono 的 `O` 与 `0` 太像，
   所以把等宽字体换成了 Consolas（加了 `\setmonofont`）。
4. **报错只看第一条**：后面的多半是缺第一个宏包引起的连锁反应，按最后一条去补包会白跑。
