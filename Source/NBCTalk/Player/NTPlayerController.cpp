// Fill out your copyright notice in the Description page of Project Settings.


#include "NTPlayerController.h"
#include "../UI/NTChatInput.h"
#include "../UI/NTTurnTimer.h"
#include "../NBCTalk.h"
#include "Net/UnrealNetwork.h"
#include "Kismet/GameplayStatics.h"
#include "../PlayerState/NTPlayerState.h"
#include "../GameMode/NTGameModeBase.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"

ANTPlayerController::ANTPlayerController()
{
	bReplicates = true;
}

void ANTPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (GetNetMode() == NM_DedicatedServer) return;
	if (!IsLocalController()) return;

	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);
	if (IsValid(ChatInputWidgetClass))
	{
		ChatInputWidgetInstance = CreateWidget<UNTChatInput>(this, ChatInputWidgetClass);
		if (IsValid(ChatInputWidgetInstance))
		{
			ChatInputWidgetInstance->AddToViewport();
		}
	}

	
	if (IsValid(NotificationTextWidgetClass))
	{
		NotificationTextWidgetInstance = CreateWidget<UUserWidget>(this, NotificationTextWidgetClass);
		if (IsValid(NotificationTextWidgetInstance))
		{
			NotificationTextWidgetInstance->AddToViewport();
		}
	}

	if (IsValid(TurnTimerWidgetClass))
	{
		TurnTimerWidgetInstance = CreateWidget<UNTTurnTimer>(this, TurnTimerWidgetClass);
		if (IsValid(TurnTimerWidgetInstance))
		{
			TurnTimerWidgetInstance->AddToViewport();
		}
	}
}

void ANTPlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, NotificationText);
}


void ANTPlayerController::SetChatMessageString(const FString& NewMessage)
{
	ChatMessageString = NewMessage;

	if (IsLocalController() == true)
	{
		ANTPlayerState* NTPS = GetPlayerState<ANTPlayerState>();
		if (IsValid(NTPS) == true)
		{
			FString CombinedMessageString = NTPS->GetPlayerInfoString() + TEXT(": ") + NewMessage;
			//UE_LOG(LogTemp, Log, TEXT("[Client] Sending to ServerRPCPrintChatMessageString: %s"), *CombinedMessageString);
			ServerRPCPrintChatMessageString(CombinedMessageString);
		}
	}
}

void ANTPlayerController::PrintChatMessageString(const FString& NewMessage)
{
	NBCTalkFunctionLibrary::NTPrintMessage(this, NewMessage);
	//UE_LOG(LogTemp, Log, TEXT("%s"), *NewMessage);
}


void ANTPlayerController::ClientRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	if (IsLocalController())
	{
		PrintChatMessageString(InChatMessageString);
	}
	//UE_LOG(LogTemp, Log, TEXT("[Client] ClientRPCPrintChatMessageString received: %s"), *InChatMessageString);
	//PrintChatMessageString(InChatMessageString);
}

void ANTPlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	if (IsValid(GM) == true)
	{
		ANTGameModeBase* NTGM = Cast<ANTGameModeBase>(GM);
		if (IsValid(NTGM) == true)
		{
			NTGM->PrintChatMessageString(this, InChatMessageString);
		}
	}
}
