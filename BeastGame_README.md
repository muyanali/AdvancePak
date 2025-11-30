# 神兽来了 - 游戏系统使用指南

## 项目结构

游戏系统代码位于 `Source/AdvancePak/BeastGame/` 目录下：

```
BeastGame/
├── Public/
│   ├── BeastTypes.h              # 神兽数据类型定义
│   ├── BeastDataManager.h        # 神兽数据管理器
│   ├── BeastCollectionManager.h  # 神兽收集管理器
│   ├── BeastBattleSystem.h       # 战斗系统
│   ├── BeastLevelSystem.h        # 关卡系统
│   └── BeastGameManager.h        # 游戏管理器
└── Private/
    ├── BeastDataManager.cpp
    ├── BeastCollectionManager.cpp
    ├── BeastBattleSystem.cpp
    ├── BeastLevelSystem.cpp
    └── BeastGameManager.cpp
```

## 快速开始

### 1. 初始化游戏系统

在游戏开始时，创建并初始化游戏管理器：

```cpp
// 在GameMode或PlayerController中
UBeastGameManager* GameManager = NewObject<UBeastGameManager>(this);
GameManager->Initialize();
```

### 2. 添加神兽到收集

```cpp
// 添加一个神兽（使用默认名称）
GameManager->GetCollectionManager()->AddBeast(1); // 添加ID为1的神兽

// 添加一个神兽（自定义名称）
GameManager->GetCollectionManager()->AddBeast(1, TEXT("我的火焰狮"));
```

### 3. 查看神兽列表

```cpp
TArray<FBeastInstance> AllBeasts = GameManager->GetCollectionManager()->GetAllBeasts();
for (const FBeastInstance& Beast : AllBeasts)
{
    UE_LOG(LogTemp, Warning, TEXT("神兽: %s, 等级: %d"), *Beast.Nickname, Beast.Level);
}
```

### 4. 升级神兽

```cpp
int32 InstanceID = 1; // 神兽实例ID
int32 ExperienceGained = 500; // 获得的经验值
bool bLeveledUp = GameManager->GetCollectionManager()->LevelUpBeast(InstanceID, ExperienceGained);
if (bLeveledUp)
{
    UE_LOG(LogTemp, Warning, TEXT("神兽升级了！"));
}
```

### 5. 进化神兽

```cpp
int32 InstanceID = 1;
if (GameManager->GetCollectionManager()->CanEvolve(InstanceID))
{
    bool bEvolved = GameManager->GetCollectionManager()->EvolveBeast(InstanceID);
    if (bEvolved)
    {
        UE_LOG(LogTemp, Warning, TEXT("神兽进化了！"));
    }
}
```

### 6. 开始战斗

```cpp
// 选择关卡和参战神兽
int32 LevelID = 1; // 关卡ID
TArray<int32> PlayerBeastInstanceIDs = {1, 2}; // 玩家神兽实例ID列表

GameManager->StartBattleFromLevel(LevelID, PlayerBeastInstanceIDs);
```

### 7. 战斗中使用技能

```cpp
UBeastBattleSystem* BattleSystem = GameManager->GetBattleSystem();

// 使用技能（玩家攻击）
// 参数：攻击者索引、技能索引、目标索引、是否玩家攻击
BattleSystem->UseSkill(0, 0, 0, true);

// 普通攻击
BattleSystem->PerformNormalAttack(0, 0, true);
```

### 8. 监听战斗事件

```cpp
// 绑定战斗回合事件
BattleSystem->OnBattleTurnEvent.AddDynamic(this, &AMyGameMode::OnBattleTurn);

// 绑定战斗结果事件
BattleSystem->OnBattleResultEvent.AddDynamic(this, &AMyGameMode::OnBattleResult);

// 实现回调函数
void AMyGameMode::OnBattleTurn(int32 TurnNumber, FString AttackerName, FString ActionDescription)
{
    UE_LOG(LogTemp, Warning, TEXT("回合 %d: %s - %s"), TurnNumber, *AttackerName, *ActionDescription);
}

void AMyGameMode::OnBattleResult(EBattleResult Result, TArray<FBeastInstance> Rewards)
{
    if (Result == EBattleResult::Victory)
    {
        UE_LOG(LogTemp, Warning, TEXT("战斗胜利！"));
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("战斗失败！"));
    }
}
```

