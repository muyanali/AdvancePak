// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "BeastTypes.generated.h"

// 神兽属性类型
UENUM(BlueprintType)
enum class EBeastAttribute : uint8
{
	Attack = 0,      // 攻击力
	Defense = 1,     // 防御力
	Health = 2,      // 生命值
	Speed = 3,       // 速度
	Critical = 4,    // 暴击率
	CriticalDamage = 5  // 暴击伤害
};

// 神兽元素类型
UENUM(BlueprintType)
enum class EBeastElement : uint8
{
	Fire = 0,        // 火
	Water = 1,       // 水
	Earth = 2,       // 土
	Wind = 3,        // 风
	Light = 4,       // 光
	Dark = 5         // 暗
};

// 神兽稀有度
UENUM(BlueprintType)
enum class EBeastRarity : uint8
{
	Common = 0,      // 普通
	Rare = 1,        // 稀有
	Epic = 2,        // 史诗
	Legendary = 3,   // 传说
	Mythic = 4       // 神话
};

// 技能类型
UENUM(BlueprintType)
enum class ESkillType : uint8
{
	Attack = 0,      // 攻击技能
	Defense = 1,     // 防御技能
	Buff = 2,        // 增益技能
	Debuff = 3,      // 减益技能
	Heal = 4         // 治疗技能
};

// 神兽技能数据结构
USTRUCT(BlueprintType)
struct FBeastSkill
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString SkillName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString SkillDescription;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESkillType SkillType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Damage = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 HealAmount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Cooldown = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ManaCost = 0;

	FBeastSkill()
		: SkillName(TEXT(""))
		, SkillDescription(TEXT(""))
		, SkillType(ESkillType::Attack)
		, Damage(0)
		, HealAmount(0)
		, Cooldown(0.0f)
		, ManaCost(0)
	{}
};

// 神兽基础数据
USTRUCT(BlueprintType)
struct FBeastBaseData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BeastID = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString BeastName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString BeastDescription;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EBeastElement Element;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EBeastRarity Rarity;

	// 基础属性（1级时的属性）
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BaseAttack = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BaseDefense = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BaseHealth = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BaseSpeed = 0;

	// 属性成长值（每级增加的属性）
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackGrowth = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DefenseGrowth = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HealthGrowth = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SpeedGrowth = 0.0f;

	// 技能列表
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FBeastSkill> Skills;

	// 最大等级
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaxLevel = 100;

	// 进化所需等级
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<int32> EvolutionLevels;

	// 进化后的神兽ID
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<int32> EvolutionBeastIDs;

	FBeastBaseData()
		: BeastID(0)
		, BeastName(TEXT(""))
		, BeastDescription(TEXT(""))
		, Element(EBeastElement::Fire)
		, Rarity(EBeastRarity::Common)
		, BaseAttack(0)
		, BaseDefense(0)
		, BaseHealth(0)
		, BaseSpeed(0)
		, AttackGrowth(0.0f)
		, DefenseGrowth(0.0f)
		, HealthGrowth(0.0f)
		, SpeedGrowth(0.0f)
		, MaxLevel(100)
	{}
};

// 玩家拥有的神兽实例数据
USTRUCT(BlueprintType)
struct FBeastInstance
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 InstanceID = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BeastID = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Nickname;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Level = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Experience = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 EvolutionStage = 0;  // 进化阶段

	// 当前属性值
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CurrentAttack = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CurrentDefense = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CurrentHealth = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CurrentMaxHealth = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CurrentSpeed = 0;

	FBeastInstance()
		: InstanceID(0)
		, BeastID(0)
		, Nickname(TEXT(""))
		, Level(1)
		, Experience(0)
		, EvolutionStage(0)
		, CurrentAttack(0)
		, CurrentDefense(0)
		, CurrentHealth(0)
		, CurrentMaxHealth(0)
		, CurrentSpeed(0)
	{}
};

// 战斗中的神兽状态
USTRUCT(BlueprintType)
struct FBeastBattleState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FBeastInstance BeastInstance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CurrentHP = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CurrentMana = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentCooldown = 0.0f;

	// 状态效果（Buff/Debuff）
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<FString, float> StatusEffects;

	FBeastBattleState()
		: CurrentHP(0)
		, CurrentMana(100)
		, CurrentCooldown(0.0f)
	{}
};
