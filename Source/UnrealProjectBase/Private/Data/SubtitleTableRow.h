#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "SubtitleTableRow.generated.h"

USTRUCT(BlueprintType, Blueprintable)
struct FSubtitle
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SubtitleTableRow")
	FString Subtitle;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SubtitleTableRow")
	float SubtitleTiming;
};

USTRUCT(BlueprintType)
struct UNREALPROJECTBASE_API FSubtitleTableRow : public FTableRowBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SubtitleTableRow")
	TArray<FSubtitle> Subtitle;
};
