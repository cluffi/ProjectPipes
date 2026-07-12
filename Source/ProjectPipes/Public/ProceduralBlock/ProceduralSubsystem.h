#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GlobalDefines.h"
#include "ProceduralBlockDefines.h"
#include "ProceduralSubsystem.generated.h"

UCLASS()
class PROJECTPIPES_API UProceduralSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ProceduralSubsystem")
	int32 CurrentLevelId;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ProceduralSubsystem")
	float GenerationFrameTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ProceduralSubsystem")
	TArray<FLevelTreeLayer> LevelTree;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ProceduralSubsystem")
	double LoadingTimeStart;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ProceduralSubsystem")
	FGenerationParams GenerationParams;

	UFUNCTION(BlueprintCallable, Category = "ProceduralSubsystem", meta = (DisplayName = "Generate Level Tree"))
	TArray<FLevelTreeLayer> GenerateLevelTree(int32 Height, int32 Width, int32 BossLevelPeriod, int32 BossLevelDelta, int32 Depth, int32 Outputs);

	FLevelTreeNode* GetNodeFromTreeById(int32 Id);

private:

	TArray<int32> GetSomeRandomUniqueNumbers(int32 Min, int32 Max, int32 Amount);

public:
	UFUNCTION(BlueprintCallable, Category = "ProceduralSubsystem", meta = (DisplayName = "Get Node From Tree by Id"))
	void GetNodeFromTreeById(int32 Id, FLevelTreeNode& ResultNode);

	UFUNCTION(BlueprintCallable, Category = "ProceduralSubsystem", meta = (DisplayName = "Generate Road"))
	void GenerateRoad(FVector Location, FRoad Road, FGeneration& GenerationStruct);

	UFUNCTION(BlueprintCallable, Category = "ProceduralSubsystem", meta = (DisplayName = "Generate Cross"))
	void GenerateCross(FVector Location);

	UFUNCTION(BlueprintCallable, Category = "ProceduralSubsystem", meta = (DisplayName = "Generate District"))
	void GenerateDistrict(FVector Location, FGeneration& District);

	UFUNCTION(BlueprintCallable, Category = "ProceduralSubsystem", meta = (DisplayName = "Generate Town"))
	void GenerateTown(int32 Width, int32 Height, int32 OffsetX, int32 OffsetY, FVector DistrictHalfBounds, float CrossHalfBound, FGeneration& GenerationStruct);
	
	UFUNCTION(Category = "ProceduralSubsystem", meta = (DisplayName = "Generate Location"))
	bool GenerateLocation(const FGeneration& GenerationStruct);

	UFUNCTION(Category = "ProceduralSubsystem", meta = (DisplayName = "Merge Generation Structs"))
	void MergeGenerationStructs(FGeneration& SourceGenerationStruct, const FGeneration& GenerationStructToAppend, FVector TranslationOffset);

	UFUNCTION(BlueprintCallable, Category = "ProceduralSubsystem", meta = (DisplayName = "Generate Level"))
	void GenerateLevel(ELevelType LevelType);
};
