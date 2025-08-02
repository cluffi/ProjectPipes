#include "ProceduralBlock/ProceduralBlockBPLibrary.h"

TArray<FLevelTreeLayer> UProceduralBlockBPLibrary::GenerateLevelTree(int32 Height, int32 Width, int32 BossLevelPeriod, int32 BossLevelDelta, int32 Depth)
{
	if (Width < 2)
		Width = 2;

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

		if (i == Unique)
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
			int32 AmountOfOutputs = FMath::RandRange(1, Width);
			
			Layer.LayerNodes[j].Outputs = GetSomeRandomNumbers(Tree[i + 1].LayerNodes[0].Id, LastId, AmountOfOutputs);

			for (int32 Target : Layer.LayerNodes[j].Outputs)
			{
				GetNodeFromTree(Tree, Target)->Inputs.Add(Node.Id);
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
				int32 InputNode = FMath::RandRange(LastId, Tree[i - 1].LayerNodes[0].Id);

				Layer.LayerNodes[j].Inputs.Add(InputNode);

				GetNodeFromTree(Tree, InputNode)->Outputs.Add(Node.Id);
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

TArray<int32> UProceduralBlockBPLibrary::GetSomeRandomNumbers(int32 Min, int32 Max, int32 Amount)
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

FLevelTreeNode* UProceduralBlockBPLibrary::GetNodeFromTree(TArray<FLevelTreeLayer>& Tree, int32 Id)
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
