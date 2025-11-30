// Fill out your copyright notice in the Description page of Project Settings.

#include "BeastGame/BeastLevelSystem.h"
#include "BeastGame/BeastDataManager.h"

UBeastLevelSystem::UBeastLevelSystem()
	: DataManager(nullptr)
{
}

void UBeastLevelSystem::Initialize(UBeastDataManager* InDataManager)
{
	DataManager = InDataManager;

	// 初始化一些示例关卡
	// 关卡1：新手教程
	FLevelData TutorialLevel;
	TutorialLevel.LevelID = 1;
	TutorialLevel.LevelName = TEXT("新手训练场");
	TutorialLevel.LevelDescription = TEXT("适合新手练习的简单关卡");
	TutorialLevel.Difficulty = ELevelDifficulty::Easy;
	TutorialLevel.RequiredPlayerLevel = 1;
	TutorialLevel.bIsUnlocked = true;

	// 添加敌人神兽
	FBeastInstance Enemy1;
	Enemy1.BeastID = 2;  // 水灵龟
	Enemy1.Level = 5;
	Enemy1.Nickname = TEXT("训练水灵龟");
	Enemy1.CurrentAttack = 50;
	Enemy1.CurrentDefense = 80;
	Enemy1.CurrentMaxHealth = 500;
	Enemy1.CurrentHealth = 500;
	Enemy1.CurrentSpeed = 40;
	TutorialLevel.EnemyBeasts.Add(Enemy1);

	// 设置奖励
	TutorialLevel.Rewards.Experience = 100;
	TutorialLevel.Rewards.Gold = 50;
	TutorialLevel.Rewards.BeastDropIDs = { 2 };  // 可能掉落水灵龟
	TutorialLevel.Rewards.BeastDropRates = { 0.1f };  // 10%概率

	LevelDataMap.Add(1, TutorialLevel);
	UnlockedLevels.Add(1);

	// 关卡2：火焰试炼
	FLevelData FireLevel;
	FireLevel.LevelID = 2;
	FireLevel.LevelName = TEXT("火焰试炼");
	FireLevel.LevelDescription = TEXT("充满火焰力量的试炼之地");
	FireLevel.Difficulty = ELevelDifficulty::Normal;
	FireLevel.RequiredPlayerLevel = 5;
	FireLevel.bIsUnlocked = false;

	FBeastInstance FireEnemy1;
	FireEnemy1.BeastID = 1;  // 火焰狮
	FireEnemy1.Level = 10;
	FireEnemy1.Nickname = TEXT("火焰守卫");
	FireEnemy1.CurrentAttack = 120;
	FireEnemy1.CurrentDefense = 70;
	FireEnemy1.CurrentMaxHealth = 800;
	FireEnemy1.CurrentHealth = 800;
	FireEnemy1.CurrentSpeed = 90;
	FireLevel.EnemyBeasts.Add(FireEnemy1);

	FBeastInstance FireEnemy2;
	FireEnemy2.BeastID = 1;
	FireEnemy2.Level = 12;
	FireEnemy2.Nickname = TEXT("火焰领主");
	FireEnemy2.CurrentAttack = 150;
	FireEnemy2.CurrentDefense = 80;
	FireEnemy2.CurrentMaxHealth = 1000;
	FireEnemy2.CurrentHealth = 1000;
	FireEnemy2.CurrentSpeed = 100;
	FireLevel.EnemyBeasts.Add(FireEnemy2);

	FireLevel.Rewards.Experience = 300;
	FireLevel.Rewards.Gold = 150;
	FireLevel.Rewards.BeastDropIDs = { 1 };
	FireLevel.Rewards.BeastDropRates = { 0.15f };  // 15%概率

	LevelDataMap.Add(2, FireLevel);

	// 关卡3：传说挑战
	FLevelData LegendaryLevel;
	LegendaryLevel.LevelID = 3;
	LegendaryLevel.LevelName = TEXT("传说挑战");
	LegendaryLevel.LevelDescription = TEXT("面对传说中的强大神兽");
	LegendaryLevel.Difficulty = ELevelDifficulty::Hard;
	LegendaryLevel.RequiredPlayerLevel = 20;
	LegendaryLevel.bIsUnlocked = false;

	FBeastInstance LegendaryEnemy;
	LegendaryEnemy.BeastID = 3;  // 雷霆龙
	LegendaryEnemy.Level = 30;
	LegendaryEnemy.Nickname = TEXT("雷霆守护者");
	LegendaryEnemy.CurrentAttack = 300;
	LegendaryEnemy.CurrentDefense = 200;
	LegendaryEnemy.CurrentMaxHealth = 2000;
	LegendaryEnemy.CurrentHealth = 2000;
	LegendaryEnemy.CurrentSpeed = 150;
	LegendaryLevel.EnemyBeasts.Add(LegendaryEnemy);

	LegendaryLevel.Rewards.Experience = 1000;
	LegendaryLevel.Rewards.Gold = 500;
	LegendaryLevel.Rewards.BeastDropIDs = { 3 };
	LegendaryLevel.Rewards.BeastDropRates = { 0.05f };  // 5%概率掉落传说神兽

	LevelDataMap.Add(3, LegendaryLevel);
}

