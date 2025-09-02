// Fill out your copyright notice in the Description page of Project Settings.


#include "NTTurnTimer.h"
#include "Components/TextBlock.h"

void UNTTurnTimer::SetTurnInfo(const FString& PlayerName, float RemainingTime)
{

	if (TextBlock_PlayerName)
	{
		TextBlock_PlayerName->SetText(FText::FromString(PlayerName));
	}
	if (TextBlock_RemainingTime)
	{
		FString TimeString = FString::Printf(TEXT("Time: %.0fs"), RemainingTime);
		TextBlock_RemainingTime->SetText(FText::FromString(TimeString));
	}
}

void UNTTurnTimer::NativeConstruct()
{
    Super::NativeConstruct();

    if (TextBlock_PlayerName)
    {
        TextBlock_PlayerName->SetText(FText::FromString("Waiting..."));
    }
    if (TextBlock_RemainingTime)
    {
        TextBlock_RemainingTime->SetText(FText::FromString("Time: 0s"));
    }
}


