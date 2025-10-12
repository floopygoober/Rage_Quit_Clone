// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplayFunctions.h"

TArray<FVector> UGameplayFunctions::GetPointsOnCircle(const FVector& Center, float Radius, int32 NumPoints,
	float ZOffset)
{
	TArray<FVector> Points;

	for (int32 i = 0; i < NumPoints; ++i)
	{
		float AngleRadians = 2 * PI * i / NumPoints;

		float X = Center.X + Radius * FMath::Cos(AngleRadians);
		float Y = Center.Y + Radius * FMath::Sin(AngleRadians);
		float Z = Center.Z + ZOffset;

		Points.Add(FVector(X, Y, Z));
	}

	return Points;
}

int32 UGameplayFunctions::HashStringToInt(const FString& Input)
{
	return static_cast<int32>(GetTypeHash(Input));
}

