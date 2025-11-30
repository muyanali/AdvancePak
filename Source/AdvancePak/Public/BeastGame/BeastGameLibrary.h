// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "BeastGame/BeastGameManager.h"
#include "BeastGameLibrary.generated.h"

/**
 * 游戏库函数
 * 提供便捷的蓝图函数来访问游戏系统
 */
UCLASS()
class ADVANCEPAK_API UBeastGameLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	// 获取游戏管理器（单例模式）
	UFUNCTION(BlueprintCallable, Category = "BeastGame", meta = (CallInEditor = "true"))
	static UBeastGameManager* GetGameManager(UObject* WorldContextObject);

	// 快速添加神兽
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	static bool AddBeastToCollection(UObject* WorldContextObject, int32 BeastID, const FString& Nickname = TEXT(""));

	// 快速开始战斗
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	static void StartQuickBattle(UObject* WorldContextObject, int32 LevelID);

	// 获取神兽属性文本
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	static FString GetBeastAttributeText(const FBeastInstance& BeastInstance);

	// 获取元素名称
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	static FString GetElementName(EBeastElement Element);

	// 获取稀有度名称
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	static FString GetRarityName(EBeastRarity Rarity);
};
