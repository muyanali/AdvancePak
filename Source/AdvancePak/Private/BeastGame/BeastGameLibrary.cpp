// Fill out your copyright notice in the Description page of Project Settings.

#include "BeastGame/BeastGameLibrary.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

UBeastGameManager* UBeastGameLibrary::GetGameManager(UObject* WorldContextObject)
{
	if (!WorldContextObject)
	{
		return nullptr;
	}

	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	if (!World)
	{
		return nullptr;
	}

	// 尝试从GameInstance获取游戏管理器
	UGameInstance* GameInstance = World->GetGameInstance();
	if (GameInstance)
	{
		// 这里可以实现在GameInstance中存储游戏管理器的逻辑
		// 暂时返回nullptr，需要手动创建
	}

	return nullptr;
}

bool UBeastGameLibrary::AddBeastToCollection(UObject* WorldContextObject, int32 BeastID, const FString& Nickname)
{
	UBeastGameManager* GameManager = GetGameManager(WorldContextObject);
	if (!GameManager)
	{
		return false;
	}

	return GameManager->GetCollectionManager()->AddBeast(BeastID, Nickname);
}

void UBeastGameLibrary::StartQuickBattle(UObject* WorldContextObject, int32 LevelID)
{
	UBeastGameManager* GameManager = GetGameManager(WorldContextObject);
	if (!GameManager)
	{
		return;
	}

	// 获取前3个神兽作为参战神兽
	TArray<FBeastInstance> AllBeasts = GameManager->GetCollectionManager()->GetAllBeasts();
	TArray<int32> PlayerBeastIDs;
	
	int32 Count = FMath::Min(3, AllBeasts.Num());
	for (int32 i = 0; i < Count; i++)
	{
		PlayerBeastIDs.Add(AllBeasts[i].InstanceID);
	}

	if (PlayerBeastIDs.Num() > 0)
	{
		GameManager->StartBattleFromLevel(LevelID, PlayerBeastIDs);
	}
}

FString UBeastGameLibrary::GetBeastAttributeText(const FBeastInstance& BeastInstance)
{
	return FString::Printf(TEXT("等级: %d | 攻击: %d | 防御: %d | 生命: %d/%d | 速度: %d"),
		BeastInstance.Level,
		BeastInstance.CurrentAttack,
		BeastInstance.CurrentDefense,
		BeastInstance.CurrentHealth,
		BeastInstance.CurrentMaxHealth,
		BeastInstance.CurrentSpeed);
}

FString UBeastGameLibrary::GetElementName(EBeastElement Element)
{
	switch (Element)
	{
	case EBeastElement::Fire:
		return TEXT("火");
	case EBeastElement::Water:
		return TEXT("水");
	case EBeastElement::Earth:
		return TEXT("土");
	case EBeastElement::Wind:
		return TEXT("风");
	case EBeastElement::Light:
		return TEXT("光");
	case EBeastElement::Dark:
		return TEXT("暗");
	default:
		return TEXT("未知");
	}
}

FString UBeastGameLibrary::GetRarityName(EBeastRarity Rarity)
{
	switch (Rarity)
	{
	case EBeastRarity::Common:
		return TEXT("普通");
	case EBeastRarity::Rare:
		return TEXT("稀有");
	case EBeastRarity::Epic:
		return TEXT("史诗");
	case EBeastRarity::Legendary:
		return TEXT("传说");
	case EBeastRarity::Mythic:
		return TEXT("神话");
	default:
		return TEXT("未知");
	}
}
