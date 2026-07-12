#include "ProceduralBlock/ProceduralSubsystem.h"
#include "ProceduralBlock/GenerationPrimaryDataAsset.h"
#include "ProceduralBlock/GenerationDataAsset.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/AssetManager.h"
#include "Global/CustomGameInstance.h"
#include "MainBlock/TownLevelContentPrimaryDataAsset.h"
#include <MainBlock/MainSubsystem.h>

TArray<FLevelTreeLayer> UProceduralSubsystem::GenerateLevelTree(int32 Height, int32 Width, int32 BossLevelPeriod, int32 BossLevelDelta, int32 Depth, int32 Outputs)
{
	if (Width < 2)
		Width = 2;

	if (Outputs < 1)
		Outputs = 1;

	if (Height < 2)
		Height = 2;

	if (Depth < 1)
		Depth = 1;

	if (BossLevelPeriod < 1)
		BossLevelPeriod = 1;

	if (BossLevelDelta < 0)
		BossLevelDelta = 0;

	if (BossLevelDelta > BossLevelPeriod)
		BossLevelDelta = BossLevelPeriod;

	LevelTree.Init(FLevelTreeLayer(), Height);

	int32 Unique = 0;
	int32 Id = 0;

	for (int32 i = 0; i < Height; i++)
	{
		if (i == Height - 1)
		{
			LevelTree[i].bIsUnique = true;
			break;
		}

		if (i == Unique && i != Height - 2)
		{
			LevelTree[i].bIsUnique = true;

			Unique = i + BossLevelPeriod;
			int32 Delta = FMath::RandRange(0, BossLevelDelta);
			FMath::RandBool() ? Unique += Delta : Unique -= Delta;
		}
	}

	for (FLevelTreeLayer& TreeLayer : LevelTree)
	{
		if (TreeLayer.bIsUnique)
		{
			TreeLayer.AmountOfNodes = 1;
			TreeLayer.LayerNodes.Add(FLevelTreeNode(Id++, ELevelType::BossLevel));
		}
		else
		{
			TreeLayer.AmountOfNodes = FMath::RandRange(2, Width);

			for (int32 i = 0; i < TreeLayer.AmountOfNodes; i++)
			{
				ELevelType TypeOfLevel;
				float Probability = FMath::FRand();

				if (Probability + 0.2 >= 1)
				{
					TypeOfLevel = ELevelType::Station;
				}
				else if (Probability + 0.4 >= 1)
				{
					TypeOfLevel = ELevelType::Factory;
				}
				else if (Probability + 0.6 >= 1)
				{
					TypeOfLevel = ELevelType::Shop;
				}
				else
				{
					TypeOfLevel = ELevelType::Town;
				}

				TreeLayer.LayerNodes.Add(FLevelTreeNode(Id++, TypeOfLevel));
			}
		}
	}

	Id--;

	for (int32 i = 0; i < LevelTree.Num() - 1; i++)
	{
		int32 LastId;
		FLevelTreeLayer& Layer = LevelTree[i];

		for (int32 k = 1; k <= Depth; k++)
		{
			LastId = LevelTree[i + k].LayerNodes.Last().Id;

			if (LevelTree[i + k].bIsUnique)
				break;
		}

		for (int32 j = 0; j < Layer.LayerNodes.Num(); j++)
		{
			FLevelTreeNode& Node = Layer.LayerNodes[j];
			int32 AmountOfOutputs = FMath::RandRange(1, Outputs);
			
			Layer.LayerNodes[j].Outputs = GetSomeRandomUniqueNumbers(LevelTree[i + 1].LayerNodes[0].Id, LastId, AmountOfOutputs);

			for (int32 Target : Layer.LayerNodes[j].Outputs)
			{
				GetNodeFromTreeById(Target)->Inputs.Add(Node.Id);
			}
		}
	}


	for (int32 i = LevelTree.Num() - 1; i > 0; i--)
	{
		int32 LastId;
		FLevelTreeLayer& Layer = LevelTree[i];

		for (int32 k = 1; k <= Depth; k++)
		{
			LastId = LevelTree[i - k].LayerNodes[0].Id;

			if (LevelTree[i - k].bIsUnique)
				break;
		}

		for (int32 j = Layer.LayerNodes.Num() - 1; j >= 0; j--)
		{
			FLevelTreeNode& Node = Layer.LayerNodes[j];

			if (Node.Inputs.IsEmpty())
			{
				int32 InputNode = FMath::RandRange(LastId, LevelTree[i - 1].LayerNodes.Last().Id);

				Layer.LayerNodes[j].Inputs.Add(InputNode);

				GetNodeFromTreeById(InputNode)->Outputs.Add(Node.Id);
			}
		}
	}

	LevelTree[0].LayerNodes[0].Type = ELevelType::Town;


	for (const FLevelTreeLayer& Layer : LevelTree)
	{
		UE_LOG(LogTemp, Log, TEXT("Amount of nodes: %d"), Layer.AmountOfNodes);
		for (const FLevelTreeNode& Node: Layer.LayerNodes)
		{
			UE_LOG(LogTemp, Log, TEXT("Id: %d Type of level: %d"), Node.Id, Node.Type);
			for (int32 in : Node.Inputs)
			{
				UE_LOG(LogTemp, Log, TEXT("Input: %d"), in);
			}
			for (int32 out : Node.Outputs)
			{
				UE_LOG(LogTemp, Log, TEXT("Output: %d"), out);
			}
		}
	}

	return LevelTree;
}

