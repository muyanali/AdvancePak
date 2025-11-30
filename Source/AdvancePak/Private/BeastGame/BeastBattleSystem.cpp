// Fill out your copyright notice in the Description page of Project Settings.

#include "BeastGame/BeastBattleSystem.h"
#include "BeastGame/BeastDataManager.h"
#include "Engine/Engine.h"

UBeastBattleSystem::UBeastBattleSystem()
	: DataManager(nullptr)
	, CurrentTurn(0)
	, CurrentAttackerIndex(0)
	, bIsPlayerTurn(true)
	, bIsBattleActive(false)
{
}

void UBeastBattleSystem::Initialize(UBeastDataManager* InDataManager)
{
	DataManager = InDataManager;
}

void UBeastBattleSystem::StartBattle(const TArray<FBeastInstance>& PlayerBeasts, const TArray<FBeastInstance>& EnemyBeasts)
{
	if (!DataManager)
	{
		return;
	}

	// 初始化战斗状态
	InitializeBattleStates(PlayerBeasts, PlayerBeastStates);
	InitializeBattleStates(EnemyBeasts, EnemyBeastStates);

	CurrentTurn = 1;
	bIsBattleActive = true;
	bIsPlayerTurn = true;

	// 选择第一个行动者（速度最快的）
	SelectNextAttacker();
}

void UBeastBattleSystem::InitializeBattleStates(const TArray<FBeastInstance>& Beasts, TArray<FBeastBattleState>& OutStates)
{
	OutStates.Empty();
	for (const FBeastInstance& Beast : Beasts)
	{
		FBeastBattleState BattleState;
		BattleState.BeastInstance = Beast;
		BattleState.CurrentHP = Beast.CurrentMaxHealth;
		BattleState.CurrentMana = 100;
		BattleState.CurrentCooldown = 0.0f;
		OutStates.Add(BattleState);
	}
}

bool UBeastBattleSystem::UseSkill(int32 AttackerIndex, int32 SkillIndex, int32 TargetIndex, bool bIsPlayerAttacking)
{
	if (!bIsBattleActive || !DataManager)
	{
		return false;
	}

	TArray<FBeastBattleState>& AttackerStates = bIsPlayerAttacking ? PlayerBeastStates : EnemyBeastStates;
	TArray<FBeastBattleState>& DefenderStates = bIsPlayerAttacking ? EnemyBeastStates : PlayerBeastStates;

	if (AttackerIndex < 0 || AttackerIndex >= AttackerStates.Num() ||
		TargetIndex < 0 || TargetIndex >= DefenderStates.Num())
	{
		return false;
	}

	FBeastBattleState& Attacker = AttackerStates[AttackerIndex];
	FBeastBattleState& Defender = DefenderStates[TargetIndex];

	// 获取神兽基础数据
	FBeastBaseData BaseData;
	if (!DataManager->GetBeastBaseData(Attacker.BeastInstance.BeastID, BaseData))
	{
		return false;
	}

	// 检查技能索引
	if (SkillIndex < 0 || SkillIndex >= BaseData.Skills.Num())
	{
		return false;
	}

	const FBeastSkill& Skill = BaseData.Skills[SkillIndex];

	// 检查冷却时间
	if (Attacker.CurrentCooldown > 0.0f)
	{
		return false;
	}

	// 检查法力值
	if (Attacker.CurrentMana < Skill.ManaCost)
	{
		return false;
	}

	// 消耗法力值
	Attacker.CurrentMana -= Skill.ManaCost;
	Attacker.CurrentCooldown = Skill.Cooldown;

	// 执行技能效果
	FString ActionDescription;
	if (Skill.SkillType == ESkillType::Attack)
	{
		int32 Damage = CalculateDamage(Attacker, Defender, Skill.Damage, true);
		Defender.CurrentHP = FMath::Max(0, Defender.CurrentHP - Damage);
		ActionDescription = FString::Printf(TEXT("%s 使用 %s 对 %s 造成了 %d 点伤害"),
			*Attacker.BeastInstance.Nickname, *Skill.SkillName, *Defender.BeastInstance.Nickname, Damage);
	}
	else if (Skill.SkillType == ESkillType::Heal)
	{
		int32 HealAmount = Skill.HealAmount;
		Attacker.CurrentHP = FMath::Min(Attacker.BeastInstance.CurrentMaxHealth, Attacker.CurrentHP + HealAmount);
		ActionDescription = FString::Printf(TEXT("%s 使用 %s 恢复了 %d 点生命值"),
			*Attacker.BeastInstance.Nickname, *Skill.SkillName, HealAmount);
	}

	// 广播回合事件
	OnBattleTurnEvent.Broadcast(CurrentTurn, Attacker.BeastInstance.Nickname, ActionDescription);

	// 检查战斗是否结束
	if (IsBattleOver())
	{
		EndBattle(GetBattleResult());
	}
	else
	{
		EndTurn();
	}

	return true;
}

