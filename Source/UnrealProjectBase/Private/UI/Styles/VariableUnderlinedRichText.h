// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/RichTextBlock.h"
#include "VariableUnderlinedRichText.generated.h"

/**
 *  crazy i had to write a class to control what gets underlined.
 *  first implementation will just allow for underlining of X ammount of chars at the start of a string, will add more control in the future. 
 */
UCLASS()
class UVariableUnderlinedRichText : public URichTextBlock
{
	GENERATED_BODY()
	
protected:	
	
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Content|TextVariables", meta = (ToolTip = "The string to be displayed. if you change the text it doesnt play nice with the constructor"))
	FString DisplayText = "PlaceHolder";

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Content|TextVariables", meta = (ToolTip = "The name of the style row in the data table we want to use."))
	FString StyleName = "Underline";
	
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Content|TextVariables", meta = (ToolTip = "How far into the string the Under line goes. Always starts at first character."))
	int UnderlineLength = 1;
	
	UFUNCTION()
	void UnderlineChosenChars(FString InSTyle, FString InputString, int LengthOfUnderline);

	UVariableUnderlinedRichText(const FObjectInitializer& ObjectInitializer);
};