bool UBeastLevelSystem::GetLevelData(int32 LevelID, FLevelData& OutData) const
{
	const FLevelData* FoundData = LevelDataMap.Find(LevelID);
	if (FoundData)
	{
		OutData = *FoundData;
		return true;
	}
	return false;
}

TArray<FLevelData> UBeastLevelSystem::GetAllLevels() const
{
	TArray<FLevelData> Result;
	LevelDataMap.GenerateValueArray(Result);
	return Result;
}

bool UBeastLevelSystem::UnlockLevel(int32 LevelID)
{
	const FLevelData* LevelData = LevelDataMap.Find(LevelID);
	if (LevelData)
	{
		UnlockedLevels.Add(LevelID);
		return true;
	}
	return false;
}

bool UBeastLevelSystem::IsLevelUnlocked(int32 LevelID) const
{
	return UnlockedLevels.Contains(LevelID);
}

bool UBeastLevelSystem::StartLevel(int32 LevelID, TArray<FBeastInstance>& OutEnemyBeasts)
{
	FLevelData LevelData;
	if (!GetLevelData(LevelID, LevelData))
	{
		return false;
	}

	if (!IsLevelUnlocked(LevelID))
	{
		return false;
	}

	OutEnemyBeasts = LevelData.EnemyBeasts;
	return true;
}

FLevelReward UBeastLevelSystem::CompleteLevel(int32 LevelID, bool bVictory)
{
	FLevelReward Reward;
	if (!bVictory)
	{
		return Reward;  // 失败没有奖励
	}

	FLevelData LevelData;
	if (!GetLevelData(LevelID, LevelData))
	{
		return Reward;
	}

	Reward = LevelData.Rewards;

	// 随机掉落神兽
	if (Reward.BeastDropIDs.Num() > 0 && Reward.BeastDropRates.Num() == Reward.BeastDropIDs.Num())
	{
		for (int32 i = 0; i < Reward.BeastDropIDs.Num(); i++)
		{
			float RandomValue = FMath::RandRange(0.0f, 1.0f);
			if (RandomValue <= Reward.BeastDropRates[i])
			{
				// 这里可以触发掉落事件，由游戏管理器处理
				// 暂时只返回奖励数据
			}
		}
	}

	return Reward;
}

void UBeastLevelSystem::AddLevelData(const FLevelData& LevelData)
{
	LevelDataMap.Add(LevelData.LevelID, LevelData);
	if (LevelData.bIsUnlocked)
	{
		UnlockedLevels.Add(LevelData.LevelID);
	}
}

TArray<FLevelData> UBeastLevelSystem::GetLevelsByDifficulty(ELevelDifficulty Difficulty) const
{
	TArray<FLevelData> Result;
	for (const auto& Pair : LevelDataMap)
	{
		if (Pair.Value.Difficulty == Difficulty)
		{
			Result.Add(Pair.Value);
		}
	}
	return Result;
}
