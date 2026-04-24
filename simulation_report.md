# 临界半径计算
## 白贾其 2501110313

## 1. 问题提出

某国家目前浓缩铀的丰度为 60%（即 U-235 的质量与 U-238 的质量之比为 60:40，假设铀材料密度为 19 g/cm³），模拟计算这种材料构成的球形靶体在半径尺寸 <i>R</i> 为多大时可以达到临界，或者尺寸足够大时是否可以达到临界。

本文中的临界判据采用：<i>N(t)</i> ≈ exp(<i>kt</i>)。

其中 <i>k</i> 为指定时间区间内对平均中子数时间曲线进行指数拟合得到的增长率：

- <i>k</i> < 0：平均中子数衰减，系统次临界。
- <i>k</i> = 0：平均中子数基本保持不变，系统近似临界。
- <i>k</i> > 0：平均中子数增长，系统超临界。

## 2. 模拟方法

### 2.1 几何与材料

模拟几何为真空世界体中的单个均匀铀球：

- 世界体材料：`Galactic`，近真空环境。
- 靶体形状：球形。
- 靶体材料：`EnrichedU`。
- 靶体密度：19 g/cm³。
- 靶体半径：通过 `/detector/targetRadius` 扫描设置。
- U-235 与 U-238 比例：按 60% 与 40% 设置。

### 2.2 初级粒子源

每个 event 发射 1 个热中子：

- 粒子类型：`neutron`
- 初始能量：0.0253 eV
- 初始位置：在铀球体积内均匀随机抽样
- 初始方向：各向同性随机抽样
- 初始时间：0 ns

### 2.3 物理模型

主程序使用 Geant4 物理列表 `QGSP_BIC_HP`，并注册 `G4StepLimiterPhysics`。程序同时启用高精度粒子模型中的裂变碎片产生：

```cpp
G4ParticleHPManager::GetInstance()->SetProduceFissionFragments(true);
```

该设置用于追踪热中子在铀球中的散射、俘获、裂变以及裂变次级中子的产生。

### 2.4 统计量与临界判据

程序在每个 event 内记录中子出生和死亡时间，用差分数组重建每个时间 bin 的中子总数：

```text
eventID, time, neutronPopulation
```

随后对所有 event 求平均，得到平均中子人口曲线 <i>&lt;N(t)&gt;</i>。

若 <i>&lt;N(t)&gt;</i> 随时间衰减，则说明中子链式过程不能自持；若随时间保持平坦，则接近临界；若随时间增长，则说明系统已经进入超临界趋势。

本报告对细扫描结果在 300-700 ns 区间进行指数斜率拟合，得到不同半径对应的 <i>k</i>，再对 <i>k(R)</i> 做线性拟合。临界半径由 <i>k</i> = 0 的交点给出。

## 3. 模拟参数

宏文件设置为：

```text
/detector/targetRadius 11.2 cm
/detector/maxGlobalTime 1000 ns
/detector/maxNeutronCount 100000
/gun/particle neutron
/gun/energy 0.025 eV
/gun/number 1
/run/beamOn 1000000
```
修改半径实现不同半径的结果输出


## 4. 模拟结果

### 4.1 粗扫描结果

粗扫描比较了 8 cm 到 11.5 cm 的平均中子数时间演化。结果显示：

- 8 cm、9 cm、10 cm 时，平均中子数随时间明显衰减，属于次临界状态。
- 半径增大后，泄漏减少，裂变链式过程增强。
- 到 11.0-11.5 cm 区间时，曲线已经从衰减逐渐过渡到增长，说明临界半径位于该细扫描区间内。

粗扫描图见：

<img src="volume_8_11p5.png" alt="粗扫描结果" width="720">

### 4.2 细扫描结果

细扫描在 11.0-11.5 cm 之间以 0.1 cm 步长进行。对每个半径的时间曲线在 300-700 ns 区间拟合指数斜率 <i>k</i>，得到：

| 半径 <i>R</i> (cm) | 斜率 <i>k</i> (1/ns) |
|---:|---:|
| 11.0 | -3.5089e-05 |
| 11.1 | -2.1266e-05 |
| 11.2 | -1.7923e-06 |
| 11.3 | 1.3994e-05 |
| 11.4 | 2.6685e-05 |
| 11.5 | 4.6036e-05 |

结果表明：

