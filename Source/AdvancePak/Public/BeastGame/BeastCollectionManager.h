// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "GameFramework/SaveGame.h"
#include "BeastTypes.h"
#include "BeastCollectionManager.generated.h"

// 前向声明
class UBeastDataManager;

/**
 * 神兽收集管理器
 * 负责管理玩家拥有的神兽
 */
UCLASS(BlueprintType, Blueprintable)
class ADVANCEPAK_API UBeastCollectionManager : public UObject
{
	GENERATED_BODY()

public:
	UBeastCollectionManager();

	// 初始化收集管理器
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	void Initialize(UBeastDataManager* InDataManager);

	// 添加神兽到收集
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool AddBeast(int32 BeastID, const FString& Nickname = TEXT(""));

	// 移除神兽
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool RemoveBeast(int32 InstanceID);

	// 获取神兽实例
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool GetBeastInstance(int32 InstanceID, FBeastInstance& OutInstance) const;

	// 获取所有神兽
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	TArray<FBeastInstance> GetAllBeasts() const;

	// 获取指定ID的神兽列表
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	TArray<FBeastInstance> GetBeastsByID(int32 BeastID) const;

	// 升级神兽
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool LevelUpBeast(int32 InstanceID, int32 ExperienceGained);

	// 进化神兽
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool EvolveBeast(int32 InstanceID);

	// 检查是否可以进化
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool CanEvolve(int32 InstanceID) const;

	// 重命名神兽
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool RenameBeast(int32 InstanceID, const FString& NewNickname);

	// 获取神兽数量
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	int32 GetBeastCount() const;

	// 获取指定稀有度的神兽数量
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	int32 GetBeastCountByRarity(EBeastRarity Rarity) const;

protected:
	// 数据管理器引用
	UPROPERTY()
	UBeastDataManager* DataManager;

	// 神兽实例映射表
	UPROPERTY()
	TMap<int32, FBeastInstance> BeastInstances;

	// 下一个实例ID
	int32 NextInstanceID;

	// 生成新的实例ID
	int32 GenerateInstanceID();
};

/**
 * 神兽收集存档数据
 */
UCLASS()
class ADVANCEPAK_API UBeastCollectionSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Category = "BeastGame")
	TArray<FBeastInstance> SavedBeasts;

	UPROPERTY(VisibleAnywhere, Category = "BeastGame")
	int32 NextInstanceID = 1;

	UPROPERTY(VisibleAnywhere, Category = "BeastGame")
	int32 TotalBeastsCollected = 0;
};
