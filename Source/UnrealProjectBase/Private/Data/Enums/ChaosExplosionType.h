#pragma once
 
#include "CoreMinimal.h"
#include "ChaosExplosionType.generated.h"
 
UENUM(BlueprintType)
enum class EChaosExplosionType : uint8
{
	Radial UMETA(DisplayName = "Radial"),
	Box UMETA(DisplayName = "Box")
};