- <i>R</i> = 11.0 cm 和 11.1 cm 时，<i>k</i> < 0，仍为次临界。
- <i>R</i> = 11.2 cm 时，<i>k</i> 非常接近 0，系统接近临界。
- <i>R</i> ≥ 11.3 cm 时，<i>k</i> > 0，平均中子数开始增长，表现为超临界趋势。

细扫描图见：

<img src="volume_11p0_11p5.png" alt="细扫描结果" width="720">

### 4.3 临界半径拟合

对斜率与半径做线性拟合：

<i>k</i> = <i>aR</i> + <i>b</i>

最小二乘拟合结果为：

<i>a</i> = 7.57536e-05 1/(ns·cm)

<i>b</i> = -0.000848791 1/ns

<i>R</i><sup>2</sup> ≈ 0.999

令 <i>k</i> = 0 得到临界半径：

<i>R<sub>c</sub></i> = -<i>b</i> / <i>a</i>

<i>R<sub>c</sub></i> = 0.000848791 / 7.57536e-05 ≈ 11.205 cm

斜率拟合图见：

<img src="slope.png" alt="斜率拟合结果" width="720">

## 5. 结论

在当前 Geant4 模型、材料密度、物理列表、源项设置和拟合判据下，60% 丰度铀球的临界半径估计为：

<i>R<sub>c</sub></i> ≈ 11.205 cm

因此：

- 当 <i>R</i> < 11.2 cm 左右时，系统整体表现为次临界，中子数随时间衰减。
- 当 <i>R</i> ≈ 11.2 cm 时，系统接近临界。
- 当 <i>R</i> > 11.2 cm，特别是 <i>R</i> ≥ 11.3 cm 时，平均中子数呈增长趋势，说明尺寸足够大时可以达到并超过临界。

该结果是基于有限时间窗 300-700 ns、有限事件数以及当前 Geant4 物理模型得到的数值估计。

## 6. 与 MCNP5 结果对比

### 6.1 MCNP5 文档结果

MCNP5 的临界体积计算采用 KCODE 方法，以有效增殖因子 <i>k<sub>eff</sub></i> = 1 作为临界判据。保留扫描结果给出的临界区间为：

| 半径 <i>R</i> (cm) | MCNP5 <i>k<sub>eff</sub></i> |
|---:|---:|
| 11.268 | 0.99910 ± 0.00058 |
| 11.270 | 1.00037 ± 0.00052 |

对上述两个点线性插值得到：

MCNP5 临界半径 <i>R<sub>c</sub></i> ≈ 11.2694 cm。

MCNP5 临界体积 <i>V<sub>c</sub></i> ≈ 5995.1 cm³。

### 6.2 数值对比

本 Geant4 时间方法结果为：

Geant4 时间斜率法得到 <i>R<sub>c</sub></i> ≈ 11.205 cm，对应球体体积 <i>V<sub>c</sub></i> ≈ 5892.8 cm³。

与 MCNP5 KCODE 结果比较：

| 项目 | Geant4 时间斜率法 | MCNP5 KCODE 法 | 差异 |
|---|---:|---:|---:|
| 临界半径 <i>R<sub>c</sub></i> | 11.205 cm | 11.2694 cm | 0.0644 cm |
| 临界体积 <i>V<sub>c</sub></i> | 5892.8 cm³ | 5995.1 cm³ | 102.3 cm³ |
| 相对半径差异 | - | - | 约 0.571% |
| 相对体积差异 | - | - | 约 1.706% |

两个程序得到的临界半径非常接近，差异小于 0.1 cm，相对半径差异约为 0.571%。这说明当前 Geant4 时间斜率法给出的临界半径与 MCNP5 KCODE 临界计算在数量级和趋势上是一致的。

### 6.3 方法差异解释

两套结果不完全相同是合理的，主要原因包括：

1. 临界判据不同：MCNP5 KCODE 直接求解 <i>k<sub>eff</sub></i>，而本 Geant4 模拟通过有限时间窗内 <i>&lt;N(t)&gt;</i> 的指数斜率 <i>k</i> 外推临界点。
2. 拟合区间不同：本报告使用 300-700 ns 的时间段拟合斜率，临界半径会受到时间窗选择影响。
3. 统计对象不同：Geant4 记录中子出生/死亡后的整数中子人口；MCNP5 临界体积结果则来自 KCODE 计算。
4. 物理库和程序实现不同：两者使用的核数据处理、裂变次级粒子处理和输运细节不完全相同。

