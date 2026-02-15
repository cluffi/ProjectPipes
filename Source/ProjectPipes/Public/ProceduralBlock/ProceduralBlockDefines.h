#pragma once

#include "CoreMinimal.h"
#include "ProceduralBlockDefines.generated.h"

UENUM(BlueprintType)
enum class ERoadType : uint8
{
	None,
	Narrow,
	Medium,
	Wide
};

USTRUCT(BlueprintType)
struct FRoad
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ERoadType Type;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	double RoadWidth;
};

USTRUCT(BlueprintType)
struct FGenerationElement
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<UStaticMesh> Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FTransform> Transforms;
};

USTRUCT(BlueprintType)
struct FGeneration
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FGenerationElement> GenerationElements;
};