TArray<int32> UProceduralSubsystem::GetSomeRandomUniqueNumbers(int32 Min, int32 Max, int32 Amount)
{
	TArray<int32> Result = TArray<int32>();
	int32 RandValue;

	if (Amount <= 0 || Max - Min < 0)
		return Result;

	if (Max - Min < Amount)
		Amount = Max - Min + 1;

	for (int32 i = 0; i < Amount; i++)
	{
		RandValue = FMath::RandRange(Min, Max);
		if (!Result.Contains(RandValue))
		{
			Result.Add(RandValue);
		}
		else
		{
			i--;
		}
	}

	return Result;
}

FLevelTreeNode* UProceduralSubsystem::GetNodeFromTreeById(int32 Id)
{
	for (FLevelTreeLayer& Layer : LevelTree)
	{
		for (FLevelTreeNode& Node : Layer.LayerNodes)
		{
			if (Node.Id == Id)
				return &Node;
		}
	}

	return nullptr;
}

void UProceduralSubsystem::GetNodeFromTreeById(int32 Id, FLevelTreeNode& ResultNode)
{
	for (FLevelTreeLayer& Layer : LevelTree)
	{
		for (FLevelTreeNode& Node : Layer.LayerNodes)
		{
			if (Node.Id == Id)
			{
				ResultNode = Node;
				return;
			}
		}
	}
	ResultNode.bIsValid = false;
}

void UProceduralSubsystem::GenerateRoad(FVector Location, FRoad Road, FGeneration& GenerationStruct)
{
	FPrimaryAssetId AssetId = FPrimaryAssetId(FPrimaryAssetType(UTownLevelContentPrimaryDataAsset::StaticClass()->GetFName()), FName(TEXT("TownLevelContentDataAsset")));

	UAssetManager* AssetManager = UAssetManager::GetIfInitialized();

	UTownLevelContentPrimaryDataAsset* TownLevelContentDataAsset = Cast<UTownLevelContentPrimaryDataAsset>(AssetManager->GetPrimaryAssetObject(AssetId));

	if (!TownLevelContentDataAsset)
	{
		UE_LOG(LogTemp, Error, TEXT("Cast UObject to UTownLevelContentPrimaryDataAsset failed"));
		return;
	}

	UGenerationDataAsset* RoadsDataAsset = TownLevelContentDataAsset->RoadsDataAsset;

	if (!RoadsDataAsset->GenerationChunks.Num())
	{
		UE_LOG(LogTemp, Warning, TEXT("Array DistrictsDataAsset->GenerationChunks is empty"));
		return;
	}

	FGeneration RoadGen = RoadsDataAsset->GenerationChunks[FMath::RandHelper(RoadsDataAsset->GenerationChunks.Num())];

	MergeGenerationStructs(GenerationStruct, RoadGen, Location);
}

void UProceduralSubsystem::GenerateCross(FVector Location)
{

}