bool UBeastBattleSystem::PerformNormalAttack(int32 AttackerIndex, int32 TargetIndex, bool bIsPlayerAttacking)
{
	if (!bIsBattleActive)
	{
		return false;
	}

	TArray<FBeastBattleState>& AttackerStates = bIsPlayerAttacking ? PlayerBeastStates : EnemyBeastStates;
	TArray<FBeastBattleState>& DefenderStates = bIsPlayerAttacking ? EnemyBeastStates : PlayerBeastStates;

	if (AttackerIndex < 0 || AttackerIndex >= AttackerStates.Num() ||
		TargetIndex < 0 || TargetIndex >= DefenderStates.Num())
	{
		return false;
	}

	FBeastBattleState& Attacker = AttackerStates[AttackerIndex];
	FBeastBattleState& Defender = DefenderStates[TargetIndex];

	// 计算普通攻击伤害（攻击力的80%）
	int32 BaseDamage = FMath::RoundToInt(Attacker.BeastInstance.CurrentAttack * 0.8f);
	int32 Damage = CalculateDamage(Attacker, Defender, BaseDamage, false);

	Defender.CurrentHP = FMath::Max(0, Defender.CurrentHP - Damage);

	FString ActionDescription = FString::Printf(TEXT("%s 对 %s 造成了 %d 点伤害"),
		*Attacker.BeastInstance.Nickname, *Defender.BeastInstance.Nickname, Damage);

	// 广播回合事件
	OnBattleTurnEvent.Broadcast(CurrentTurn, Attacker.BeastInstance.Nickname, ActionDescription);

	// 检查战斗是否结束
	if (IsBattleOver())
	{
		EndBattle(GetBattleResult());
	}
	else
	{
		EndTurn();
	}

	return true;
}

void UBeastBattleSystem::EndTurn()
{
	// 更新冷却时间和恢复法力值
	for (FBeastBattleState& State : PlayerBeastStates)
	{
		if (State.CurrentCooldown > 0.0f)
		{
			State.CurrentCooldown = FMath::Max(0.0f, State.CurrentCooldown - 1.0f);
		}
		// 每回合恢复10点法力值
		State.CurrentMana = FMath::Min(100, State.CurrentMana + 10);
	}

	for (FBeastBattleState& State : EnemyBeastStates)
	{
		if (State.CurrentCooldown > 0.0f)
		{
			State.CurrentCooldown = FMath::Max(0.0f, State.CurrentCooldown - 1.0f);
		}
		State.CurrentMana = FMath::Min(100, State.CurrentMana + 10);
	}

	// 移除死亡的神兽
	RemoveDeadBeasts();

	// 如果战斗还在继续，选择下一个行动者
	if (bIsBattleActive)
	{
		SelectNextAttacker();
		if (CurrentAttackerIndex == 0)
		{
			CurrentTurn++;
		}
	}
}

bool UBeastBattleSystem::IsBattleOver() const
{
	// 检查玩家神兽是否全部死亡
	bool bAllPlayerDead = true;
	for (const FBeastBattleState& State : PlayerBeastStates)
	{
		if (State.CurrentHP > 0)
		{
			bAllPlayerDead = false;
			break;
		}
	}

	// 检查敌人神兽是否全部死亡
	bool bAllEnemyDead = true;
	for (const FBeastBattleState& State : EnemyBeastStates)
	{
		if (State.CurrentHP > 0)
		{
			bAllEnemyDead = false;
			break;
		}
	}

	return bAllPlayerDead || bAllEnemyDead;
}

EBattleResult UBeastBattleSystem::GetBattleResult() const
{
	if (!IsBattleOver())
	{
		return EBattleResult::None;
	}

	// 检查玩家神兽是否全部死亡
	bool bAllPlayerDead = true;
	for (const FBeastBattleState& State : PlayerBeastStates)
	{
		if (State.CurrentHP > 0)
		{
			bAllPlayerDead = false;
			break;
		}
	}

	return bAllPlayerDead ? EBattleResult::Defeat : EBattleResult::Victory;
}

