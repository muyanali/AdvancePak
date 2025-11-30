// Fill out your copyright notice in the Description page of Project Settings.

#include "BeastGame/BeastCollectionManager.h"
#include "BeastGame/BeastDataManager.h"
#include "Kismet/GameplayStatics.h"

UBeastCollectionManager::UBeastCollectionManager()
	: DataManager(nullptr)
	, NextInstanceID(1)
{
}

void UBeastCollectionManager::Initialize(UBeastDataManager* InDataManager)
{
	DataManager = InDataManager;
	NextInstanceID = 1;
}

int32 UBeastCollectionManager::GenerateInstanceID()
{
	return NextInstanceID++;
}

bool UBeastCollectionManager::AddBeast(int32 BeastID, const FString& Nickname)
{
	if (!DataManager)
	{
		return false;
	}

	FBeastBaseData BaseData;
	if (!DataManager->GetBeastBaseData(BeastID, BaseData))
	{
		return false;
	}

	FBeastInstance NewInstance;
	NewInstance.InstanceID = GenerateInstanceID();
	NewInstance.BeastID = BeastID;
	NewInstance.Nickname = Nickname.IsEmpty() ? BaseData.BeastName : Nickname;
	NewInstance.Level = 1;
	NewInstance.Experience = 0;
	NewInstance.EvolutionStage = 0;

	// 计算初始属性
	DataManager->CalculateBeastAttributes(
		BaseData,
		NewInstance.Level,
		NewInstance.CurrentAttack,
		NewInstance.CurrentDefense,
		NewInstance.CurrentMaxHealth,
		NewInstance.CurrentSpeed
	);
	NewInstance.CurrentHealth = NewInstance.CurrentMaxHealth;

	BeastInstances.Add(NewInstance.InstanceID, NewInstance);
	return true;
}

bool UBeastCollectionManager::RemoveBeast(int32 InstanceID)
{
	return BeastInstances.Remove(InstanceID) > 0;
}

bool UBeastCollectionManager::GetBeastInstance(int32 InstanceID, FBeastInstance& OutInstance) const
{
	const FBeastInstance* FoundInstance = BeastInstances.Find(InstanceID);
	if (FoundInstance)
	{
		OutInstance = *FoundInstance;
		return true;
	}
	return false;
}

TArray<FBeastInstance> UBeastCollectionManager::GetAllBeasts() const
{
	TArray<FBeastInstance> Result;
	BeastInstances.GenerateValueArray(Result);
	return Result;
}

TArray<FBeastInstance> UBeastCollectionManager::GetBeastsByID(int32 BeastID) const
{
	TArray<FBeastInstance> Result;
	for (const auto& Pair : BeastInstances)
	{
		if (Pair.Value.BeastID == BeastID)
		{
			Result.Add(Pair.Value);
		}
	}
	return Result;
}

bool UBeastCollectionManager::LevelUpBeast(int32 InstanceID, int32 ExperienceGained)
{
	if (!DataManager)
	{
		return false;
	}

	FBeastInstance* Instance = BeastInstances.Find(InstanceID);
	if (!Instance)
	{
		return false;
	}

	FBeastBaseData BaseData;
	if (!DataManager->GetBeastBaseData(Instance->BeastID, BaseData))
	{
		return false;
	}

	// 添加经验
	Instance->Experience += ExperienceGained;

	// 检查是否可以升级
	bool bLeveledUp = false;
	while (Instance->Level < BaseData.MaxLevel)
	{
		int32 RequiredExp = DataManager->GetExperienceRequiredForLevel(Instance->Level);
		if (Instance->Experience >= RequiredExp)
		{
			Instance->Experience -= RequiredExp;
			Instance->Level++;
			bLeveledUp = true;

			// 重新计算属性
			DataManager->CalculateBeastAttributes(
				BaseData,
				Instance->Level,
				Instance->CurrentAttack,
				Instance->CurrentDefense,
				Instance->CurrentMaxHealth,
				Instance->CurrentSpeed
			);

			// 升级时恢复满血
			Instance->CurrentHealth = Instance->CurrentMaxHealth;
		}
		else
		{
			break;
		}
	}

	return bLeveledUp;
}

bool UBeastCollectionManager::EvolveBeast(int32 InstanceID)
{
	if (!CanEvolve(InstanceID))
	{
		return false;
	}

	if (!DataManager)
	{
		return false;
	}

	FBeastInstance* Instance = BeastInstances.Find(InstanceID);
	if (!Instance)
	{
		return false;
	}

	FBeastBaseData BaseData;
	if (!DataManager->GetBeastBaseData(Instance->BeastID, BaseData))
	{
		return false;
	}

	// 检查是否有下一个进化阶段
	if (Instance->EvolutionStage >= BaseData.EvolutionLevels.Num() ||
		Instance->EvolutionStage >= BaseData.EvolutionBeastIDs.Num())
	{
		return false;
	}

	// 检查是否达到进化等级
	if (Instance->Level < BaseData.EvolutionLevels[Instance->EvolutionStage])
	{
		return false;
	}

	// 进化到下一个阶段
	int32 NextEvolutionID = BaseData.EvolutionBeastIDs[Instance->EvolutionStage];
	FBeastBaseData NextEvolutionData;
	if (!DataManager->GetBeastBaseData(NextEvolutionID, NextEvolutionData))
	{
		return false;
	}

	// 更新神兽数据
	Instance->BeastID = NextEvolutionID;
	Instance->EvolutionStage++;

	// 重新计算属性（保持当前等级）
	DataManager->CalculateBeastAttributes(
		NextEvolutionData,
		Instance->Level,
		Instance->CurrentAttack,
		Instance->CurrentDefense,
		Instance->CurrentMaxHealth,
		Instance->CurrentSpeed
	);

	// 进化时恢复满血
	Instance->CurrentHealth = Instance->CurrentMaxHealth;

	return true;
}

bool UBeastCollectionManager::CanEvolve(int32 InstanceID) const
{
	if (!DataManager)
	{
		return false;
	}

	const FBeastInstance* Instance = BeastInstances.Find(InstanceID);
	if (!Instance)
	{
		return false;
	}

	FBeastBaseData BaseData;
	if (!DataManager->GetBeastBaseData(Instance->BeastID, BaseData))
	{
		return false;
	}

	// 检查是否有下一个进化阶段
	if (Instance->EvolutionStage >= BaseData.EvolutionLevels.Num() ||
		Instance->EvolutionStage >= BaseData.EvolutionBeastIDs.Num())
	{
		return false;
	}

	// 检查是否达到进化等级
	return Instance->Level >= BaseData.EvolutionLevels[Instance->EvolutionStage];
}

bool UBeastCollectionManager::RenameBeast(int32 InstanceID, const FString& NewNickname)
{
	FBeastInstance* Instance = BeastInstances.Find(InstanceID);
	if (!Instance)
	{
		return false;
	}

	Instance->Nickname = NewNickname;
	return true;
}

int32 UBeastCollectionManager::GetBeastCount() const
{
	return BeastInstances.Num();
}

int32 UBeastCollectionManager::GetBeastCountByRarity(EBeastRarity Rarity) const
{
	if (!DataManager)
	{
		return 0;
	}

	int32 Count = 0;
	for (const auto& Pair : BeastInstances)
	{
		FBeastBaseData BaseData;
		if (DataManager->GetBeastBaseData(Pair.Value.BeastID, BaseData))
		{
			if (BaseData.Rarity == Rarity)
			{
				Count++;
			}
		}
	}
	return Count;
}