void UProceduralSubsystem::GenerateDistrict(FVector DistrictLocation, FGeneration& GenerationStruct)
{
	//FString Path;

	/*Path = TEXT("UGenerationPrimaryDataAsset'/Game/ProceduralBlock/Data/DataAssets/CityBaseMeshesDataAsset.CityBaseMeshesDataAsset'");
	FSoftObjectPath GenerationPrimaryDataAsset(Path);
	UGenerationPrimaryDataAsset* Asset = Cast<UGenerationPrimaryDataAsset>(GenerationPrimaryDataAsset.TryLoad());
	if (!Asset)
	{
		UE_LOG(LogTemp, Log, TEXT("Can't load asset: %s"), *Path);
		return;
	}*/

	//UGenerationPrimaryDataAsset* Asset;
	//UAssetManager* AssetManager = UAssetManager::GetIfInitialized();
	//FPrimaryAssetId AssetId = FPrimaryAssetId(UGenerationPrimaryDataAsset::StaticClass()->GetFName(), TEXT("CityBaseMeshesDataAsset"));

	//if (!AssetManager->GetPrimaryAssetObject(AssetId))
	//{
	//	Asset = Cast<UGenerationPrimaryDataAsset>(AssetManager->LoadPrimaryAsset(AssetId, TArray<FName>{TEXT("Town")}, FStreamableDelegate::CreateStatic(& UProceduralBlockBPLibrary::Loaded)).Get()->GetLoadedAsset());
	//	
	//	if (IsValid(Asset))
	//	{
	//		UE_LOG(LogTemp, Log, TEXT("Loaded"));
	//	}
	//	else
	//	{
	//		UE_LOG(LogTemp, Log, TEXT("Not loaded"));
	//		return;
	//	}
	//}
	//else
	//{
	//	Asset = Cast<UGenerationPrimaryDataAsset>(AssetManager->GetPrimaryAssetObject(AssetId));
	//	UE_LOG(LogTemp, Log, TEXT("Alredy loaded"));
	//}

	//double Start = FPlatformTime::Seconds();
	
	//Path = TEXT("UGenerationDataAsset'/Game/ProceduralBlock/Data/DataAssets/DistrictsDataAsset.DistrictsDataAsset'");
	//FSoftObjectPath DistrictsDataAsset(Path);
	//UGenerationDataAsset* LoadedDistrictsDataAsset = Cast<UGenerationDataAsset>(DistrictsDataAsset.TryLoad());
	//if (!LoadedDistrictsDataAsset)
	//{
	//	UE_LOG(LogTemp, Warning, TEXT("Can't load asset: %s"), *Path);
	//	return;
	//}

	//UGenerationDataAsset* DistrictsDataAsset = GameInstance->IngameContentDataAsset->LevelContentDataAsset->AssetsForLevelType.Find(ELevelType::Town)->PrimaryDataAssets;
	FPrimaryAssetId AssetId = FPrimaryAssetId(FPrimaryAssetType(UTownLevelContentPrimaryDataAsset::StaticClass()->GetFName()), FName(TEXT("TownLevelContentDataAsset")));
	
	//FPrimaryAssetId IngameContentAssetId = FPrimaryAssetId(FPrimaryAssetType(UTownLevelContentPrimaryDataAsset::StaticClass()->GetFName()), FName(TEXT("IngameContentDataAsset")));
	
	UAssetManager* AssetManager = UAssetManager::GetIfInitialized();
	//for (const FPrimaryAssetId& AssetId : AssetsToLoad)
	//{

	//UGenerationDataAsset* DistrictsDataAsset = Cast<UGenerationDataAsset>(AssetManager->GetPrimaryAssetObject(AssetId));
	//}

	UTownLevelContentPrimaryDataAsset* TownLevelContentDataAsset = Cast<UTownLevelContentPrimaryDataAsset>(AssetManager->GetPrimaryAssetObject(AssetId));

	if (!TownLevelContentDataAsset)
	{
		UE_LOG(LogTemp, Error, TEXT("Cast UObject to UTownLevelContentPrimaryDataAsset failed"));
		return;
	}

	UGenerationDataAsset* DistrictsDataAsset = TownLevelContentDataAsset->DistrictsDataAsset;

	/*if (FPlatformTime::Seconds() - Start > 0.1)
	{
		UE_LOG(LogTemp, Warning, TEXT("Asset %s has loading time more than 0.1 s"), *Path);
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("Asset loading time is %f s"), FPlatformTime::Seconds() - Start);
	}*/

	if (!DistrictsDataAsset->GenerationChunks.Num())
	{
		UE_LOG(LogTemp, Warning, TEXT("Array DistrictsDataAsset->GenerationChunks is empty"));
		return;
	}

	FGeneration District = DistrictsDataAsset->GenerationChunks[FMath::RandHelper(DistrictsDataAsset->GenerationChunks.Num())]; // Get random district

	MergeGenerationStructs(GenerationStruct, District, DistrictLocation);

	//GenerationStruct.GenerationElements.Append(District.GenerationElements);

}

