# B3a Geant4 Project Notes

## 0. 文档分工

为避免重复，当前目录的 Markdown 文档按以下职责使用：

- `README.md`
  - 只说明当前 Geant4 工程的目标、实现、目录结构和运行入口。
- `SESSION_RULES.md`
  - 只说明适用于任意 Geant4 工程的工作流程、修改规则和 Git 协作方式。
- `DATA_RULES.md`
  - 只说明结果文件、日志文件和归档文件的命名与保存规则。
- `CHANGELOG.md`
  - 只记录重要变更，不重复写完整使用说明。
- `.gitignore`
  - 只定义默认不进入版本管理的构建产物、日志和临时结果。
- `simulation_report.md`
  - 只记录本项目的物理问题、方法、结果和分析结论。

## 1. 项目用途

该目录是基于 Geant4 `exampleB3a` 修改得到的中子输运与裂变链式过程模拟工程。

当前实现的核心目标是：

- 在一个球形富集铀靶体中发射热中子。
- 使用 `QGSP_BIC_HP` 高精度中子物理过程追踪中子、裂变及次级粒子产生。
- 统计每个事件中中子数随时间变化的离散序列 `N(t)`。
- 将结果输出到 ROOT 文件，便于后处理和比较不同靶球半径下的行为。

这套实现已经不再是原始 B3 示例中的医学探测器逻辑，而是一个围绕富集铀球中子增殖行为开展的仿真模型。

## 2. 当前物理模型与程序行为

### 2.1 几何与材料

- 世界体：`Galactic`，近真空环境。
- 靶体：球形 `EnrichedU`。
- 靶材组成：60% U-235 + 40% U-238。
- 靶材密度：`19 g/cm3`。
- 靶球半径可通过宏命令动态设置。

### 2.2 粒子源

- 初级粒子：`neutron`。
- 初级能量：`0.0253 eV`，对应热中子量级。
- 初级中子位置：在铀球体积内均匀随机抽样。
- 初级中子方向：各向同性随机抽样。
- 每个 event 默认发射 `1` 个中子。

### 2.3 物理过程

- 主程序实际使用 `QGSP_BIC_HP`。
- 附加 `G4StepLimiterPhysics`。
- 启用 `G4ParticleHPManager::SetProduceFissionFragments(true)`。
- 目录中保留了自定义 `B3PhysicsList`，但当前主程序未使用它。

### 2.4 时间统计逻辑

- 每个事件开始时建立按 `1 ns` 分箱的时间数组。
- 每当新的中子 track 被创建时，记录一次“出生”。
- 每当中子 track 终止时，记录一次“死亡”。
- 用差分数组恢复各时间 bin 的中子总人口 `neutronPopulation`。
- 输出字段包括：
  - `eventID`
  - `time`
  - `neutronPopulation`

### 2.5 运行限制

可通过宏命令设置以下限制：

- `/detector/targetRadius`
- `/detector/maxGlobalTime`
- `/detector/maxNeutronCount`

用途如下：

- `targetRadius`：调整球形铀靶半径。
- `maxGlobalTime`：限制粒子追踪最大全局时间。
- `maxNeutronCount`：限制单事件内裂变产生的中子数量，避免极端事件失控。

## 3. 目录结构与文件功能

### 3.1 根目录文件

- `exampleB3a.cc`
  - 程序入口。
  - 创建 Geant4 RunManager。
  - 注册几何、物理和用户动作。
  - 处理批处理宏或可视化交互模式。

- `CMakeLists.txt`
  - CMake 构建配置。
  - 查找 Geant4 依赖。
  - 编译 `exampleB3a`。
  - 将宏文件复制到 `build/`。

- `GNUmakefile`
  - 旧式 Geant4/Make 构建入口。
  - 当前主要构建方式仍建议使用 CMake。

- `run1.mac`
  - 批处理运行脚本。
  - 当前配置为 `12 cm` 铀球，`1000 ns` 时间上限，`1000` 个事件。

- `run2.mac`
  - 批处理运行脚本。
  - 当前配置为 `13 cm` 铀球，适合与 `run1.mac` 做对比。

