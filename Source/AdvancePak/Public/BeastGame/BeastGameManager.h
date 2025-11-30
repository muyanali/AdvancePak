// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "GameFramework/SaveGame.h"
#include "BeastTypes.h"
#include "BeastDataManager.h"
#include "BeastCollectionManager.h"
#include "BeastBattleSystem.h"
#include "BeastLevelSystem.h"
#include "BeastGameManager.generated.h"

// 前向声明
class UBeastDataManager;
class UBeastCollectionManager;
class UBeastBattleSystem;
class UBeastLevelSystem;

/**
 * 游戏管理器
 * 统一管理所有游戏系统
 */
UCLASS(BlueprintType, Blueprintable)
class ADVANCEPAK_API UBeastGameManager : public UObject
{
	GENERATED_BODY()

public:
	UBeastGameManager();

	// 初始化游戏管理器
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	void Initialize();

	// 获取数据管理器
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	UBeastDataManager* GetDataManager() const { return DataManager; }

	// 获取收集管理器
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	UBeastCollectionManager* GetCollectionManager() const { return CollectionManager; }

	// 获取战斗系统
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	UBeastBattleSystem* GetBattleSystem() const { return BattleSystem; }

	// 获取关卡系统
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	UBeastLevelSystem* GetLevelSystem() const { return LevelSystem; }

	// 保存游戏
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool SaveGame(const FString& SaveSlotName = TEXT("BeastGameSave"));

	// 加载游戏
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool LoadGame(const FString& SaveSlotName = TEXT("BeastGameSave"));

	// 开始战斗（从关卡）
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	void StartBattleFromLevel(int32 LevelID, const TArray<int32>& PlayerBeastInstanceIDs);

	// 处理战斗结果
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	void OnBattleResult(EBattleResult Result, const TArray<FBeastInstance>& Rewards);

protected:
	// 数据管理器
	UPROPERTY()
	UBeastDataManager* DataManager;

	// 收集管理器
	UPROPERTY()
	UBeastCollectionManager* CollectionManager;

	// 战斗系统
	UPROPERTY()
	UBeastBattleSystem* BattleSystem;

	// 关卡系统
	UPROPERTY()
	UBeastLevelSystem* LevelSystem;

	// 当前关卡ID
	UPROPERTY()
	int32 CurrentLevelID;
};

/**
 * 游戏存档数据
 */
UCLASS()
class ADVANCEPAK_API UBeastGameSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Category = "BeastGame")
	TArray<FBeastInstance> SavedBeasts;

	UPROPERTY(VisibleAnywhere, Category = "BeastGame")
	int32 NextInstanceID = 1;

	UPROPERTY(VisibleAnywhere, Category = "BeastGame")
	TSet<int32> UnlockedLevels;

	UPROPERTY(VisibleAnywhere, Category = "BeastGame")
	int32 PlayerLevel = 1;

	UPROPERTY(VisibleAnywhere, Category = "BeastGame")
	int32 PlayerExperience = 0;

	UPROPERTY(VisibleAnywhere, Category = "BeastGame")
	int32 Gold = 0;
};
