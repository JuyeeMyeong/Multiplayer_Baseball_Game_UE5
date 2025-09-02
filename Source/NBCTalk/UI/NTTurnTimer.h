// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Blueprint/UserWidget.h"
#include "NTTurnTimer.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class NBCTALK_API UNTTurnTimer : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void SetTurnInfo(const FString& PlayerName, float RemainingTime);

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TextBlock_PlayerName;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TextBlock_RemainingTime;
};
