ASC26 HPL & HPCG 中文版 LaTeX 报告编译说明
============================================

目录结构（请保持 figures/ 文件夹与 .tex 文件在同一目录）：
C:\大学\超算\w09\
├── ASC26_W08_HPL_HPCG_调优报告.tex     （完整中文版 LaTeX 源码）
├── README_编译说明.txt                  （本说明文件）
└── figures/                             （5 张 300-DPI 高清配图）
    ├── fig1_hardware_numa_topology.png
    ├── fig2_four_benchmarks_overview.png
    ├── fig3_cpu_hpl_evolution_and_ablation.png
    ├── fig4_cpu_hpcg_bandwidth_and_sweep.png
    └── fig5_gpu_boundary_and_hpcg_opt.png

方式一：使用 Overleaf 在线编译（推荐，免装环境）
--------------------------------------------
1. 将 C:\大学\超算\w09 整个文件夹压缩成 w09.zip。
2. 登录 https://www.overleaf.com -> 点击 New Project -> Upload Project，上传 w09.zip。
3. 【关键一步】点击左上角 Menu -> Compiler（编译器） -> 选择「XeLaTeX」。
   （因为使用了中文宏包 ctexart，必须用 XeLaTeX，不要用 pdfLaTeX。）
4. 点击绿色「Recompile」按钮即可一键生成高清 PDF 并下载。

方式二：本机 TeX Live / MiKTeX 编译
--------------------------------------------
在 C:\大学\超算\w09 目录下执行两次（第二次用于生成目录与交叉引用）：
  xelatex ASC26_W08_HPL_HPCG_调优报告.tex
  xelatex ASC26_W08_HPL_HPCG_调优报告.tex

注意事项：
--------------------------------------------
- 源码仅使用了 TeX Live / Overleaf 标配宏包及 ctexart 默认字体，不会出现缺字体报错。
- 后续提交 ASC26 正式预赛方案时，按官方要求需提交英文版 PDF；如需将该份报告转为全英文正式提交版，随时通知即可。
