// Fill out your copyright notice in the Description page of Project Settings.


#include "NTGameStateBase.h"
#include "Kismet/GameplayStatics.h"
#include "../Player/NTPlayerController.h"
#include "../UI/NTTurnTimer.h"
#include "Net/UnrealNetwork.h"
#include "EngineUtils.h"


void ANTGameStateBase::MulticastRPCBroadcastLoginMessage_Implementation(const FString& InNameString)
{
	if (HasAuthority() == true) return;

	if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
	{
		if (IsValid(PC) == true)
		{
			ANTPlayerController* NTPC = Cast<ANTPlayerController>(PC);
			if (IsValid(NTPC) == true)
			{
				FString Notification = InNameString + TEXT(" has joined the game.");
				NTPC->NotificationText = FText::FromString(Notification);
				NTPC->PrintChatMessageString(Notification);
			}
		}
	}
}

ANTGameStateBase::ANTGameStateBase()
{
	bReplicates = true;
	CurrentTurnPlayerName = TEXT("Waiting...");
	RemainingTime = 0;
}

void ANTGameStateBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, CurrentTurnPlayerName);
	DOREPLIFETIME(ThisClass, RemainingTime);
}

void ANTGameStateBase::OnRep_CurrentTurnPlayerName()
{
	for (TActorIterator<ANTPlayerController> It(GetWorld()); It; ++It)
	{
		ANTPlayerController* NTPC = *It;
		if (IsValid(NTPC) && IsValid(NTPC->TurnTimerWidgetInstance))
		{
			NTPC->TurnTimerWidgetInstance->SetTurnInfo(CurrentTurnPlayerName, RemainingTime);
		}
	}
}

void ANTGameStateBase::OnRep_RemainingTime()
{
	for (TActorIterator<ANTPlayerController> It(GetWorld()); It; ++It)
	{
		ANTPlayerController* NTPC = *It;
		if (IsValid(NTPC) && IsValid(NTPC->TurnTimerWidgetInstance))
		{
			NTPC->TurnTimerWidgetInstance->SetTurnInfo(CurrentTurnPlayerName, RemainingTime);
		}
	}
}

