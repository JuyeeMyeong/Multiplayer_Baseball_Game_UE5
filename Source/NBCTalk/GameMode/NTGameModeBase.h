// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameFramework/GameModeBase.h"
#include "NTGameModeBase.generated.h"

class ANTPlayerController;
/**
 * 
 */
UCLASS()
class NBCTALK_API ANTGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	ANTGameModeBase();

	virtual void BeginPlay() override;

	virtual void OnPostLogin(AController* NewPlayer) override;

	void PrintChatMessageString(ANTPlayerController* InPlayerController, const FString& NewMessage);

	FString GenerateSecretNumber();
	bool IsGuessNumberString(const FString& S);
	FString JudgeResult(const FString& Secret, const FString& Guess);

	void IncreaseGuessCount(ANTPlayerController* InPlayerController);
	void JudgeGame(ANTPlayerController* InPlayerController, int InStrikeCount);
	void ResetGame();

protected:
	void StartTurnTimer(ANTPlayerController* InPlayerController);
	void EndTurnTimer();
	void OnTurnTimerExpired();

	void OnTurnTimerTick();
	
	UPROPERTY()
	ANTPlayerController* CurrentTurnPlayer;

private:
	FString SecretNumberString;
	TArray<ANTPlayerController*> PlayerControllers;

	FTimerHandle TurnTimerHandle;
	float TurnTimeLimit;

protected:
	UPROPERTY(EditDefaultsOnly, Category="Turn")
	float MaxTurnTime;
	bool bIsTurnActive;

};
