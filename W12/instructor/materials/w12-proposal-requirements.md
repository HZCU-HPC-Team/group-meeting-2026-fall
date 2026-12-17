# W12 · Proposal 要求与规范

对象：全体 ｜ 日期：2026-12-17 ｜ 讲师：谢许诺

> 依据：ASC26 预赛官方通知（`W07/instructor/materials/w07-asc2026-problem.pdf`）。
> 下面按 PDF 页序：**原页截图 + 英文原文 + 中文翻译**，逐段对照。
> 译文不是官方译本，仅帮助理解；有出入以英文原文为准。
> 未译：III.3 具身智能世界模型、III.4 数值相对论 AMSS-NCKU 两道 30 分大题（原 PDF 第 4–11 页）。

---

## 速览：整份 proposal 的分值与页数

| 章节 | 内容 | 分值 | 页数上限 |
|---|---|---|---|
| I | 学校超算活动介绍 | 5 | 3 页 |
| II | 团队介绍 | 5 | 5 页 |
| III | 技术方案 | 90 | — |
| └ 1 | AI & HPC 系统设计 | 15 | 15 页 |
| └ 2 | **HPL 与 HPCG 基准测试** | **15** | — |
| └ 3 | 具身智能世界模型优化 | 30 | — |
| └ 4 | 数值相对论 AMSS-NCKU 优化 | 30 | — |

---

## 第 1 页 · 预赛说明、查重、截止时间

![ASC26 预赛通知第 1 页](w12-proposal-orig-p1.png)

### 预赛要交什么

| 英文原文 | 中文翻译 |
|---|---|
| **Preliminary Round: Time to Design, Optimize, and Submit.** | **预赛：设计、优化、提交。** |
| In the ASC26 Preliminary Round, teams are encouraged to give their very best as they tackle the assigned challenges and submit a comprehensive proposal. Your submission should clearly present your cluster design, source code optimization strategies, and output results, demonstrating both technical rigor and creative problem-solving. All proposals, submitted in English, will be carefully and rigorously reviewed by the ASC26 Evaluation Committee, ensuring a fair, transparent, and thorough assessment of every team's work. | 在 ASC26 预赛中，各队应全力以赴完成指定赛题，并提交一份完整的 proposal（方案书）。提交内容应清楚呈现**集群设计、源代码优化策略和输出结果**，体现技术严谨性与创造性解决问题的能力。所有 proposal 须用**英文**提交，由 ASC26 评审委员会认真、严格地评审，确保对每支队伍工作的评估公平、透明、彻底。 |

### 查重

| 英文原文 | 中文翻译 |
|---|---|
| **Important Note:** All submitted proposals will undergo a plagiarism check by the ASC26 Evaluation Committee. If substantial similarities are found between any two submissions, both teams will receive a score of zero. We therefore encourage every team to work independently, to think creatively, and to showcase your own technical abilities and original ideas. Academic integrity is a core value of ASC, and all teams are expected to uphold the highest standards by refraining from any form of plagiarism. | **重要提示：** 所有提交的 proposal 都会由 ASC26 评审委员会查重。若任何两份提交之间被发现实质性相似，**两队都判零分**。因此我们鼓励各队独立工作、独立思考，展示自己的技术能力与原创想法。学术诚信是 ASC 的核心价值，所有队伍都应恪守最高标准，杜绝任何形式的抄袭。 |

### 截止时间

| 英文原文 | 中文翻译 |
|---|---|
| **Important Deadline:** All participating teams must submit the required materials by 24:00 on March 4, 2026 (UTC/GMT +8:00). | **重要截止时间：** 所有参赛队伍必须在 2026 年 3 月 4 日 24:00（UTC/GMT+8）前提交全部所需材料。 |

### 提交方式 a）Proposal Submission（跨第 1–2 页）

| 英文原文 | 中文翻译 |
|---|---|
| **a) Proposal Submission:** Each team is required to submit a proposal that includes a clear and properly structured table of contents. The proposal file must be named using the following format: [University/College Name]_[Contact Person Name] (e.g., ABC_University_John_Doe). The complete proposal must be compiled into one single PDF file and uploaded to the official submission platform at ASC26 website: https://www.asc-events.net/StudentChallenge/ASC26/PreliminarySubmission.php | **a) Proposal 提交：** 每支队伍须提交一份 proposal，内含清晰、结构规范的目录。proposal 文件名须按此格式：`[学校/学院名]_[联系人姓名]`（例：`ABC_University_John_Doe`）。完整 proposal 必须汇总为**一个 PDF 文件**，上传至 ASC26 官网的官方提交平台：https://www.asc-events.net/StudentChallenge/ASC26/PreliminarySubmission.php |

---

## 第 2 页 · 提交方式（续）、附件、Appendix A

![ASC26 预赛通知第 2 页](w12-proposal-orig-p2.png)

### 附件 b）Additional Materials

