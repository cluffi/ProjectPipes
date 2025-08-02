#pragma once

#include "CoreMinimal.h"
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
