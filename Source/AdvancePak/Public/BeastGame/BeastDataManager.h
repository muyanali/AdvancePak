// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "BeastTypes.h"
#include "BeastDataManager.generated.h"

/**
 * 神兽数据管理器
 * 负责管理所有神兽的基础数据配置
 */
UCLASS(BlueprintType, Blueprintable)
class ADVANCEPAK_API UBeastDataManager : public UObject
{
	GENERATED_BODY()

public:
	UBeastDataManager();

	// 初始化数据管理器
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	void Initialize();

	// 根据ID获取神兽基础数据
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool GetBeastBaseData(int32 BeastID, FBeastBaseData& OutData) const;

	// 获取所有神兽数据
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	TArray<FBeastBaseData> GetAllBeastData() const;

	// 根据元素类型获取神兽列表
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	TArray<FBeastBaseData> GetBeastsByElement(EBeastElement Element) const;

	// 根据稀有度获取神兽列表
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	TArray<FBeastBaseData> GetBeastsByRarity(EBeastRarity Rarity) const;

	// 计算神兽在指定等级的属性值
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	void CalculateBeastAttributes(const FBeastBaseData& BaseData, int32 Level, int32& OutAttack, int32& OutDefense, int32& OutHealth, int32& OutSpeed) const;

	// 计算升级所需经验值
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	int32 GetExperienceRequiredForLevel(int32 CurrentLevel) const;

	// 添加神兽数据（用于编辑器或数据加载）
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	void AddBeastData(const FBeastBaseData& BeastData);

	// 从JSON加载神兽数据
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool LoadBeastDataFromJSON(const FString& JSONString);

protected:
	// 神兽数据映射表
	UPROPERTY()
	TMap<int32, FBeastBaseData> BeastDataMap;

	// 默认经验值计算公式：基础经验 * (等级^1.5)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BeastGame")
	int32 BaseExperience = 100;

	// 经验值增长系数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BeastGame")
	float ExperienceMultiplier = 1.5f;
};