int32 UBeastBattleSystem::CalculateDamage(const FBeastBattleState& Attacker, const FBeastBattleState& Defender, int32 BaseDamage, bool bIsSkill) const
{
	if (!DataManager)
	{
		return BaseDamage;
	}

	// 获取元素类型
	FBeastBaseData AttackerData, DefenderData;
	if (!DataManager->GetBeastBaseData(Attacker.BeastInstance.BeastID, AttackerData) ||
		!DataManager->GetBeastBaseData(Defender.BeastInstance.BeastID, DefenderData))
	{
		return BaseDamage;
	}

	// 计算元素克制
	float ElementMultiplier = GetElementMultiplier(AttackerData.Element, DefenderData.Element);

	// 计算最终伤害
	// 伤害 = (基础伤害 * 攻击力 / 防御力) * 元素克制 * 技能倍率
	float AttackDefenseRatio = (float)Attacker.BeastInstance.CurrentAttack / FMath::Max(1.0f, (float)Defender.BeastInstance.CurrentDefense);
	float SkillMultiplier = bIsSkill ? 1.2f : 1.0f; // 技能伤害增加20%

	int32 FinalDamage = FMath::RoundToInt(BaseDamage * AttackDefenseRatio * ElementMultiplier * SkillMultiplier);

	// 确保伤害至少为1
	return FMath::Max(1, FinalDamage);
}

float UBeastBattleSystem::GetElementMultiplier(EBeastElement AttackerElement, EBeastElement DefenderElement) const
{
	// 元素克制关系
	// 火 > 风 > 土 > 水 > 火
	// 光 <-> 暗 互相克制

	if (AttackerElement == DefenderElement)
	{
		return 1.0f; // 同属性无克制
	}

	// 光暗互相克制
	if ((AttackerElement == EBeastElement::Light && DefenderElement == EBeastElement::Dark) ||
		(AttackerElement == EBeastElement::Dark && DefenderElement == EBeastElement::Light))
	{
		return 1.5f; // 互相克制，伤害增加50%
	}

	// 四元素循环克制
	bool bIsEffective = false;
	if (AttackerElement == EBeastElement::Fire && DefenderElement == EBeastElement::Wind)
		bIsEffective = true;
	else if (AttackerElement == EBeastElement::Wind && DefenderElement == EBeastElement::Earth)
		bIsEffective = true;
	else if (AttackerElement == EBeastElement::Earth && DefenderElement == EBeastElement::Water)
		bIsEffective = true;
	else if (AttackerElement == EBeastElement::Water && DefenderElement == EBeastElement::Fire)
		bIsEffective = true;

	if (bIsEffective)
	{
		return 1.5f; // 克制，伤害增加50%
	}

	// 被克制
	bool bIsWeak = false;
	if (AttackerElement == EBeastElement::Fire && DefenderElement == EBeastElement::Water)
		bIsWeak = true;
	else if (AttackerElement == EBeastElement::Water && DefenderElement == EBeastElement::Earth)
		bIsWeak = true;
	else if (AttackerElement == EBeastElement::Earth && DefenderElement == EBeastElement::Wind)
		bIsWeak = true;
	else if (AttackerElement == EBeastElement::Wind && DefenderElement == EBeastElement::Fire)
		bIsWeak = true;

	if (bIsWeak)
	{
		return 0.75f; // 被克制，伤害减少25%
	}

	return 1.0f; // 无克制关系
}

void UBeastBattleSystem::SelectNextAttacker()
{
	// 简单的速度排序选择（实际可以更复杂，比如考虑行动条）
	// 这里简化处理，轮流行动
	bIsPlayerTurn = !bIsPlayerTurn;
	CurrentAttackerIndex = 0;
}

void UBeastBattleSystem::RemoveDeadBeasts()
{
	PlayerBeastStates.RemoveAll([](const FBeastBattleState& State) { return State.CurrentHP <= 0; });
	EnemyBeastStates.RemoveAll([](const FBeastBattleState& State) { return State.CurrentHP <= 0; });
}

void UBeastBattleSystem::EndBattle(EBattleResult Result)
{
	bIsBattleActive = false;

	// 计算奖励
	TArray<FBeastInstance> Rewards = CalculateBattleRewards();

	// 广播战斗结果事件
	OnBattleResultEvent.Broadcast(Result, Rewards);
}

TArray<FBeastInstance> UBeastBattleSystem::CalculateBattleRewards() const
{
	TArray<FBeastInstance> Rewards;

	// 如果胜利，给予经验和可能的掉落
	if (GetBattleResult() == EBattleResult::Victory)
	{
		// 这里可以添加掉落逻辑
		// 例如：随机掉落神兽、经验值等
	}

	return Rewards;
}
