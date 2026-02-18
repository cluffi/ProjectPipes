#include "ProceduralBlock/ProceduralBlockBPLibrary.h"
#include "ProceduralBlock/GenerationPrimaryDataAsset.h"
#include "ProceduralBlock/GenerationDataAsset.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/AssetManager.h"
#include "Global/CustomGameInstance.h"

TArray<FLevelTreeLayer> UProceduralBlockBPLibrary::GenerateLevelTree(int32 Height, int32 Width, int32 BossLevelPeriod, int32 BossLevelDelta, int32 Depth, int32 Outputs)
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

	TArray<FLevelTreeLayer> Tree;
	Tree.Init(FLevelTreeLayer(), Height);

	int32 Unique = 0;
	int32 Id = 0;

	for (int32 i = 0; i < Height; i++)
	{
		if (i == Height - 1)
		{
			Tree[i].bIsUnique = true;
			break;
		}

		if (i == Unique && i != Height - 2)
		{
			Tree[i].bIsUnique = true;

			Unique = i + BossLevelPeriod;
			int32 Delta = FMath::RandRange(0, BossLevelDelta);
			FMath::RandBool() ? Unique += Delta : Unique -= Delta;
		}
	}

	for (FLevelTreeLayer& TreeLayer : Tree)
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
					TypeOfLevel = ELevelType::Town;
				}
				else
				{
					TypeOfLevel = ELevelType::BasicLevel;
				}

				TreeLayer.LayerNodes.Add(FLevelTreeNode(Id++, TypeOfLevel));
			}
		}
	}

	Id--;

	for (int32 i = 0; i < Tree.Num() - 1; i++)
	{
		int32 LastId;
		FLevelTreeLayer& Layer = Tree[i];

		for (int32 k = 1; k <= Depth; k++)
		{
			LastId = Tree[i + k].LayerNodes.Last().Id;

			if (Tree[i + k].bIsUnique)
				break;
		}

		for (int32 j = 0; j < Layer.LayerNodes.Num(); j++)
		{
			FLevelTreeNode& Node = Layer.LayerNodes[j];
			int32 AmountOfOutputs = FMath::RandRange(1, Outputs);
			
			Layer.LayerNodes[j].Outputs = GetSomeRandomUniqueNumbers(Tree[i + 1].LayerNodes[0].Id, LastId, AmountOfOutputs);

			for (int32 Target : Layer.LayerNodes[j].Outputs)
			{
				GetNodeFromTreeById(Tree, Target)->Inputs.Add(Node.Id);
			}
		}
	}


	for (int32 i = Tree.Num() - 1; i > 0; i--)
	{
		int32 LastId;
		FLevelTreeLayer& Layer = Tree[i];

		for (int32 k = 1; k <= Depth; k++)
		{
			LastId = Tree[i - k].LayerNodes[0].Id;

			if (Tree[i - k].bIsUnique)
				break;
		}

		for (int32 j = Layer.LayerNodes.Num() - 1; j >= 0; j--)
		{
			FLevelTreeNode& Node = Layer.LayerNodes[j];

			if (Node.Inputs.IsEmpty())
			{
				int32 InputNode = FMath::RandRange(LastId, Tree[i - 1].LayerNodes.Last().Id);

				Layer.LayerNodes[j].Inputs.Add(InputNode);

				GetNodeFromTreeById(Tree, InputNode)->Outputs.Add(Node.Id);
			}
		}
	}

	Tree[0].LayerNodes[0].Type = ELevelType::BasicLevel;


	for (const FLevelTreeLayer& Layer : Tree)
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

	return Tree;
}

TArray<int32> UProceduralBlockBPLibrary::GetSomeRandomUniqueNumbers(int32 Min, int32 Max, int32 Amount)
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

FLevelTreeNode* UProceduralBlockBPLibrary::GetNodeFromTreeById(TArray<FLevelTreeLayer>& Tree, int32 Id)
{
	for (FLevelTreeLayer& Layer : Tree)
	{
		for (FLevelTreeNode& Node : Layer.LayerNodes)
		{
			if (Node.Id == Id)
				return &Node;
		}
	}

	return nullptr;
}

