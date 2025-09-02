// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameFramework/GameStateBase.h"
#include "NTGameStateBase.generated.h"

/**
 * 
 */
UCLASS()
class NBCTALK_API ANTGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

public:
    ANTGameStateBase();

    UPROPERTY(ReplicatedUsing = OnRep_CurrentTurnPlayerName, BlueprintReadOnly, Category = "Turn")
    FString CurrentTurnPlayerName;

    UPROPERTY(ReplicatedUsing = OnRep_RemainingTime, BlueprintReadOnly, Category = "Turn")
    int32 RemainingTime;

    UFUNCTION()
    void OnRep_RemainingTime();

    UFUNCTION()
    void OnRep_CurrentTurnPlayerName();

public:
	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPCBroadcastLoginMessage(const FString& InNameString = TEXT("Player"));

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
};
