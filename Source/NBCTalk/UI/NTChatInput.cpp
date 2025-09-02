// Fill out your copyright notice in the Description page of Project Settings.


#include "NTChatInput.h"
#include "Components/EditableTextBox.h"
#include "../Player/NTPlayerController.h"

void UNTChatInput::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &UNTChatInput::OnChatInputTextCommitted) == false)
	{
		EditableTextBox_ChatInput->OnTextCommitted.AddDynamic(this, &UNTChatInput::OnChatInputTextCommitted);
	}
}

void UNTChatInput::NativeDestruct()
{
	Super::NativeDestruct();

	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &UNTChatInput::OnChatInputTextCommitted))
	{
		EditableTextBox_ChatInput->OnTextCommitted.RemoveDynamic(this, &UNTChatInput::OnChatInputTextCommitted);
	}
}

void UNTChatInput::OnChatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (CommitMethod == ETextCommit::OnEnter)
	{
		APlayerController* OwningPlayerController = GetOwningPlayer();
		if (IsValid(OwningPlayerController) == true)
		{
			ANTPlayerController* NTPlayerController = Cast<ANTPlayerController>(OwningPlayerController);
			if (IsValid(NTPlayerController) == true)
			{
				NTPlayerController->SetChatMessageString(Text.ToString());
				EditableTextBox_ChatInput->SetText(FText());
			}
		}
	}
}
