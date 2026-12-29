// Fill out your copyright notice in the Description page of Project Settings.


#include "ScreenMessage.h"

void UScreenMessage::SetMessageText(FString message)
{
	MessageTextBlock->SetText(FText::FromString(message));
}
