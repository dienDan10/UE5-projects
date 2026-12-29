// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BattleBlasterGameMode.generated.h"

class ATank;
struct FTimerHandle;
class UScreenMessage;
/**
 *
 */
UCLASS()
class BATTLEBLASTER_API ABattleBlasterGameMode : public AGameModeBase
{
	GENERATED_BODY()

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	void SetPlayerTank(ATank* Tank);

	ATank* GetPlayerTank() const;

	void PlayerDestroyed(AActor* destroyedActor);

private:
	void onGameOverTimeout();

	void onCountDownTimerTimeout();

private:
	int32 ActiveTowers;

	TWeakObjectPtr<ATank> PlayerTank;

	UPROPERTY(EditAnywhere)
	float GameOverDelay = 3.0f;

	bool IsVictory = false;

	UPROPERTY(EditAnyWhere)
	int32 CountDownDelay = 3;

	int32 CountDownSeconds;

	FTimerHandle CountDownTimerHandle;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UScreenMessage> ScreenMessageClass;

	TObjectPtr<UScreenMessage> ScreenMessageWidget;
};
