// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "BeastTypes.h"
#include "BeastLevelSystem.generated.h"

// 前向声明
class UBeastDataManager;

// 关卡难度
UENUM(BlueprintType)
enum class ELevelDifficulty : uint8
{
	Easy = 0,
	Normal = 1,
	Hard = 2,
	Extreme = 3
};

// 关卡奖励
USTRUCT(BlueprintType)
struct FLevelReward
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Experience = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Gold = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<int32> BeastDropIDs;  // 可能掉落的神兽ID

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<float> BeastDropRates;  // 对应的掉落概率

	FLevelReward()
		: Experience(0)
		, Gold(0)
	{}
};

// 关卡数据
USTRUCT(BlueprintType)
struct FLevelData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 LevelID = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString LevelName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString LevelDescription;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ELevelDifficulty Difficulty;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FBeastInstance> EnemyBeasts;  // 敌人神兽配置

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLevelReward Rewards;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 RequiredPlayerLevel = 1;  // 解锁所需玩家等级

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsUnlocked = false;

	FLevelData()
		: LevelID(0)
		, LevelName(TEXT(""))
		, LevelDescription(TEXT(""))
		, Difficulty(ELevelDifficulty::Easy)
		, RequiredPlayerLevel(1)
		, bIsUnlocked(false)
	{}
};

/**
 * 关卡系统
 * 负责管理游戏关卡和副本
 */
UCLASS(BlueprintType, Blueprintable)
class ADVANCEPAK_API UBeastLevelSystem : public UObject
{
	GENERATED_BODY()

public:
	UBeastLevelSystem();

	// 初始化关卡系统
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	void Initialize(UBeastDataManager* InDataManager);

	// 获取关卡数据
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool GetLevelData(int32 LevelID, FLevelData& OutData) const;

	// 获取所有关卡
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	TArray<FLevelData> GetAllLevels() const;

	// 解锁关卡
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool UnlockLevel(int32 LevelID);

	// 检查关卡是否解锁
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool IsLevelUnlocked(int32 LevelID) const;

	// 开始关卡
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool StartLevel(int32 LevelID, TArray<FBeastInstance>& OutEnemyBeasts);

	// 完成关卡
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	FLevelReward CompleteLevel(int32 LevelID, bool bVictory);

	// 添加关卡数据
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	void AddLevelData(const FLevelData& LevelData);

	// 根据难度获取关卡列表
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	TArray<FLevelData> GetLevelsByDifficulty(ELevelDifficulty Difficulty) const;

protected:
	// 数据管理器
	UPROPERTY()
	UBeastDataManager* DataManager;

	// 关卡数据映射
	UPROPERTY()
	TMap<int32, FLevelData> LevelDataMap;

	// 已解锁的关卡ID列表
	UPROPERTY()
	TSet<int32> UnlockedLevels;
};