| 英文原文 | 中文翻译 |
|---|---|
| **b) Additional Materials:** All supplementary materials must be compressed into a single file and named using the following convention: [University/College Name]_[Contact Person Name]. The compressed file must contain no fewer than four folders, structured as specified in Appendix A. The compressed file must be uploaded to the designated FTP server. Access details, including the FTP address, will be provided to teams via email at a later date. | **b) 附加材料：** 所有补充材料必须压缩成**一个文件**，命名沿用上述格式：`[学校/学院名]_[联系人姓名]`。压缩包内**至少要有四个文件夹**，结构按 Appendix A 的规定。压缩包须上传到指定的 FTP 服务器；包括 FTP 地址在内的访问信息，稍后通过邮件发给各队。 |
| 四个文件夹：<br>• Output files of HPL<br>• Output files of HPCG<br>• Required files of Embodied World Model<br>• Required files of AMSS-NCKU | • HPL 的输出结果<br>• HPCG 的输出结果<br>• 具身智能世界模型（Embodied World Model）所需文件<br>• AMSS-NCKU 所需文件 |

### 提交确认 c）Submission Confirmation and Support

| 英文原文 | 中文翻译 |
|---|---|
| **c) Submission Confirmation and Support:** All required materials must be completed and submitted by the specified deadline and in full compliance with the submission guidelines. Submissions that are incomplete, improperly formatted, or submitted after the deadline will not be evaluated and will receive no score. A confirmation email will be sent shortly after all required materials have been successfully received. For further inquiries or assistance, please contact: | **c) 提交确认与支持：** 所有规定材料必须在截止时间前提交完毕，并完全符合提交规范。材料不完整、格式不符或逾期提交的，**不予评审、记零分**。所有材料收到后不久会发一封确认邮件。如需进一步咨询或帮助，请联系： |
| Technical Support: techsupport@asc-events.org<br>General Information: info@asc-events.org<br>Press: media@asc-events.org | 技术支持：techsupport@asc-events.org<br>一般信息：info@asc-events.org<br>媒体：media@asc-events.org |

### Appendix A：Proposal 要求

| 英文原文 | 中文翻译 |
|---|---|
| **Appendix A: Proposal Requirements.** | **附录 A：Proposal 要求** |
| **I. Introduction to the university's activities in supercomputing (5 points)**<br>1. Supercomputing-related hardware and software platforms. 2. Supercomputing-related courses, training programs, and interest groups. 3. Supercomputing-related research and applications. 4. A brief description of up to two key achievements in supercomputing research 5. This section should be no more than 3 pages in length. | **I. 学校超算活动介绍（5 分）**<br>1. 超算相关的软硬件平台。2. 超算相关课程、培训项目与兴趣小组。3. 超算相关研究与应用。4. 简要介绍最多两项超算研究的代表性成果。5. 本节不超过 3 页。 |
| **II. Team introduction (5 points)**<br>1. A brief description of the team setup. 2. Introduction and photo of each member, including group photos of the team. | **II. 团队介绍（5 分）**<br>1. 队伍构成的简要说明。2. 每位成员的介绍与照片，以及团队合影。 |

---

## 第 3 页 · 团队介绍（续）、III.1 集群设计

![ASC26 预赛通知第 3 页](w12-proposal-orig-p3.png)

| 英文原文 | 中文翻译 |
|---|---|
| 3. Team motto or catchphrase. 4. This section should be no more than 5 pages in length. | 3. 团队口号或格言。4. 本节不超过 5 页。 |
| **III. Technical proposal requirements (90 points)** | **III. 技术方案要求（90 分）** |
| **1. Design of AI&HPC system (15 points)**<br>Participating teams are required to submit a theoretical design of an AI and HPC cluster, rather than construct a physical system. The proposed cluster design must comply with the following requirements: | **1. AI 与 HPC 系统设计（15 分）**<br>参赛队伍需提交一份 AI 与 HPC 集群的**理论设计**，而非实际搭建一个物理系统。所提出的集群设计必须满足以下要求： |
| **a) Computing Performance and Power Constraints:** The system must be designed to achieve optimal computing performance. The cluster must consist of no fewer than three compute nodes, with a maximum power consumption of 2,000 W per node and a total power limit of 5,000 W for all cluster components combined. | **a) 计算性能与功耗约束：** 系统设计须实现最优计算性能。集群必须**不少于 3 个计算节点**，**单节点最大功耗 2,000 W**，**所有集群组件合计总功耗上限 5,000 W**。 |
| **b) System Configuration and Architecture Analysis:** Teams must clearly specify the system's hardware and software configurations, as well as the interconnection architecture. The proposal must include a description of power consumption, an evaluation of system performance, and an analysis of the advantages and limitations of the proposed architecture. | **b) 系统配置与架构分析：** 各队须清楚说明系统的硬件与软件配置，以及互联架构。proposal 须包含功耗说明、系统性能评估，以及所提架构的优势与局限分析。 |
| **c) Architectural Diagram and Power Consumption Documentation:** This section must include an architectural diagram of the system designed by the team, with the power consumption of each major component clearly indicated within the diagram. The total length of this section must not exceed 15 pages. | **c) 架构图与功耗说明：** 本节须包含队伍所设计系统的架构图，并在图中清楚标明每个主要部件的功耗。本节总篇幅不得超过 15 页。 |

