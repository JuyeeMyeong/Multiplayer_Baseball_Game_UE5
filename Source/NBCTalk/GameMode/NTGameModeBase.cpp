// Fill out your copyright notice in the Description page of Project Settings.


#include "NTGameModeBase.h"
#include "../Player/NTPlayerController.h"
#include "../PlayerState/NTPlayerState.h"
#include "../GameState/NTGameStateBase.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "EngineUtils.h"

ANTGameModeBase::ANTGameModeBase()
	: MaxTurnTime(30.f)
	, bIsTurnActive(false)
	, TurnTimeLimit(0.f)
	, CurrentTurnPlayer(nullptr)
{
}

void ANTGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	SecretNumberString = GenerateSecretNumber();
}


void ANTGameModeBase::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);

	ANTPlayerController* ExistingPlayer = Cast<ANTPlayerController>(NewPlayer);
	if (IsValid(ExistingPlayer) == true)
	{
		PlayerControllers.Add(ExistingPlayer);

		FString SafeName = FString::Printf(TEXT("Player%d"), PlayerControllers.Num());
		ANTPlayerState* NTPS = ExistingPlayer->GetPlayerState<ANTPlayerState>();
		if (IsValid(NTPS) == true)
		{
			NTPS->PlayerNameString = TEXT("Player") + FString::FromInt(PlayerControllers.Num());
		}

		ANTGameStateBase* GS = GetGameState<ANTGameStateBase>();
		if (IsValid(GS) == true)
		{
			GS->MulticastRPCBroadcastLoginMessage(NTPS->PlayerNameString);
		}

		if (PlayerControllers.Num() > 0)
		{
			StartTurnTimer(PlayerControllers[0]);
		}
	}
}


void ANTGameModeBase::PrintChatMessageString(ANTPlayerController* InPlayerController, const FString& NewMessage)
{
	if (InPlayerController != CurrentTurnPlayer)
	{
		if (IsValid(InPlayerController))
		{
			FString WarningMsg = TEXT("Not your turn! Please wait for your turn.");
			InPlayerController->ClientRPCPrintChatMessageString(WarningMsg);
		}
		return;
	}

	FString Msg = NewMessage;
	int Index = NewMessage.Len() - 3;
	FString GuessNumberString = NewMessage.RightChop(Index);

	if (IsGuessNumberString(GuessNumberString) == true)
	{
		FString JudgeResultString = JudgeResult(SecretNumberString, GuessNumberString);
		IncreaseGuessCount(InPlayerController);

		for (TActorIterator<ANTPlayerController> It(GetWorld()); It; ++It)
		{
			ANTPlayerController* NTPlayerController = *It;
			if (IsValid(NTPlayerController) == true && NTPlayerController != InPlayerController)
			{
				FString CombinedMessageString = NewMessage + TEXT(" -> ") + JudgeResultString;
				NTPlayerController->ClientRPCPrintChatMessageString(CombinedMessageString);

				int32 StrikeCount = 0;
				if (JudgeResultString.Contains("S"))
				{
					FString StrikePart = JudgeResultString.Left(JudgeResultString.Find("S"));
					StrikeCount = FCString::Atoi(*StrikePart);
				}
				JudgeGame(InPlayerController, StrikeCount);
			}
		}
	}
	else
	{
		for (TActorIterator<ANTPlayerController> It(GetWorld()); It; ++It)
		{
			ANTPlayerController* NTPlayerController = *It;
			if (IsValid(NTPlayerController) == true && NTPlayerController != InPlayerController)
			{
				NTPlayerController->ClientRPCPrintChatMessageString(NewMessage);
			}
		}
	}

	EndTurnTimer();
	int32 CurrentIndex = PlayerControllers.IndexOfByKey(InPlayerController);
	int32 NextIndex = (CurrentIndex + 1) % PlayerControllers.Num();
	StartTurnTimer(PlayerControllers[NextIndex]);
}

FString ANTGameModeBase::GenerateSecretNumber()
{
	TArray<int32> Bag; for (int32 i = 1;i <= 9;++i) Bag.Add(i);
	FMath::RandInit(FDateTime::Now().GetTicks());
	Bag = Bag.FilterByPredicate([](int32 Num) { return Num > 0; });

	FString R; 
	for (int32 i = 0;i < 3;++i) 
	{ 
		int32 Idx = FMath::RandRange(0, Bag.Num() - 1); 
		R.Append(FString::FromInt(Bag[Idx]));
		Bag.RemoveAt(Idx); 
	}
	return R;
}

bool ANTGameModeBase::IsGuessNumberString(const FString& InNumberString)
{
	bool bCanPlay = false;
	do {
		if (InNumberString.Len() != 3) break;

		bool bIsUnique = true;
		TSet<TCHAR> UniqueDigits;
		for (TCHAR C : InNumberString)
		{
			if (FChar::IsDigit(C) == false || C == '0')
			{
				bIsUnique = false;
				break;
			}
			UniqueDigits.Add(C);
		}
		if (bIsUnique == false) break;
		
		bCanPlay = true;
	} while (false);

	return bCanPlay;
}

