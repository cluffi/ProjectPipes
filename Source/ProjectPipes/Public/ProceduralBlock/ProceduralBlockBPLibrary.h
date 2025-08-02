#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GlobalDefines.h"
#include "ProceduralBlockBPLibrary.generated.h"

UCLASS()
class PROJECTPIPES_API UProceduralBlockBPLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:

	UFUNCTION(BlueprintCallable, Category = "ProceduralBlock", meta = (DisplayName = "Generate Level Tree"))
	static TArray<FLevelTreeLayer> GenerateLevelTree(int32 Height, int32 Width, int32 BossLevelPeriod, int32 BossLevelDelta, int32 Depth);

private:
	static TArray<int32> GetSomeRandomNumbers(int32 Min, int32 Max, int32 Amount);
	static FLevelTreeNode* GetNodeFromTree(TArray<FLevelTreeLayer>& Tree, int32 Id);
};
