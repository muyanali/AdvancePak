// Fill out your copyright notice in the Description page of Project Settings.

#include "BeastGame/BeastDataManager.h"
#include "Engine/Engine.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonReader.h"

UBeastDataManager::UBeastDataManager()
{
	BaseExperience = 100;
	ExperienceMultiplier = 1.5f;
}

void UBeastDataManager::Initialize()
{
	// 初始化一些示例神兽数据
	// 在实际项目中，这些数据应该从配置文件或数据库加载

	// 示例：火焰神兽
	FBeastBaseData FireBeast;
	FireBeast.BeastID = 1;
	FireBeast.BeastName = TEXT("火焰狮");
	FireBeast.BeastDescription = TEXT("掌控火焰之力的强大神兽");
	FireBeast.Element = EBeastElement::Fire;
	FireBeast.Rarity = EBeastRarity::Rare;
	FireBeast.BaseAttack = 100;
	FireBeast.BaseDefense = 60;
	FireBeast.BaseHealth = 800;
	FireBeast.BaseSpeed = 80;
	FireBeast.AttackGrowth = 5.0f;
	FireBeast.DefenseGrowth = 3.0f;
	FireBeast.HealthGrowth = 40.0f;
	FireBeast.SpeedGrowth = 2.0f;
	FireBeast.MaxLevel = 100;
	FireBeast.EvolutionLevels = { 20, 40, 60 };
	FireBeast.EvolutionBeastIDs = { 2, 3, 4 };

	// 添加技能
	FBeastSkill FireSkill;
	FireSkill.SkillName = TEXT("火焰冲击");
	FireSkill.SkillDescription = TEXT("对敌人造成火焰伤害");
	FireSkill.SkillType = ESkillType::Attack;
	FireSkill.Damage = 150;
	FireSkill.ManaCost = 30;
	FireSkill.Cooldown = 3.0f;
	FireBeast.Skills.Add(FireSkill);

	BeastDataMap.Add(1, FireBeast);

	// 示例：水之神兽
	FBeastBaseData WaterBeast;
	WaterBeast.BeastID = 2;
	WaterBeast.BeastName = TEXT("水灵龟");
	WaterBeast.BeastDescription = TEXT("拥有强大防御力的水系神兽");
	WaterBeast.Element = EBeastElement::Water;
	WaterBeast.Rarity = EBeastRarity::Common;
	WaterBeast.BaseAttack = 70;
	WaterBeast.BaseDefense = 120;
	WaterBeast.BaseHealth = 1000;
	WaterBeast.BaseSpeed = 50;
	WaterBeast.AttackGrowth = 3.5f;
	WaterBeast.DefenseGrowth = 6.0f;
	WaterBeast.HealthGrowth = 50.0f;
	WaterBeast.SpeedGrowth = 1.5f;
	WaterBeast.MaxLevel = 100;

	FBeastSkill HealSkill;
	HealSkill.SkillName = TEXT("水之治愈");
	HealSkill.SkillDescription = TEXT("恢复生命值");
	HealSkill.SkillType = ESkillType::Heal;
	HealSkill.HealAmount = 200;
	HealSkill.ManaCost = 40;
	HealSkill.Cooldown = 5.0f;
	WaterBeast.Skills.Add(HealSkill);

	BeastDataMap.Add(2, WaterBeast);

	// 示例：传说级神兽
	FBeastBaseData LegendaryBeast;
	LegendaryBeast.BeastID = 3;
	LegendaryBeast.BeastName = TEXT("雷霆龙");
	LegendaryBeast.BeastDescription = TEXT("传说中的雷电神兽，拥有毁天灭地的力量");
	LegendaryBeast.Element = EBeastElement::Light;
	LegendaryBeast.Rarity = EBeastRarity::Legendary;
	LegendaryBeast.BaseAttack = 200;
	LegendaryBeast.BaseDefense = 150;
	LegendaryBeast.BaseHealth = 1500;
	LegendaryBeast.BaseSpeed = 120;
	LegendaryBeast.AttackGrowth = 10.0f;
	LegendaryBeast.DefenseGrowth = 7.5f;
	LegendaryBeast.HealthGrowth = 75.0f;
	LegendaryBeast.SpeedGrowth = 4.0f;
	LegendaryBeast.MaxLevel = 100;

	FBeastSkill ThunderSkill;
	ThunderSkill.SkillName = TEXT("雷霆万钧");
	ThunderSkill.SkillDescription = TEXT("对敌人造成巨额雷电伤害");
	ThunderSkill.SkillType = ESkillType::Attack;
	ThunderSkill.Damage = 300;
	ThunderSkill.ManaCost = 50;
	ThunderSkill.Cooldown = 4.0f;
	LegendaryBeast.Skills.Add(ThunderSkill);

	BeastDataMap.Add(3, LegendaryBeast);
}

bool UBeastDataManager::GetBeastBaseData(int32 BeastID, FBeastBaseData& OutData) const
{
	const FBeastBaseData* FoundData = BeastDataMap.Find(BeastID);
	if (FoundData)
	{
		OutData = *FoundData;
		return true;
	}
	return false;
}

TArray<FBeastBaseData> UBeastDataManager::GetAllBeastData() const
{
	TArray<FBeastBaseData> Result;
	BeastDataMap.GenerateValueArray(Result);
	return Result;
}

TArray<FBeastBaseData> UBeastDataManager::GetBeastsByElement(EBeastElement Element) const
{
	TArray<FBeastBaseData> Result;
	for (const auto& Pair : BeastDataMap)
	{
		if (Pair.Value.Element == Element)
		{
			Result.Add(Pair.Value);
		}
	}
	return Result;
}

TArray<FBeastBaseData> UBeastDataManager::GetBeastsByRarity(EBeastRarity Rarity) const
{
	TArray<FBeastBaseData> Result;
	for (const auto& Pair : BeastDataMap)
	{
		if (Pair.Value.Rarity == Rarity)
		{
			Result.Add(Pair.Value);
		}
	}
	return Result;
}

void UBeastDataManager::CalculateBeastAttributes(const FBeastBaseData& BaseData, int32 Level, int32& OutAttack, int32& OutDefense, int32& OutHealth, int32& OutSpeed) const
{
	// 计算属性：基础值 + 成长值 * (等级 - 1)
	int32 LevelOffset = Level - 1;
	OutAttack = FMath::RoundToInt(BaseData.BaseAttack + BaseData.AttackGrowth * LevelOffset);
	OutDefense = FMath::RoundToInt(BaseData.BaseDefense + BaseData.DefenseGrowth * LevelOffset);
	OutHealth = FMath::RoundToInt(BaseData.BaseHealth + BaseData.HealthGrowth * LevelOffset);
	OutSpeed = FMath::RoundToInt(BaseData.BaseSpeed + BaseData.SpeedGrowth * LevelOffset);
}

int32 UBeastDataManager::GetExperienceRequiredForLevel(int32 CurrentLevel) const
{
	// 经验值公式：基础经验 * (目标等级^经验系数)
	int32 TargetLevel = CurrentLevel + 1;
	return FMath::RoundToInt(BaseExperience * FMath::Pow(TargetLevel, ExperienceMultiplier));
}

void UBeastDataManager::AddBeastData(const FBeastBaseData& BeastData)
{
	BeastDataMap.Add(BeastData.BeastID, BeastData);
}

bool UBeastDataManager::LoadBeastDataFromJSON(const FString& JSONString)
{
	// TODO: 实现JSON解析逻辑
	// 这里可以解析JSON字符串并填充BeastDataMap
	return false;
}