### 9. 保存和加载游戏

```cpp
// 保存游戏
GameManager->SaveGame(TEXT("MySaveSlot"));

// 加载游戏
GameManager->LoadGame(TEXT("MySaveSlot"));
```

## 系统功能详解

### 神兽数据系统

`BeastDataManager` 管理所有神兽的基础数据：

- **获取神兽数据**：`GetBeastBaseData(BeastID, OutData)`
- **获取所有神兽**：`GetAllBeastData()`
- **按元素筛选**：`GetBeastsByElement(Element)`
- **按稀有度筛选**：`GetBeastsByRarity(Rarity)`
- **计算属性**：`CalculateBeastAttributes(BaseData, Level, OutAttack, OutDefense, OutHealth, OutSpeed)`

### 神兽收集系统

`BeastCollectionManager` 管理玩家拥有的神兽：

- **添加神兽**：`AddBeast(BeastID, Nickname)`
- **移除神兽**：`RemoveBeast(InstanceID)`
- **获取神兽**：`GetBeastInstance(InstanceID, OutInstance)`
- **升级神兽**：`LevelUpBeast(InstanceID, ExperienceGained)`
- **进化神兽**：`EvolveBeast(InstanceID)`
- **重命名神兽**：`RenameBeast(InstanceID, NewNickname)`

### 战斗系统

`BeastBattleSystem` 处理回合制战斗：

- **开始战斗**：`StartBattle(PlayerBeasts, EnemyBeasts)`
- **使用技能**：`UseSkill(AttackerIndex, SkillIndex, TargetIndex, bIsPlayerAttacking)`
- **普通攻击**：`PerformNormalAttack(AttackerIndex, TargetIndex, bIsPlayerAttacking)`
- **结束回合**：`EndTurn()`
- **检查战斗状态**：`IsBattleOver()`, `GetBattleResult()`

### 关卡系统

`BeastLevelSystem` 管理游戏关卡：

- **获取关卡数据**：`GetLevelData(LevelID, OutData)`
- **解锁关卡**：`UnlockLevel(LevelID)`
- **开始关卡**：`StartLevel(LevelID, OutEnemyBeasts)`
- **完成关卡**：`CompleteLevel(LevelID, bVictory)`

## 数据配置

### 添加新神兽

在 `BeastDataManager::Initialize()` 中添加新神兽数据，或使用 `AddBeastData()` 方法：

```cpp
FBeastBaseData NewBeast;
NewBeast.BeastID = 4;
NewBeast.BeastName = TEXT("新神兽");
NewBeast.Element = EBeastElement::Fire;
NewBeast.Rarity = EBeastRarity::Epic;
// ... 设置其他属性

DataManager->AddBeastData(NewBeast);
```

### 添加新关卡

在 `BeastLevelSystem::Initialize()` 中添加新关卡，或使用 `AddLevelData()` 方法：

```cpp
FLevelData NewLevel;
NewLevel.LevelID = 4;
NewLevel.LevelName = TEXT("新关卡");
NewLevel.Difficulty = ELevelDifficulty::Hard;
// ... 设置敌人和奖励

LevelSystem->AddLevelData(NewLevel);
```

## 蓝图使用

所有系统都支持蓝图调用，可以在蓝图中：

1. 创建 `BeastGameManager` 对象
2. 调用各种管理函数
3. 绑定事件委托
4. 访问神兽和关卡数据

## 注意事项

1. **内存管理**：游戏管理器使用 `NewObject` 创建，会自动管理生命周期
2. **数据持久化**：使用 `SaveGame` 和 `LoadGame` 保存游戏进度
3. **事件绑定**：战斗事件使用动态多播委托，支持蓝图绑定
4. **线程安全**：当前实现不是线程安全的，如需多线程访问请添加同步机制

## 扩展建议

1. **数据表配置**：将神兽和关卡数据移到 DataTable 中，方便策划配置
2. **JSON配置**：实现从JSON文件加载配置数据
3. **UI系统**：使用UMG创建游戏界面
4. **音效系统**：添加战斗音效和背景音乐
5. **特效系统**：添加技能特效和战斗动画

## 示例代码

完整示例请参考 `BeastGameDesign.md` 文档中的使用说明部分。
