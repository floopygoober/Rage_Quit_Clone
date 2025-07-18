// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Styles/VariableUnderlinedRichText.h"

UVariableUnderlinedRichText::UVariableUnderlinedRichText(const FObjectInitializer& ObjectInitializer)
															 : Super(ObjectInitializer)
{
	UnderlineChosenChars(StyleName, DisplayText, UnderlineLength);
}

void UVariableUnderlinedRichText::UnderlineChosenChars(FString InStyle, FString InputString, int LengthOfUnderline)
{
	
	if (LengthOfUnderline > 0 && !InputString.IsEmpty())
	{
		FString UnderlinedChars;
	
		for (int i = 0; i < LengthOfUnderline; i++)
		{
			UnderlinedChars += InputString[i];
		}
	
		FString RemainingChars = InputString.RightChop(LengthOfUnderline);

		// set the string format
		DisplayText = FString::Printf(TEXT("<%s>%s</>%s"), *InStyle, *UnderlinedChars, *RemainingChars);
	}

	SetText(FText::FromString(DisplayText));
}