- `test_neutron.mac`
  - 快速功能测试脚本。
  - 事件数较少，适合检查 `N(t)` 输出逻辑。

- `init_vis.mac`
  - 交互式运行初始化脚本。
  - 负责 UI、run 初始化和可视化脚本加载。

- `vis.mac`
  - 可视化设置脚本。
  - 配置 OpenGL 显示、轨迹显示等。

- `exampleB3.in`
  - Geant4 示例原始输入文件，主要作为参考保留。

- `exampleB3.out`
  - 示例输出参考文件，主要作为参考保留。

- `simulation_report.md`
  - 60% 丰度铀球临界半径模拟报告。
  - 汇总问题提出、模拟方法、粗扫描与细扫描结果、临界半径拟合和关键代码。

- `.codex`
  - 当前目录中的占位文件，不参与模拟逻辑。

- `scan_macros/`
  - 存放批量扫描专用宏文件。
  - 当前包含 `11.0 cm` 到 `11.5 cm`、步长 `0.1 cm` 的扫描宏，均基于 `run1.mac` 风格且不启用 Wendt 模型。

- `scripts/`
  - 存放批处理和辅助执行脚本。
  - `start_scan_11cm_to_11p5cm.sh` 用 `nohup + setsid` 脱离当前终端启动扫描。
  - `clean_scan_11cm_to_11p5cm_state.sh` 用于清理陈旧状态并归档中断残留结果。

- `logs/`
  - 存放后台运行日志、状态文件、PID 文件和当前扫描半径记录。

### 3.2 `include/` 头文件

- `B3DetectorConstruction.hh`
  - 定义几何、材料、目标半径、时间上限、中子数上限接口。

- `B3DetectorMessenger.hh`
  - 定义 `/detector/` 宏命令接口。

- `B3PrimaryGeneratorAction.hh`
  - 定义热中子粒子源。

- `B3StackingAction.hh`
  - 定义中子出生/死亡时间统计与事件级中子人口计算接口。

- `B3SteppingAction.hh`
  - 定义步进时的中子终止与时间上限控制逻辑。

- `B3aEventAction.hh`
  - 定义事件开始和结束时的统计初始化与收尾。

- `B3aRunAction.hh`
  - 定义 ROOT 输出文件和 ntuple 的 run 级操作。

- `B3aActionInitialization.hh`
  - 汇总注册所有用户动作类。

- `B3Analysis.hh`
  - 选择 Geant4 analysis 后端，当前使用 `g4root`。

- `B3PhysicsList.hh`
  - 保留的自定义物理列表示例头文件，当前主程序未使用。

### 3.3 `src/` 源文件

- `B3DetectorConstruction.cc`
  - 实现世界体与富集铀球几何。
  - 实现材料定义与几何重建。

- `B3DetectorMessenger.cc`
  - 实现可调宏命令与参数写入。

- `B3PrimaryGeneratorAction.cc`
  - 实现热中子随机位置与随机方向发射。

- `B3StackingAction.cc`
  - 实现中子出生登记、裂变中子计数、事件提前终止与 `N(t)` 重建。

- `B3SteppingAction.cc`
  - 实现中子死亡登记和超时轨迹终止。

- `B3aEventAction.cc`
  - 事件开始时调用 `BeginEvent()`，结束时调用 `FinalizeEvent()`。

- `B3aRunAction.cc`
  - 创建并写出 `neutron_population.root`。

- `B3aActionInitialization.cc`
  - 注册 Run/Event/Primary/Stacking/Stepping 动作。

- `B3PhysicsList.cc`
  - 保留的自定义物理列表示例实现，当前未被 `main` 使用。

### 3.4 `build/` 目录

该目录是构建输出目录，通常包含：

- `exampleB3a`
  - 编译后的可执行程序。

- `neutron_population.root`
  - 最近一次在 `build/` 下运行时生成的 ROOT 输出文件。

- `process.C`
  - ROOT 宏脚本，通常用于后处理或绘图。

- `CMakeCache.txt`、`CMakeFiles/`、`Makefile` 等
  - CMake 构建生成物。

