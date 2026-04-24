# Changelog

本文件用于记录该目录内的重要变更，重点关注以下内容：

- 模拟逻辑变更
- 几何或物理参数接口变更
- ROOT 输出结构变更
- 宏文件配置变更
- 文档与管理规则更新

建议每次完成一轮可独立说明的工作后，都补一条记录。

## 记录格式

建议按以下模板追加：

```text
## YYYY-MM-DD

### 新增
- ...

### 修改
- ...

### 删除
- ...

### 影响
- 对模拟行为的影响
- 对输出文件的影响
- 对后续兼容性的影响
```

如果某次变更很小，可以只写有内容的部分，不必强行保留空标题。

## 2026-04-24

### 修改
- 重写 `SESSION_RULES.md`
  - 删除与 `B3a` 工程强绑定的细节。
  - 压缩为适用于任意 Geant4 工程的最小工作流规范。
  - 新增与 Git 配合的最小提交和检查流程。
- 重写 `DATA_RULES.md`
  - 删除只适用于当前 `neutron_population.root` 的局部表述。
  - 统一为适用于任意 Geant4 结果文件、日志文件和中断残留文件的命名与归档规则。
- 更新 `README.md`
  - 增加文档分工说明，明确 `README.md`、`SESSION_RULES.md`、`DATA_RULES.md`、`CHANGELOG.md` 和分析报告的职责边界。
- 更新 `SESSION_RULES.md` 与 `DATA_RULES.md`
  - 补充 `.gitignore` 在 Geant4 工程中的职责。
  - 明确 `build/`、`run_time/`、`logs/` 和大型结果文件默认不进入版本管理。

### 新增
- 新增 `.gitignore`
  - 屏蔽 Geant4/CMake 构建产物、ROOT 结果文件、运行日志和常见编辑器临时文件。
  - 补充忽略 `.codex` 占位文件。

### 影响
- 不改变 Geant4 模拟物理行为、宏参数和 ROOT 输出结构。
- 降低文档冗余，使规则更容易迁移到其他 Geant4 工程。

## 2026-04-22

### 删除
- 删除 `build/neutron_population.root`
  - 该文件是最近一次运行的临时输出，且已有对应归档结果。
- 删除 `run_time/` 中两个中断/失败残留 ROOT 文件：
  - `neutron_population_11p2cm_1000ns_1e6_nowendt_failed_partial_2026-04-21.root`
  - `neutron_population_11p0cm_1000ns_1e6_nowendt_interrupted_partial_2026-04-17_004551.root`

### 影响
- 不改变源码、宏文件和正式 CSV/ROOT 结果。
- 释放约 1.9GB 磁盘空间，解决 Markdown 文件保存空间不足的问题。

### 新增
- 新增 `simulation_report.md`
  - 撰写 60% 丰度铀球临界半径 Geant4 模拟报告。
  - 纳入粗扫描图 `volume_8_11p5.png`、细扫描图 `volume_11p0_11p5.png` 和斜率拟合图 `slope.png`。
  - 记录细扫描半径 `11.0-11.5 cm` 的斜率拟合结果，并给出临界半径 `R_c ≈ 11.205 cm`。

### 修改
- 更新 `README.md`，补充 `simulation_report.md` 的文件说明。
- 更新 `simulation_report.md`
  - 读取 `/home/hey/MCNP5` 下相关 Markdown 文档。
  - 新增 Geant4 时间斜率法与 MCNP5 `KCODE` 临界半径结果对比。
  - 记录 MCNP5 结果 `R_c ~= 11.2694 cm`、`V_c ~= 5995.1 cm^3`，并与 Geant4 结果 `R_c ~= 11.205 cm` 对比。
  - 修正报告中图片 HTML 行前多余的 `+` 字符。
  - 扩展重要代码展示中的 `B3StackingAction` 部分，补充事件初始化、差分数组恢复 `N(t)` 和裂变中子限制逻辑。
  - 将报告文件名统一为小写 `simulation_report.md`。
  - 在重要代码展示中新增 `B3SteppingAction` 小节，说明中子死亡登记和最大时间截断逻辑。
  - 统一报告中物理量字母格式，将正文中的 `R`、`k`、`R_c`、`V_c`、`k_eff`、`N(t)` 等改为更符合正式报告习惯的斜体/下标格式。

### 影响
- 不改变 Geant4 模拟源码和已有 ROOT/CSV 结果。
- 新增文档用于汇总现有模拟方法、结果和关键代码。

### 本次会话收尾记录
- 本次主要工作：
  - 阅读并整理现有 `.md` 文档，明确该 Geant4 工程用于 60% 丰度铀球临界半径模拟。
  - 新建并持续完善 `simulation_report.md`，形成完整模拟报告。
  - 将粗扫描图、细扫描图和斜率拟合图纳入报告，并统一图片显示宽度。
  - 根据已有斜率拟合结果写入 Geant4 时间斜率法临界半径 `R_c ≈ 11.205 cm`。
  - 读取 `/home/hey/MCNP5` 下的相关 Markdown 文档，将 MCNP5 `KCODE` 结果与本模拟进行对比。
  - 补充 `B3StackingAction`、`B3SteppingAction`、材料定义、粒子源和 ROOT 输出等关键代码展示。
  - 统一报告中物理量字母格式，使 `R`、`k`、`R_c`、`V_c`、`k_eff`、`N(t)` 等更符合正式报告习惯。