void UProceduralSubsystem::MergeGenerationStructs(FGeneration& SourceGenerationStruct, const FGeneration& GenerationStructToAppend, FVector TranslationOffset = FVector::ZeroVector)
{
	for (const FGenerationElement& GenerationElement : GenerationStructToAppend.GenerationElements)
	{
		bool bIsMeshExist = false;

		for (FGenerationElement& SourceGenerationElement : SourceGenerationStruct.GenerationElements)
		{
			if (SourceGenerationElement.Mesh == GenerationElement.Mesh)
			{
				for (FTransform Transform : GenerationElement.Transforms)
				{
					Transform.SetLocation(TranslationOffset + Transform.GetLocation());
					SourceGenerationElement.Transforms.Add(Transform);
					bIsMeshExist = true;
				}
			}
		}

		if (!bIsMeshExist)
		{
			FGenerationElement NewGenerationElement = GenerationElement;
			for (FTransform& Transform : NewGenerationElement.Transforms)
			{
				Transform.SetLocation(TranslationOffset + Transform.GetLocation());
			}

			SourceGenerationStruct.GenerationElements.Add(NewGenerationElement);
		}
	}
}

void UProceduralSubsystem::GenerateTown(int32 Width, int32 Height, int32 OffsetX, int32 OffsetY, FVector DistrictHalfBounds, float CrossHalfBound, FGeneration& GenerationStruct)
{
	if (Width < 1)
		Width = 1;

	if (Height < 1)
		Height = 1;

	if (OffsetX < 0)
		OffsetX = 0;

	if (OffsetY < 0)
		OffsetY = 0;

	FVector LastPoint = FVector::ZeroVector;
	FRoad None(ERoadType::None, 0), Narrow(ERoadType::Narrow, 1), Medium(ERoadType::Medium, 2), Wide(ERoadType::Wide, 3);
	int32 NarrowStreetX = 100, NarrowStreetY = 200, MediumStreetX = 200, MediumStreetY = 400, WideStreetX = 400, WideStreetY = 800;
	FRoad CurrentRoad = None;
	
	for (int32 i = 0; i < Height; i++) // Y coordinate
	{
		for (int32 j = 0; j < Width; j++) // X coordinate
		{
			GenerateDistrict(LastPoint + DistrictHalfBounds, GenerationStruct);

			//Vertical roads
			CurrentRoad = None;
			if (j % NarrowStreetX + OffsetX == 0)
				CurrentRoad = Narrow;
			if (j % MediumStreetX + OffsetX == 0)
				CurrentRoad = Medium;
			if (j % WideStreetX + OffsetX == 0)
				CurrentRoad = Wide;

			GenerateRoad(
				FVector(LastPoint.X - CrossHalfBound, LastPoint.Y + DistrictHalfBounds.Y, LastPoint.Z),
				CurrentRoad, GenerationStruct);

			if (j == Width - 1)
			{
				CurrentRoad = None;
				if (j + 1 % NarrowStreetX + OffsetX == 0)
					CurrentRoad = Narrow;
				if (j + 1 % MediumStreetX + OffsetX == 0)
					CurrentRoad = Medium;
				if (j + 1 % WideStreetX + OffsetX == 0)
					CurrentRoad = Wide;

				GenerateRoad(
					FVector(LastPoint.X + DistrictHalfBounds.X * 2 + CrossHalfBound, LastPoint.Y + DistrictHalfBounds.Y, LastPoint.Z),
					CurrentRoad, GenerationStruct);
			}

			//Horizontal roads
			CurrentRoad = None;
			if (i % NarrowStreetY + OffsetY == 0)
				CurrentRoad = Narrow;
			if (i % MediumStreetY + OffsetY == 0)
				CurrentRoad = Medium;
			if (i % WideStreetY + OffsetY == 0)
				CurrentRoad = Wide;

			GenerateRoad(
				FVector(LastPoint.X + DistrictHalfBounds.X, LastPoint.Y - CrossHalfBound, LastPoint.Z),
				CurrentRoad, GenerationStruct);


			if (i == Height - 1)
			{
				CurrentRoad = None;
				if (i + 1 % NarrowStreetY + OffsetY == 0)
					CurrentRoad = Narrow;
				if (i + 1 % MediumStreetY + OffsetY == 0)
					CurrentRoad = Medium;
				if (i + 1 % WideStreetY + OffsetY == 0)
					CurrentRoad = Wide;

				GenerateRoad(
					FVector(LastPoint.X + DistrictHalfBounds.X, LastPoint.Y + DistrictHalfBounds.Y * 2 + CrossHalfBound, LastPoint.Z),
					CurrentRoad, GenerationStruct);
			}

			LastPoint.X += DistrictHalfBounds.X * 2 + CrossHalfBound * 2;
		}

		LastPoint.Y += DistrictHalfBounds.Y * 2 + CrossHalfBound * 2;
		LastPoint.X = 0;
	}
}

