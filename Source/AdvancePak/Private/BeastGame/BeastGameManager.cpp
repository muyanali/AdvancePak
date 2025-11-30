// Fill out your copyright notice in the Description page of Project Settings.

#include "BeastGame/BeastGameManager.h"
#include "BeastGame/BeastLevelSystem.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

UBeastGameManager::UBeastGameManager()
	: DataManager(nullptr)
	, CollectionManager(nullptr)
	, BattleSystem(nullptr)
	, LevelSystem(nullptr)
	, CurrentLevelID(0)
{
}

void UBeastGameManager::Initialize()
{
	// 创建数据管理器
	DataManager = NewObject<UBeastDataManager>(this);
	DataManager->Initialize();

	// 创建收集管理器
	CollectionManager = NewObject<UBeastCollectionManager>(this);
	CollectionManager->Initialize(DataManager);

	// 创建战斗系统
	BattleSystem = NewObject<UBeastBattleSystem>(this);
	BattleSystem->Initialize(DataManager);

	// 创建关卡系统
	LevelSystem = NewObject<UBeastLevelSystem>(this);
	LevelSystem->Initialize(DataManager);

	// 绑定战斗结果事件
	BattleSystem->OnBattleResultEvent.AddDynamic(this, &UBeastGameManager::OnBattleResult);

	// 初始化一些初始神兽（新手礼包）
	CollectionManager->AddBeast(1, TEXT("初始火焰狮"));
	CollectionManager->AddBeast(2, TEXT("初始水灵龟"));
}

bool UBeastGameManager::SaveGame(const FString& SaveSlotName)
{
	if (!CollectionManager || !LevelSystem)
	{
		return false;
	}

	UBeastGameSaveGame* SaveGameInstance = Cast<UBeastGameSaveGame>(UGameplayStatics::CreateSaveGameObject(UBeastGameSaveGame::StaticClass()));
	if (!SaveGameInstance)
	{
		return false;
	}

	// 保存神兽数据
	SaveGameInstance->SavedBeasts = CollectionManager->GetAllBeasts();

	// 保存关卡解锁状态
	TArray<FLevelData> AllLevels = LevelSystem->GetAllLevels();
	for (const FLevelData& Level : AllLevels)
	{
		if (LevelSystem->IsLevelUnlocked(Level.LevelID))
		{
			SaveGameInstance->UnlockedLevels.Add(Level.LevelID);
		}
	}

	// 保存游戏
	return UGameplayStatics::SaveGameToSlot(SaveGameInstance, SaveSlotName, 0);
}

bool UBeastGameManager::LoadGame(const FString& SaveSlotName)
{
	if (!CollectionManager || !LevelSystem)
	{
		return false;
	}

	UBeastGameSaveGame* SaveGameInstance = Cast<UBeastGameSaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlotName, 0));
	if (!SaveGameInstance)
	{
		return false;
	}

	// 加载神兽数据
	for (const FBeastInstance& Beast : SaveGameInstance->SavedBeasts)
	{
		// 重新添加到收集管理器
		// 注意：这里需要根据实际需求调整，可能需要重新计算属性等
	}

	// 加载关卡解锁状态
	for (int32 LevelID : SaveGameInstance->UnlockedLevels)
	{
		LevelSystem->UnlockLevel(LevelID);
	}

	return true;
}

void UBeastGameManager::StartBattleFromLevel(int32 LevelID, const TArray<int32>& PlayerBeastInstanceIDs)
{
	if (!LevelSystem || !BattleSystem || !CollectionManager)
	{
		return;
	}

	CurrentLevelID = LevelID;

	// 获取关卡敌人数据
	TArray<FBeastInstance> EnemyBeasts;
	if (!LevelSystem->StartLevel(LevelID, EnemyBeasts))
	{
		return;
	}

	// 获取玩家神兽
	TArray<FBeastInstance> PlayerBeasts;
	for (int32 InstanceID : PlayerBeastInstanceIDs)
	{
		FBeastInstance Beast;
		if (CollectionManager->GetBeastInstance(InstanceID, Beast))
		{
			PlayerBeasts.Add(Beast);
		}
	}

	if (PlayerBeasts.Num() == 0)
	{
		return;
	}

	// 开始战斗
	BattleSystem->StartBattle(PlayerBeasts, EnemyBeasts);
}

void UBeastGameManager::OnBattleResult(EBattleResult Result, const TArray<FBeastInstance>& Rewards)
{
	if (Result == EBattleResult::Victory && CurrentLevelID > 0)
	{
		// 完成关卡，获取奖励
		FLevelReward LevelReward = LevelSystem->CompleteLevel(CurrentLevelID, true);

		// 分配经验给参战神兽
		// 这里可以根据实际需求实现经验分配逻辑

		// 处理掉落的神兽
		for (const FBeastInstance& DroppedBeast : Rewards)
		{
			CollectionManager->AddBeast(DroppedBeast.BeastID, DroppedBeast.Nickname.IsEmpty() ? TEXT("") : DroppedBeast.Nickname);
		}
	}

	CurrentLevelID = 0;
}
