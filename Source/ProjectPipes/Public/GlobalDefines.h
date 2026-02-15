#pragma once

#include "CoreMinimal.h"
#include "UIBlock/LoadingScreen.h"
#include "UIBlock/ChangeLevel.h"
#include "UIBlock/IngameUIDataAsset.h"
#include "GlobalDefines.generated.h"

UENUM(BlueprintType)
enum class ELevelType : uint8
{
	BasicLevel,
	Town,
	Station,
	Factory,
	BossLevel
};

USTRUCT(BlueprintType)
struct FLevelTreeNode
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	int32 Id;

	UPROPERTY(BlueprintReadWrite)
	ELevelType Type;

	UPROPERTY(BlueprintReadWrite)
	TArray<int32> Inputs;

	UPROPERTY(BlueprintReadWrite)
	TArray<int32> Outputs;

	UPROPERTY(BlueprintReadWrite)
	bool bIsValid = true;

	FLevelTreeNode() = default;
	FLevelTreeNode(const FLevelTreeNode&) = default;
	FLevelTreeNode& operator=(const FLevelTreeNode&) = default;

	FLevelTreeNode(int32 _Id, ELevelType _Type)
	{
		Id = _Id;
		Type = _Type;
		Inputs = TArray<int32>();
		Outputs = TArray<int32>();
	}

	bool IsValid()
	{
		return bIsValid;
	}
};

USTRUCT(BlueprintType)
struct FLevelTreeLayer
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	bool bIsUnique;

	UPROPERTY(BlueprintReadWrite)
	int32 AmountOfNodes;

	UPROPERTY(BlueprintReadWrite)
	TArray<FLevelTreeNode> LayerNodes;
};

USTRUCT(BlueprintType)
struct FStats
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	double CharacterSpeed;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0"))
	double Hp;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0"))
	double MaxHp;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0"))
	double Level;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0", ClampMax = "100"))
	double Ultimate;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0"))
	double Cooldown;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0"))
	double TradeCurrency;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0"))
	double CraftCurrency;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0"))
	double Armor;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0"))
	double MaxArmor;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0", ClampMax = "100"))
	double FisicalResist;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0", ClampMax = "100"))
	double FireResist;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0", ClampMax = "100"))
	double IceResist;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0", ClampMax = "100"))
	double LightningResist;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0", ClampMax = "100"))
	double PoisonResist;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0", ClampMax = "100"))
	double StunResist;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0", ClampMax = "100"))
	double ThrowResist;
};

UENUM(BlueprintType)
enum class EGenerationState : uint8
{
	Initialization,
	SpawnObjects
};


USTRUCT(BlueprintType)
struct FGenerationParams
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	EGenerationState State;

	UPROPERTY(BlueprintReadWrite, meta = (ClampMin = "0", ClampMax = "100"))
	float TaskBarValue;

	UPROPERTY(BlueprintReadWrite)
	AActor* Domain;

	UPROPERTY(BlueprintReadWrite)
	int32 HISMComponentIndex;

	UPROPERTY(BlueprintReadWrite)
	int32 HISMInstanceIndex;
};

USTRUCT(BlueprintType)
struct FIngameUI
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	ULoadingScreen* LoadingScreen;

	UPROPERTY(BlueprintReadWrite)
	UChangeLevel* ChangeLevel;
};
