// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "BeastTypes.h"
#include "BeastBattleSystem.generated.h"

// 前向声明
class UBeastDataManager;

// 战斗结果
UENUM(BlueprintType)
enum class EBattleResult : uint8
{
	None = 0,
	Victory = 1,
	Defeat = 2,
	Escape = 3
};

// 战斗回合事件
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnBattleTurnEvent, int32, TurnNumber, FString, AttackerName, FString, ActionDescription);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBattleResultEvent, EBattleResult, Result, TArray<FBeastInstance>, Rewards);

/**
 * 战斗系统
 * 负责处理回合制战斗逻辑
 */
UCLASS(BlueprintType, Blueprintable)
class ADVANCEPAK_API UBeastBattleSystem : public UObject
{
	GENERATED_BODY()

public:
	UBeastBattleSystem();

	// 初始化战斗系统
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	void Initialize(UBeastDataManager* InDataManager);

	// 开始战斗
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	void StartBattle(const TArray<FBeastInstance>& PlayerBeasts, const TArray<FBeastInstance>& EnemyBeasts);

	// 执行技能攻击
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool UseSkill(int32 AttackerIndex, int32 SkillIndex, int32 TargetIndex, bool bIsPlayerAttacking);

	// 执行普通攻击
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool PerformNormalAttack(int32 AttackerIndex, int32 TargetIndex, bool bIsPlayerAttacking);

	// 结束回合
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	void EndTurn();

	// 检查战斗是否结束
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	bool IsBattleOver() const;

	// 获取战斗结果
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	EBattleResult GetBattleResult() const;

	// 获取当前回合数
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	int32 GetCurrentTurn() const { return CurrentTurn; }

	// 获取玩家神兽战斗状态
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	TArray<FBeastBattleState> GetPlayerBeastStates() const { return PlayerBeastStates; }

	// 获取敌人神兽战斗状态
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	TArray<FBeastBattleState> GetEnemyBeastStates() const { return EnemyBeastStates; }

	// 计算伤害
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	int32 CalculateDamage(const FBeastBattleState& Attacker, const FBeastBattleState& Defender, int32 BaseDamage, bool bIsSkill = false) const;

	// 计算元素克制
	UFUNCTION(BlueprintCallable, Category = "BeastGame")
	float GetElementMultiplier(EBeastElement AttackerElement, EBeastElement DefenderElement) const;

	// 战斗事件委托
	UPROPERTY(BlueprintAssignable, Category = "BeastGame")
	FOnBattleTurnEvent OnBattleTurnEvent;

	UPROPERTY(BlueprintAssignable, Category = "BeastGame")
	FOnBattleResultEvent OnBattleResultEvent;

protected:
	// 数据管理器
	UPROPERTY()
	UBeastDataManager* DataManager;

	// 玩家神兽战斗状态
	UPROPERTY()
	TArray<FBeastBattleState> PlayerBeastStates;

	// 敌人神兽战斗状态
	UPROPERTY()
	TArray<FBeastBattleState> EnemyBeastStates;

	// 当前回合数
	int32 CurrentTurn;

	// 当前行动者索引（玩家或敌人）
	int32 CurrentAttackerIndex;

	// 是否玩家回合
	bool bIsPlayerTurn;

	// 战斗是否进行中
	bool bIsBattleActive;

	// 初始化战斗状态
	void InitializeBattleStates(const TArray<FBeastInstance>& Beasts, TArray<FBeastBattleState>& OutStates);

	// 选择下一个行动者（基于速度）
	void SelectNextAttacker();

	// 检查并移除死亡的神兽
	void RemoveDeadBeasts();

	// 结束战斗
	void EndBattle(EBattleResult Result);

	// 计算战斗奖励
	TArray<FBeastInstance> CalculateBattleRewards() const;
};
