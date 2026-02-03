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

	ERoadType Type;
	double RoadWidth;
};

USTRUCT(BlueprintType)
struct FDistrictElement
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<UStaticMesh> Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FTransform> Transforms;
};

USTRUCT(BlueprintType)
struct FDistrict
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FDistrictElement> DistrictElements;
};
