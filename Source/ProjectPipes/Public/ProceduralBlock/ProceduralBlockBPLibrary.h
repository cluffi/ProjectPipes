#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GlobalDefines.h"
#include "ProceduralBlockDefines.h"
#include "ProceduralBlockBPLibrary.generated.h"

UCLASS()
class PROJECTPIPES_API UProceduralBlockBPLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:

	UFUNCTION(BlueprintCallable, Category = "ProceduralBlock", meta = (DisplayName = "Generate Level Tree"))
	static TArray<FLevelTreeLayer> GenerateLevelTree(int32 Height, int32 Width, int32 BossLevelPeriod, int32 BossLevelDelta, int32 Depth, int32 Outputs);

	static FLevelTreeNode* GetNodeFromTreeById(TArray<FLevelTreeLayer>& Tree, int32 Id);

private:

	static TArray<int32> GetSomeRandomUniqueNumbers(int32 Min, int32 Max, int32 Amount);

public:
	UFUNCTION(BlueprintCallable, Category = "ProceduralBlock", meta = (DisplayName = "Get Node From Tree by Id"))
	static void GetNodeFromTreeById(TArray<FLevelTreeLayer> Tree, int32 Id, FLevelTreeNode& ResultNode);

	UFUNCTION(BlueprintCallable, Category = "ProceduralBlock", meta = (DisplayName = "Generate Road", WorldContext = "WorldContextObject"))
	static void GenerateRoad(FVector Start, FVector End, FRoad Road, UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "ProceduralBlock", meta = (DisplayName = "Generate District", WorldContext = "WorldContextObject"))
	static void GenerateDistrict(FVector Location, FGeneration& District, UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "ProceduralBlock", meta = (DisplayName = "Generate Cross", WorldContext = "WorldContextObject"))
	static void GenerateCross(FVector Location, UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "ProceduralBlock", meta = (DisplayName = "Generate Town", WorldContext = "WorldContextObject"))
	static void GenerateTown(int32 Width, int32 Height, int32 OffsetX, int32 OffsetY, FVector DistrictHalfBounds, int32 CrossLeage, FGeneration& GenerationStruct, UObject* WorldContextObject);
	
	UFUNCTION(Category = "ProceduralBlock", meta = (DisplayName = "Generate Location"))
	static bool GenerateLocation(const FGeneration& GenerationStruct, TWeakObjectPtr<UWorld> World);

	UFUNCTION(Category = "ProceduralBlock", meta = (DisplayName = "Merge Generation Structs"))
	static void MergeGenerationStructs(FGeneration& SourceGenerationStruct, const FGeneration& GenerationStructToAppend, FVector TranslationOffset);

};