- 受影响文件：
  - `simulation_report.md`
  - `README.md`
  - `CHANGELOG.md`
  - `slope.png`
- 输出与数据文件状态：
  - 未生成新的正式 ROOT/CSV 模拟数据。
  - 重新生成了有效的 `slope.png`，原先该文件为空文件，导致 Markdown 预览无法显示。
  - 删除了 `build/neutron_population.root` 和两个 `run_time/` 中的 `_partial` 中断/失败残留 ROOT 文件，释放约 1.9GB 空间。
- 对模拟结果含义的影响：
  - 未修改 `src/`、`include/`、宏文件或 Geant4 模拟物理逻辑。
  - 报告只整理和解释已有结果，不改变已有 ROOT/CSV 数据含义。
  - 当前报告结论为：Geant4 时间斜率法给出 `R_c ≈ 11.205 cm`；MCNP5 `KCODE` 给出 `R_c ≈ 11.2694 cm`；二者支持临界半径约在 `11.2-11.3 cm`。
- 后续继续工作前建议先看：
  - `README.md`
  - `SESSION_RULES.md`
  - `CHANGELOG.md`
  - `DATA_RULES.md`
  - `simulation_report.md`

## 2026-04-17

### 修改
- 修改 `scripts/run_scan_11cm_to_11p5cm.sh`
  - 若 `run_time/` 中已存在对应半径的正式输出文件，则自动跳过该半径。
  - 重新启动后台扫描时会继续未完成半径，而不是从 `11p0 cm` 重跑全部点位。

### 修改
- 修改 `scripts/run_scan_11cm_to_11p5cm.sh`
  - 新增 `HUP`、`INT`、`TERM` 和 `EXIT` 收尾处理。
  - 运行时写出状态文件、PID 文件和当前扫描半径文件。
  - 在会话中断或程序失败时，自动把残留的 `build/neutron_population.root` 归档为带 `_interrupted_partial` 或 `_failed_exit<code>_partial` 标签的文件。
  - 状态文件现在会记录 `running`、`completed`、`interrupted`、`failed` 及对应半径、退出码和 PID。

- 修改 `README.md`、`DATA_RULES.md` 和 `SESSION_RULES.md`
  - 补充扫描脚本新的状态跟踪与中断归档说明。

### 新增
- 新增 `scripts/start_scan_11cm_to_11p5cm.sh`
  - 使用 `nohup + setsid` 在后台启动扫描，降低 SSH 断开导致任务中止的风险。

- 新增 `scripts/clean_scan_11cm_to_11p5cm_state.sh`
  - 用于清理陈旧状态文件，并归档中断残留的 `build/neutron_population.root`。

### 影响
- 不改变 Geant4 模拟物理行为。
- 扫描任务在 SSH 断开或外部终止时会留下更明确的状态和部分结果说明，减少“假 running”。
- 后续排查后台任务时，应先查看 `logs/scan_11cm_to_11p5cm.status`、`logs/scan_11cm_to_11p5cm.pid` 和 `logs/scan_11cm_to_11p5cm.current`。

## 2026-04-16

### 新增
- 新增 `README.md`
  - 说明当前 Geant4 工程用途、核心实现、目录结构、文件功能和运行方式。

- 新增 `SESSION_RULES.md`
  - 规定后续对话开始前的必读文件、修改记录规则、结束收尾规则和文件管理约定。

- 新增 `CHANGELOG.md`
  - 用于记录后续每次重要改动，便于持续维护。

- 新增 `DATA_RULES.md`
  - 用于规范 `build/` 与 `run_time/` 下 ROOT 结果文件的命名、归档与记录。

- 新增 `scan_macros/run_scan_11p0cm.mac` 到 `scan_macros/run_scan_11p5cm.mac`
  - 以 `run1.mac` 风格配置 `11.0 cm` 到 `11.5 cm` 的扫描宏。
  - 每个半径点运行 `1000000` 个 event。
  - 不启用 Wendt fission model。

- 新增 `scripts/run_scan_11cm_to_11p5cm.sh`
  - 顺序执行扫描宏。
  - 自动把 `build/neutron_population.root` 迁移到 `run_time/`。
  - 将运行日志和状态写入 `logs/`。

### 修改
- 无源码逻辑修改。

### 删除
- 无。

### 影响
- 不改变 Geant4 模拟行为。
- 提高目录可维护性，便于后续继续阅读、修改和归档结果。
- 后续继续工作时，应优先阅读 `README.md` 和 `SESSION_RULES.md`。