FString ANTGameModeBase::JudgeResult(const FString& Secret, const FString& Guess)
{
	int32 StrikeCount = 0, BallCount = 0;

	for (int32 i = 0; i < 3; ++i)
	{
		if (Secret[i] == Guess[i])
		{
			StrikeCount++;
		}
		else
		{
			FString PlayerGuessChar = FString::Printf(TEXT("%c"), Guess[i]);
			if (Secret.Contains(PlayerGuessChar))
			{
				BallCount++;
			}
		}
	}

	if (StrikeCount == 0 && BallCount == 0)
	{
		return TEXT("OUT");
	}
	return FString::Printf(TEXT("%dS%dB"), StrikeCount, BallCount);
}

void ANTGameModeBase::IncreaseGuessCount(ANTPlayerController* InPlayerController)
{
	ANTPlayerState* NTPS = InPlayerController->GetPlayerState<ANTPlayerState>();
	if (IsValid(NTPS) == true)
	{
		NTPS->CurrentGuessCount++;
	}

}

void ANTGameModeBase::JudgeGame(ANTPlayerController* InPlayerController, int InStrikeCount)
{
	if (3 == InStrikeCount)
	{
		ANTPlayerState* NTPS = InPlayerController->GetPlayerState<ANTPlayerState>();
		for (const auto& NTPlayerController : PlayerControllers)
		{
			if (IsValid(NTPS) == true)
			{
				FString CombinedMessageString = NTPS->PlayerNameString + TEXT(" has won the game.");
				NTPlayerController->NotificationText = FText::FromString(CombinedMessageString);

				ResetGame();
			}
		}
	}
	else
	{
		bool bIsDraw = true;
		for (const auto& NTPlayerController : PlayerControllers)
		{
			ANTPlayerState* NTPS = NTPlayerController->GetPlayerState<ANTPlayerState>();
			if (IsValid(NTPS) == true)
			{
				if (NTPS->CurrentGuessCount >= NTPS->MaxGuessCount)
				{
					continue;
				} else
				{
					bIsDraw = false;
					break;
				}
			}
		}

		if (true == bIsDraw)
		{
			for (const auto& NTPlayerController : PlayerControllers)
			{
				NTPlayerController->NotificationText = FText::FromString(TEXT("Draw..."));

				ResetGame();
			}
		}
	}
}


void ANTGameModeBase::ResetGame()
{
	SecretNumberString = GenerateSecretNumber();

	for (const auto& NTPlayerController : PlayerControllers)
	{
		ANTPlayerState* NTPS = NTPlayerController->GetPlayerState<ANTPlayerState>();
		if (IsValid(NTPS) == true)
		{
			NTPS->CurrentGuessCount = 0;
		}
	}
}

void ANTGameModeBase::StartTurnTimer(ANTPlayerController* InPlayerController)
{
	if (!IsValid(InPlayerController)) return;
	EndTurnTimer();

	CurrentTurnPlayer = InPlayerController;
	bIsTurnActive = true;
	TurnTimeLimit = MaxTurnTime;

	ANTGameStateBase* GS = GetGameState<ANTGameStateBase>();
	if (IsValid(GS))
	{
		ANTPlayerState* NTPS = InPlayerController->GetPlayerState<ANTPlayerState>();
		if (IsValid(NTPS))
		{
			GS->CurrentTurnPlayerName = NTPS->PlayerNameString;
		}
		GS->RemainingTime = (int32)MaxTurnTime;
	}

	GetWorld()->GetTimerManager().SetTimer(
		TurnTimerHandle,
		this,
		&ANTGameModeBase::OnTurnTimerTick,
		1.f,
		true
	);
}

void ANTGameModeBase::EndTurnTimer()
{
	if (GetWorld()->GetTimerManager().IsTimerActive(TurnTimerHandle))
	{
		GetWorld()->GetTimerManager().ClearTimer(TurnTimerHandle);
	}

	bIsTurnActive = false;
	CurrentTurnPlayer = nullptr;
	TurnTimeLimit = 0.f;
}

void ANTGameModeBase::OnTurnTimerExpired()
{
	if (!IsValid(CurrentTurnPlayer))
	{
		EndTurnTimer();
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("Turn expired for %s"), *CurrentTurnPlayer->GetName());

	ANTPlayerState* NTPS = CurrentTurnPlayer->GetPlayerState<ANTPlayerState>();
	if (IsValid(NTPS))
	{
		NTPS->CurrentGuessCount++;
		FString Msg = FString::Printf(TEXT("%s's turn expired! Lost one chance."), *NTPS->PlayerNameString);

		for (ANTPlayerController* PC : PlayerControllers)
		{
			if (IsValid(PC) && PC != CurrentTurnPlayer)
			{
				PC->ClientRPCPrintChatMessageString(Msg);
			}
		}
	}

	JudgeGame(CurrentTurnPlayer, 0);
	EndTurnTimer();

	int32 CurrentIndex = PlayerControllers.IndexOfByKey(CurrentTurnPlayer);
	int32 NextIndex = (CurrentIndex + 1) % PlayerControllers.Num();
	StartTurnTimer(PlayerControllers[NextIndex]);
}

void ANTGameModeBase::OnTurnTimerTick()
{
	ANTGameStateBase* GS = GetGameState<ANTGameStateBase>();
	if (!IsValid(GS)) return;

	GS->RemainingTime--;

	if (GS->RemainingTime <= 0)
	{
		OnTurnTimerExpired();
	}
}