void UProceduralBlockBPLibrary::GetNodeFromTreeById(TArray<FLevelTreeLayer> Tree, int32 Id, FLevelTreeNode& ResultNode)
{
	for (FLevelTreeLayer& Layer : Tree)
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

void UProceduralBlockBPLibrary::GenerateRoad(FVector Start, FVector End, FRoad Road, UObject* WorldContextObject)
{

}

void UProceduralBlockBPLibrary::GenerateDistrict(FVector DistrictLocation, FGeneration& GenerationStruct, UObject* WorldContextObject)
{
	FString Path;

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

	Path = TEXT("UGenerationDataAsset'/Game/ProceduralBlock/Data/DataAssets/DistrictsDataAsset.DistrictsDataAsset'");
	FSoftObjectPath DistrictsDataAsset(Path);
	UGenerationDataAsset* LoadedDistrictsDataAsset = Cast<UGenerationDataAsset>(DistrictsDataAsset.TryLoad());
	if (!LoadedDistrictsDataAsset)
	{
		UE_LOG(LogTemp, Warning, TEXT("Can't load asset: %s"), *Path);
		return;
	}

	FGeneration District = LoadedDistrictsDataAsset->Districts[FMath::RandHelper(LoadedDistrictsDataAsset->Districts.Num())]; // Get random district

	MergeGenerationStructs(GenerationStruct, District, DistrictLocation);

	//GenerationStruct.GenerationElements.Append(District.GenerationElements);

}

void UProceduralBlockBPLibrary::MergeGenerationStructs(FGeneration& SourceGenerationStruct, const FGeneration& GenerationStructToAppend, FVector TranslationOffset = FVector::ZeroVector)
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

void UProceduralBlockBPLibrary::GenerateCross(FVector Location, UObject* WorldContextObject)
{

}

void UProceduralBlockBPLibrary::GenerateTown(int32 Width, int32 Height, int32 OffsetX, int32 OffsetY, FVector DistrictHalfBounds, int32 CrossLeage, FGeneration& GenerationStruct, UObject* WorldContextObject)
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
			/*FVector Location(0.0f, 0.0f, 0.0f);
			FRotator Rotation(0.0f, 0.0f, 0.0f);
			FActorSpawnParameters SpawnInfo;
			UWorld* World = GEngine->GetWorldFromContextObjectChecked(WorldContextObject);
			AActor* Domain = World->SpawnActor<AActor>(Location, Rotation, SpawnInfo);*/

			GenerateDistrict(LastPoint + DistrictHalfBounds, GenerationStruct, WorldContextObject);
			LastPoint.X += DistrictHalfBounds.X * 2;

			CurrentRoad = None;

			if (j % NarrowStreetX + OffsetX == 0)
				CurrentRoad = Narrow;
			
			if (j % MediumStreetX + OffsetX == 0)
				CurrentRoad = Medium;
			
			if (j % WideStreetX + OffsetX == 0)
				CurrentRoad = Wide;

			GenerateRoad(
				FVector(LastPoint.X - DistrictHalfBounds.X * 2 + CrossLeage, LastPoint.Y - CurrentRoad.RoadWidth / 2, LastPoint.Z),
				FVector(LastPoint.X - CrossLeage, LastPoint.Y - CurrentRoad.RoadWidth / 2, LastPoint.Z),
				CurrentRoad, WorldContextObject);
			
			if (i == Height - 1)
			{
				GenerateRoad(
					FVector(LastPoint.X - CrossLeage, LastPoint.Y + DistrictHalfBounds.Y * 2 + CurrentRoad.RoadWidth, LastPoint.Z),
					FVector(LastPoint.X - DistrictHalfBounds.X * 2 + CrossLeage, LastPoint.Y + DistrictHalfBounds.Y * 2 + CurrentRoad.RoadWidth, LastPoint.Z),
					CurrentRoad, WorldContextObject);
			}

			CurrentRoad = None;

			if (i % NarrowStreetY + OffsetY == 0)
				CurrentRoad = Narrow;

			if (i % MediumStreetY + OffsetY == 0)
				CurrentRoad = Medium;

			if (i % WideStreetY + OffsetY == 0)
				CurrentRoad = Wide;

			GenerateRoad(
				FVector(LastPoint.X - DistrictHalfBounds.X * 2 - CurrentRoad.RoadWidth / 2, LastPoint.Y + CrossLeage, LastPoint.Z),
				FVector(LastPoint.X - DistrictHalfBounds.X * 2 - CurrentRoad.RoadWidth / 2, LastPoint.Y + DistrictHalfBounds.Y * 2 - CrossLeage, LastPoint.Z),
				CurrentRoad, WorldContextObject);
		}

		GenerateRoad(
			FVector(LastPoint.X + CurrentRoad.RoadWidth, LastPoint.Y + CrossLeage, LastPoint.Z),
			FVector(LastPoint.X + CurrentRoad.RoadWidth, LastPoint.Y + DistrictHalfBounds.Y * 2 - CrossLeage, LastPoint.Z),
			CurrentRoad, WorldContextObject);

		LastPoint.Y += DistrictHalfBounds.Y * 2;
		LastPoint.X = 0;
	}
}