综合来看，Geant4 时间方法给出的 <i>R<sub>c</sub></i> ≈ 11.205 cm 与 MCNP5 的结果相差很小，支持“该 60% 丰度铀球在半径约 11.2-11.3 cm 时达到临界”的结论。

## 7. 重要代码

### 7.1 材料定义

文件：`src/B3DetectorConstruction.cc`

```cpp
auto* U235 = new G4Isotope("U235", 92, 235, 235.0439299*g/mole);
auto* U238 = new G4Isotope("U238", 92, 238, 238.0507882*g/mole);

auto* enrichedU = new G4Element("EnrichedUElement", "U", 2);
enrichedU->AddIsotope(U235, 60.*perCent);
enrichedU->AddIsotope(U238, 40.*perCent);

auto* uraniumMetal = new G4Material("EnrichedU", 19.*g/cm3, 1);
uraniumMetal->AddElement(enrichedU, 100.*perCent);
```

### 7.2 球形靶体构造

文件：`src/B3DetectorConstruction.cc`

```cpp
G4Orb* solidTarget = new G4Orb("Target", fTargetRadius);

G4LogicalVolume* logicTarget =
  new G4LogicalVolume(solidTarget,
                      uranium_mat,
                      "TargetLV");
```

### 7.3 热中子源抽样

文件：`src/B3PrimaryGeneratorAction.cc`

```cpp
const auto sourceRadius = B3DetectorConstruction::GetCurrentTargetRadius();
const auto radius = sourceRadius * std::cbrt(G4UniformRand());

fParticleGun->SetParticlePosition(G4ThreeVector(
  radius * sinThetaForPosition * std::cos(phiForPosition),
  radius * sinThetaForPosition * std::sin(phiForPosition),
  radius * muForPosition));

fParticleGun->SetParticleEnergy(0.0253*eV);
```

这里使用 `cbrt(G4UniformRand())` 保证初级中子在球体体积内均匀分布。

### 7.4 中子数目统计

文件：`src/B3StackingAction.cc`

`B3StackingAction` 是本模拟中最关键的统计模块。它不直接计算 <i>k<sub>eff</sub></i>，而是在每个 event 内记录中子 track 的出生和死亡时间，再重建时间序列 <i>N(t)</i>。

事件开始时，程序根据最大模拟时间建立 1 ns 时间分箱，并清空差分数组：

```cpp
void B3StackingAction::BeginEvent()
{
  const auto* event = G4EventManager::GetEventManager()->GetConstCurrentEvent();
  sCurrentEventID = event ? event->GetEventID() : -1;
  sEventFissionNeutronCount = 0;

  const auto maxGlobalTime = B3DetectorConstruction::GetMaxGlobalTime();
  sBinWidth = 1.0 * ns;
  sNumberOfBins = std::max<G4int>(
    1,
    static_cast<G4int>(std::ceil(maxGlobalTime / sBinWidth)) + 1);

  sDifferenceArray.assign(sNumberOfBins + 2, 0);
}
```

每当一个新的中子 track 被创建，就在对应时间 bin 处加一；当中子 track 终止时，在对应时间 bin 处减一：

```cpp
void B3StackingAction::RegisterBirth(G4double birthTime)
{
  const G4int bin = TimeToBin(birthTime);
  if (bin >= 0 && bin < static_cast<G4int>(sDifferenceArray.size())) {
    sDifferenceArray[bin] += 1;
  }
}

void B3StackingAction::RegisterDeath(G4double deathTime)
{
  const G4int bin = TimeToBin(deathTime);
  if (bin >= 0 && bin < static_cast<G4int>(sDifferenceArray.size())) {
    sDifferenceArray[bin] -= 1;
  }
}
```

事件结束时，对差分数组做和，恢复该 event 中每个时间 bin 的中子总人口，并写入 ROOT ntuple：

```cpp
void B3StackingAction::FinalizeEvent()
{
  if (sDifferenceArray.empty()) {
    return;
  }

  std::vector<G4int> population(sNumberOfBins + 1);
  G4int current = 0;
  G4int lastNonZeroBin = -1;

  for (G4int bin = 0; bin <= sNumberOfBins; ++bin) {
    current += sDifferenceArray[bin];
    population[bin] = current;
    if (current != 0) {
      lastNonZeroBin = bin;
    }
  }

  auto* analysisManager = G4AnalysisManager::Instance();
  for (G4int bin = 0; bin <= lastNonZeroBin; ++bin) {
    analysisManager->FillNtupleIColumn(0, sCurrentEventID);
    analysisManager->FillNtupleDColumn(1, bin * sBinWidth / ns);
    analysisManager->FillNtupleIColumn(2, population[bin]);
    analysisManager->AddNtupleRow();
  }
}
```

