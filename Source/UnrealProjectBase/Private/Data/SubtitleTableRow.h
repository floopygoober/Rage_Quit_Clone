#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "SubtitleTableRow.generated.h"

USTRUCT(BlueprintType)
struct UNREALPROJECTBASE_API FSubtitleTableRow : public FTableRowBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SubtitleTableRow")
	FString FMODTableEntryName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SubtitleTableRow")
	TArray<FString> Subtitle;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SubtitleTableRow")
	TArray<float> SubtitleTiming = {0.0f};
};