bool UProceduralBlockBPLibrary::GenerateLocation(const FGeneration& GenerationStruct, TWeakObjectPtr<UWorld> World)
{
	if (!World.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("TWeakObjectPtr<UWorld> is invalid"));
		return false;
	}

	UCustomGameInstance* GameInstance = Cast<UCustomGameInstance>(World->GetGameInstance());

	if (!GameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Cast UGameInstance to UCustomGameInstance failed"));
		return false;
	}

	const FGenerationParams& GenerationParams = GameInstance->GenerationParams;
	double TimeBudget = GameInstance->GenerationFrameTime;

	switch (GenerationParams.State)
	{
	case EGenerationState::Initialization:
	{
		FVector Location(0.0f, 0.0f, 0.0f);
		FRotator Rotation(0.0f, 0.0f, 0.0f);
		FActorSpawnParameters SpawnInfo;
		GameInstance->GenerationParams.Domain = World->SpawnActor<AActor>(Location, Rotation, SpawnInfo);
		GameInstance->GenerationParams.State = EGenerationState::SpawnObjects;
		GameInstance->GenerationParams.HISMComponentIndex = 0;
		GameInstance->GenerationParams.HISMInstanceIndex = 0;
		UE_LOG(LogTemp, Log, TEXT("Initialization was ended"));
		return true;
	}
	case EGenerationState::SpawnObjects:
	{
		double Start = FPlatformTime::Seconds();

		if (!GameInstance->GenerationParams.Domain)
		{
			UE_LOG(LogTemp, Error, TEXT("Domain Actor dosen't exist"));
			return false;
		}

		//TArray<UInstancedStaticMeshComponent*> HISMCs;
		//GameInstance->GenerationParams.Domain->GetComponents(HISMCs);
		for (int32 i = GameInstance->GenerationParams.HISMComponentIndex; i < GenerationStruct.GenerationElements.Num(); i++)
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

			UInstancedStaticMeshComponent* NewHISMC = Cast<UInstancedStaticMeshComponent>(GameInstance->GenerationParams.Domain->AddComponentByClass(UInstancedStaticMeshComponent::StaticClass(), false, FTransform(), false));
			//HISMCs.Add(NewHISMC);
			NewHISMC->SetStaticMesh(GenerationElement.Mesh.Get());
			for (int32 j = GameInstance->GenerationParams.HISMInstanceIndex; j < GenerationElement.Transforms.Num(); j++)
			//for (const FTransform& Transform : GenerationElement.Transforms)
			{
				NewHISMC->AddInstance(GenerationElement.Transforms[j]);

				double End = FPlatformTime::Seconds();
				if (End - Start >= TimeBudget)
				{
					if (j == GenerationElement.Transforms.Num() - 1)
					{
						GameInstance->GenerationParams.HISMComponentIndex = i + 1;
						GameInstance->GenerationParams.HISMInstanceIndex = 0;
					}
					else
					{
						GameInstance->GenerationParams.HISMComponentIndex = i;
						GameInstance->GenerationParams.HISMInstanceIndex = j + 1;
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