中子 track 的分类函数负责登记新生中子，同时识别裂变产生的中子，并在超过 `/detector/maxNeutronCount` 时终止当前 event，避免极端链式裂变事件导致运行失控：

```cpp
G4ClassificationOfNewTrack
B3StackingAction::ClassifyNewTrack(const G4Track* track)
{
  const G4double trackGlobalTime = track->GetGlobalTime();

  if (track->GetDefinition() == G4Neutron::Neutron()) {
    if (trackGlobalTime > B3DetectorConstruction::GetMaxGlobalTime()) {
      G4EventManager::GetEventManager()->AbortCurrentEvent();
      return fKill;
    }

    RegisterBirth(trackGlobalTime);

    const auto* creatorProcess = track->GetCreatorProcess();
    const G4bool isFissionNeutron =
      track->GetParentID() != 0 &&
      creatorProcess &&
      creatorProcess->GetProcessType() == fHadronic &&
      creatorProcess->GetProcessSubType() == fFission;

    if (isFissionNeutron) {
      ++sEventFissionNeutronCount;
      const G4int maxNeutronCount =
        B3DetectorConstruction::GetMaxNeutronCount();
      if (maxNeutronCount > 0 &&
          sEventFissionNeutronCount > maxNeutronCount) {
        G4EventManager::GetEventManager()->AbortCurrentEvent();
        return fKill;
      }
    }
  }

  if (track->GetParentID() == 0) return fUrgent;
  if (track->GetDefinition() == G4NeutrinoE::NeutrinoE()) return fKill;
  return fUrgent;
}
```

本次中子统计没有简单地按 track 总数累加，而是统计某一时间段内真实存在的中子数。程序使用“出生加一、死亡减一”的差分数组记录中子数目变化，再在 event 结束时重建 <i>N(t)</i>。后续对所有 event 的 <i>N(t)</i> 求平均，并在指定时间范围内拟合指数斜率 <i>k</i>，得到临界半径估计。

### 7.5 步进控制

文件：`src/B3SteppingAction.cc`

`B3SteppingAction` 与 `B3StackingAction` 配合使用。`StackingAction` 负责登记中子出生，而 `SteppingAction` 在每一步检查中子 track 状态：如果中子已经被终止，就把该时刻登记为死亡时间；如果 track 的全局时间超过宏命令设置的最大时间，则主动终止该 track。

```cpp
void B3SteppingAction::UserSteppingAction(const G4Step* step)
{
  auto* track = step->GetTrack();
  if (!track) {
    return;
  }

  if (track->GetDefinition() == G4Neutron::Neutron()) {
    const auto status = track->GetTrackStatus();
    if (status == fStopAndKill || status == fKillTrackAndSecondaries) {
      B3StackingAction::RegisterDeath(track->GetGlobalTime());
    }
  }

  if (track->GetGlobalTime() > B3DetectorConstruction::GetMaxGlobalTime()) {
    track->SetTrackStatus(fStopAndKill);
  }
}
```

这段代码的作用是保证 <i>N(t)</i> 统计中既有中子的出生，也有中子的死亡。若只记录 `ClassifyNewTrack()` 中的新生中子而不在 `SteppingAction` 中登记死亡，中子数会持续累加，无法代表某一时刻真实存在的中子人口。

### 7.6 ROOT 输出结构

文件：`src/B3aRunAction.cc`

```cpp
analysisManager->CreateNtuple("neutrons", "Neutron population N(t)");
analysisManager->CreateNtupleIColumn("eventID");
analysisManager->CreateNtupleDColumn("time");
analysisManager->CreateNtupleIColumn("neutronPopulation");
analysisManager->FinishNtuple();
```

输出文件名为：

```text
neutron_population.root
```

## 8. 局限性与后续改进

1. 当前材料组成按代码中的同位素比例设置，严格质量比实现可进一步修正。
2. 当前临界判据基于有限时间段内的平均中子人口指数斜率，未直接计算有效增殖因子 <i>k<sub>eff</sub></i>。
3. 当前几何模型没有反射层、结构材料、温度反馈和材料非均匀性。
4. 结果依赖 Geant4 版本、核数据库、物理列表和随机统计量。
5. 后续可在 11.15-11.25 cm 范围内用更小步长和更多 event 复算，以降低临界半径的不确定度。
