// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "NTPlayerController.generated.h"

class UNTChatInput;
class UUserWidget;
class UNTTurnTimer;

UCLASS()
class NBCTALK_API ANTPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ANTPlayerController();

	virtual void BeginPlay() override;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void SetChatMessageString(const FString& NewMessage);

	void PrintChatMessageString(const FString& NewMessage);

	UFUNCTION(Client, Unreliable) 
	void ClientRPCPrintChatMessageString(const FString& InChatMessageString);

	UFUNCTION(Server, Reliable)   
	void ServerRPCPrintChatMessageString(const FString& InChatMessageString);

	//UFUNCTION()
	//void OnRep_NotificationText();

	//UPROPERTY(ReplicatedUsing = OnRep_NotificationText)
	UPROPERTY(Replicated, BlueprintReadOnly)
	FText NotificationText;

protected:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UNTChatInput> ChatInputWidgetClass;

	UPROPERTY()
	TObjectPtr<UNTChatInput> ChatInputWidgetInstance;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> NotificationTextWidgetClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> NotificationTextWidgetInstance = nullptr;


	FString ChatMessageString;

public:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UNTTurnTimer> TurnTimerWidgetClass;

	UPROPERTY()
	TObjectPtr<UNTTurnTimer> TurnTimerWidgetInstance = nullptr;

};
