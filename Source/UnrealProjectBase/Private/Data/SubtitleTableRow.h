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
	FString FMODKey;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SubtitleTableRow")
	UFMODEvent* FMODEvent = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SubtitleTableRow")
	TArray<FString> Subtitle;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SubtitleTableRow")
	TArray<float> SubtitleTiming = {0.0f};

	bool IsValid() const
	{
		return !FMODKey.IsEmpty()
		&& FMODEvent
		&& !Subtitle.IsEmpty()
		&& Subtitle.Num() == SubtitleTiming.Num();
	}
};