bool UProceduralSubsystem::GenerateLocation(const FGeneration& GenerationStruct)
{
	UWorld* World = GetWorld();

	switch (GenerationParams.State)
	{
	case EGenerationState::Initialization:
	{
		FVector Location(0.0f, 0.0f, 0.0f);
		FRotator Rotation(0.0f, 0.0f, 0.0f);
		FActorSpawnParameters SpawnInfo;
		GenerationParams.Domain = World->SpawnActor<AActor>(Location, Rotation, SpawnInfo);
		GenerationParams.State = EGenerationState::SpawnObjects;
		GenerationParams.HISMComponentIndex = 0;
		GenerationParams.HISMInstanceIndex = 0;
		UE_LOG(LogTemp, Log, TEXT("Domain pointer: %d"), GenerationParams.Domain);
		UE_LOG(LogTemp, Log, TEXT("Initialization was ended"));
		return true;
	}
	case EGenerationState::SpawnObjects:
	{
		double Start = FPlatformTime::Seconds();

		if (!GenerationParams.Domain)
		{
			UE_LOG(LogTemp, Error, TEXT("Domain Actor dosen't exist"));
			return false;
		}

		//TArray<UInstancedStaticMeshComponent*> HISMCs;
		//GameInstance->GenerationParams.Domain->GetComponents(HISMCs);
		for (int32 i = GenerationParams.HISMComponentIndex; i < GenerationStruct.GenerationElements.Num(); i++)
		//for (const FGenerationElement& GenerationElement : GenerationStruct.GenerationElements)
		{
			const FGenerationElement& GenerationElement = GenerationStruct.GenerationElements[i];
			//bool bIsHISMExist = false;

			//for (UInstancedStaticMeshComponent* HISMC : HISMCs)
			//{
			//	if (FSoftObjectPath(HISMC->GetStaticMesh()) == GenerationElement.Mesh.ToSoftObjectPath())
			//	{
			//		bIsHISMExist = true;

			//		for (const FTransform& Transform : GenerationElement.Transforms)
			//		{
			//			HISMC->AddInstance(Transform);
			//		}
			//		break;
			//	}
			//}

			UInstancedStaticMeshComponent* NewHISMC = Cast<UInstancedStaticMeshComponent>(GenerationParams.Domain->AddComponentByClass(UInstancedStaticMeshComponent::StaticClass(), false, FTransform(), false));
			//HISMCs.Add(NewHISMC);
			NewHISMC->SetStaticMesh(GenerationElement.Mesh);
			for (int32 j = GenerationParams.HISMInstanceIndex; j < GenerationElement.Transforms.Num(); j++)
			//for (const FTransform& Transform : GenerationElement.Transforms)
			{
				NewHISMC->AddInstance(GenerationElement.Transforms[j]);

				double End = FPlatformTime::Seconds();
				if (End - Start >= GenerationFrameTime)
				{
					if (j == GenerationElement.Transforms.Num() - 1)
					{
						GenerationParams.HISMComponentIndex = i + 1;
						GenerationParams.HISMInstanceIndex = 0;
					}
					else
					{
						GenerationParams.HISMComponentIndex = i;
						GenerationParams.HISMInstanceIndex = j + 1;
					}
					UE_LOG(LogTemp, Log, TEXT("Generation step time: %f ms, i: %d, j: %d, %d, %d"), (End - Start)*1000, i, j, GenerationStruct.GenerationElements.Num(), GenerationElement.Transforms.Num());
					return true;
				}
			}
		}
	}
	}
	return false;
}

void UProceduralSubsystem::GenerateLevel(ELevelType LevelType)
{
	FGeneration GenerationStruct;

	switch (LevelType)
	{
	case ELevelType::Town:
		GenerateTown(5, 3, 0, 0, FVector(1000.f, 1000.f, 0), 300, GenerationStruct);
		break;
	case ELevelType::Shop:
		GenerateTown(5, 4, 0, 0, FVector(1000.f, 1000.f, 0), 300, GenerationStruct);
		break;
	}

	GenerationParams.State = EGenerationState::Initialization;

	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda(
		[GenerationStruct, this](float Delta)
		{
			bool bIsNotCompleted;

			bIsNotCompleted = GenerateLocation(GenerationStruct);
			if (!bIsNotCompleted)
			{
				GetGameInstance()->GetSubsystem<UMainSubsystem>()->OnLevelGenerated();
			}
			return bIsNotCompleted;
		}));
}