### 参考配置表（第 3 页表格，中文对照）

| 部件 | 名称 | 配置 |
|---|---|---|
| 服务器 | 双路处理器服务器 | CPU：AMD 9755-EPYC 2.7_128C_512M ×2<br>内存：32GB ×24，DDR5，6400 MT/s<br>硬盘：960GB SSD SATA ×1 |
| HCA | NDR400 | NVIDIA MCX75310AAS-NEAT |
| 交换机 | 以太网交换机 | 10/100/1000 MB/s，24 口以太网交换机 |
| 交换机 | NDR-IB 交换机 | NVIDIA Quantum-2 NDR InfiniBand 交换机，64 口 NDR，32 个 OSFP 端口，非网管，P2C 气流（前向） |
| 线缆 | 千兆 CAT6 线 | CAT6 铜缆，蓝色，3 m |
| 线缆 | InfiniBand 线 | InfiniBand NDR 铜缆，OSFP 端口，与所用 InfiniBand 交换机兼容 |

---

## 第 4 页 · 参考配置备注、III.2 HPL 与 HPCG

![ASC26 预赛通知第 4 页](w12-proposal-orig-p4.png)

### 参考配置表的备注

| 英文原文 | 中文翻译 |
|---|---|
| (1) The hardware components listed in the table above are provided for reference purposes only. | (1) 上表所列硬件组件仅供参考。 |
| (2) The reference configuration is based on a dual-processor server architecture that supports up to two GPUs. | (2) 参考配置基于双路处理器服务器架构，最多支持 2 块 GPU。 |
| (3) The hardware configuration used during the ASC26 Competition Finals may differ from the reference configuration listed in the table above. | (3) ASC26 决赛使用的硬件配置可能与上表不同。 |
| (4) The sponsors of the ASC26 Finals will provide AMD W7900D GPUs for use by all participating teams. Additionally, in the preliminary stage, a remote testing platform equipped with AMD W7900D GPUs will be made available. The login information will be sent to all participants via email at a later time. | (4) ASC26 决赛赞助方将为所有参赛队提供 AMD W7900D GPU。另外，预赛阶段会提供一个配备 AMD W7900D GPU 的远程测试平台，登录信息稍后通过邮件发给所有参赛者。 |

### 2. HPL 与 HPCG 基准测试（15 分）

| 英文原文 | 中文翻译 |
|---|---|
| **2. HPL and HPCG Benchmarks (15 points)** | **2. HPL 与 HPCG 基准测试（15 分）** |
| The proposal must include a detailed description of the software environment, including but not limited to the operating system, compiler, mathematical libraries, MPI implementation, and software versions. Teams must also describe their performance optimization and testing methodologies, performance measurement approaches, and problem identification and solution analysis. An in-depth analysis of the HPL and HPCG algorithms, including discussion of the relevant source code implementations, will be considered a strong advantage in the evaluation process. | proposal 必须详细描述软件环境，包括但不限于**操作系统、编译器、数学库、MPI 实现及软件版本**。各队还须描述**性能优化与测试方法、性能测量方法，以及问题识别与解决分析**。**对 HPL 和 HPCG 算法做深入分析（包括相关源码实现的讨论），在评审中会被视为一项明显优势。** |
| Download the HPL software at: http://www.netlib.org/benchmark/hpl/<br>Download the HPCG software at: https://github.com/hpcg-benchmark/hpcg | HPL 源码下载：http://www.netlib.org/benchmark/hpl/<br>HPCG 源码下载：https://github.com/hpcg-benchmark/hpcg |
| Teams are strongly encouraged to perform verification and performance optimization of the HPL and HPCG benchmarks on x86 CPU and data center GPU platforms. If alternative hardware platforms are used, teams may submit the corresponding performance analysis and results, provided that these materials clearly demonstrate adequate performance. | 强烈建议各队在 **x86 CPU 和数据中心 GPU** 平台上完成 HPL 与 HPCG 的验证和性能优化。如使用其他硬件平台，可提交相应的性能分析与结果，但材料须能清楚证明性能达标。 |
| The output results of HPL and HPCG must be saved in directories named "HPL" and "HPCG", respectively, and uploaded to the designated FTP server as part of the submission materials. | HPL 和 HPCG 的输出结果必须分别保存在名为 **`HPL`** 和 **`HPCG`** 的目录里，作为提交材料上传到指定的 FTP 服务器。 |

---

## 写 proposal 时的三条提醒

1. **不是抄参数表。** 每个数字后面都要有「为什么」和「怎么测出来的」。
2. **对照 III.2 的五点逐条写。** 少一项少一块分；「算法与源码分析」最容易忽略，却是加分项。
3. **以事实为准。** 没跑通就写没跑通，报错和排查也是内容；不要编数据。