- 宏文件副本
  - 与根目录同名的 `.mac` 文件副本，便于直接在 `build/` 中运行。

### 3.5 `run_time/` 目录

该目录用于保存不同参数条件下的历史 ROOT 结果文件，例如：

- `neutron_population_8cm.root`
- `neutron_population_9cm.root`
- `neutron_population_10cm.root`
- `neutron_population_11cm.root`
- `neutron_population_11p5cm.root`

这些文件表明该工程已被用于比较不同靶球半径下的中子人口演化行为。

## 4. 推荐使用方式

### 4.1 构建

常见方式是在 `build/` 中使用 CMake：

```bash
cmake ..
make -j
```

### 4.2 运行

在 `build/` 目录下：

```bash
./exampleB3a run1.mac
./exampleB3a run2.mac
./exampleB3a test_neutron.mac
```

### 4.3 输出结果

默认输出 ROOT 文件名：

```text
neutron_population.root
```

其中 ntuple 名称为：

```text
neutrons
```

字段为：

```text
eventID, time, neutronPopulation
```

## 5. 当前目录中的实现重点

从当前代码可归纳出以下重点：

- 目标对象是球形富集铀体系，而非复杂探测器。
- 输入源是球内随机热中子，而非外部束流照射。
- 关注量是时间相关的中子数变化，而不是沉积能量或剂量。
- 已具备研究不同半径下次临界、接近临界或超临界倾向的基础。

## 6. 本次对话新增与整理内容

本次对话未修改任何 Geant4 模拟逻辑代码，新增的是文档整理工作：

- 新增 `README.md`
  - 说明当前工程用途、目录结构、各文件功能和运行方式。

- 新增 `SESSION_RULES.md`
  - 规定后续对话在开始前应读取哪些文件、结束时如何整理记录。

- 新增 `CHANGELOG.md`
  - 用于持续记录后续重要代码、文档和结构变更。

- 新增 `DATA_RULES.md`
  - 用于规范 ROOT 结果文件的命名、归档和追溯方式。

- 新增 `scan_macros/run_scan_11p0cm.mac` 到 `scan_macros/run_scan_11p5cm.mac`
  - 用于执行 `11.0 cm` 到 `11.5 cm` 的扫描，每点 `1000000` 个事件，不启用 Wendt 模型。

- 新增 `scripts/run_scan_11cm_to_11p5cm.sh`
  - 顺序执行上述扫描宏，将结果归档到 `run_time/`，并把日志写入 `logs/`。
  - 若某个半径的正式结果文件已存在，则自动跳过该半径，可用于中断后的续跑。
  - 运行时会写出状态文件、PID 文件和当前半径文件。
  - 若会话中断或程序失败，会把残留的 `build/neutron_population.root` 归档为带 `_interrupted_partial` 或 `_failed_exit<code>_partial` 标签的结果文件。
- 新增 `scripts/start_scan_11cm_to_11p5cm.sh`
  - 使用 `nohup` 和 `setsid` 在后台启动扫描，断开远程连接后任务继续运行。
  - 启动前会检查现有 `PID` 文件，避免重复启动。

- 新增 `scripts/clean_scan_11cm_to_11p5cm_state.sh`
  - 清理旧的扫描状态文件。
  - 将 `build/` 中遗留的未归档输出转移到 `run_time/` 并标记为中断部分结果。

## 7. 已识别的注意事项

- `run1.mac` 中注释写的是 “10 cm”，但实际参数是 `12 cm`。
- `B3PhysicsList` 仍保留在工程中，但当前程序入口未使用它。
- `build/` 和 `run_time/` 下已有较大的 ROOT 文件，后续管理时应避免重复堆积无说明的数据文件。
- 当前环境中 `git` 命令不可用，因此本次未通过版本控制命令核对修改状态。

## 8. 建议优先阅读顺序

后续继续维护本目录时，建议优先阅读：

1. `README.md`
2. `SESSION_RULES.md`
3. `CHANGELOG.md`
4. `DATA_RULES.md`
5. 与本次任务直接相关的源码和宏文件
