// Fill out your copyright notice in the Description page of Project Settings.


#include "BattleBlasterGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Tower.h"
#include "Tank.h"
#include "Engine/TimerHandle.h"
#include "BattleBlasterGameInstance.h"

void ABattleBlasterGameMode::BeginPlay()
{
	Super::BeginPlay();

	TArray<AActor*> Towers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATower::StaticClass(), Towers);
	ActiveTowers = Towers.Num();

	CountDownSeconds = CountDownDelay;

	GetWorldTimerManager().SetTimer(CountDownTimerHandle, this,
		&ABattleBlasterGameMode::onCountDownTimerTimeout, 1.0f, true);
}

void ABattleBlasterGameMode::onCountDownTimerTimeout()
{
	CountDownSeconds--;

	if (CountDownSeconds <= 0) {
		PlayerTank->SetPlayerControlEnable(true);
		GetWorldTimerManager().ClearTimer(CountDownTimerHandle);
	}
}

void ABattleBlasterGameMode::SetPlayerTank(ATank* Tank)
{
	PlayerTank = Tank;
}

ATank* ABattleBlasterGameMode::GetPlayerTank() const
{
	return PlayerTank.Get();
}

void ABattleBlasterGameMode::PlayerDestroyed(AActor* destroyedActor)
{
	bool isGameOver = false;
	if (destroyedActor == PlayerTank) {
		PlayerTank->HandleDestruction();
		isGameOver = true;
	}
	else if (ATower* tower = Cast<ATower>(destroyedActor)) {
		Cast<ATower>(destroyedActor)->HandleDestruction();
		ActiveTowers--;
		if (ActiveTowers == 0) {
			isGameOver = true;
			IsVictory = true;
		}
	}

	if (isGameOver) {
		FTimerHandle GameOverDelayTimer;
		GetWorldTimerManager().SetTimer(GameOverDelayTimer, this,
			&ABattleBlasterGameMode::onGameOverTimeout, GameOverDelay, false);
	}
}

void ABattleBlasterGameMode::onGameOverTimeout()
{
	//UE_LOG(LogTemp, Display, TEXT("Game over timer time out"));
	/*FString CurrentLevelName = UGameplayStatics::GetCurrentLevelName(GetWorld());
	UGameplayStatics::OpenLevel(GetWorld(), *CurrentLevelName);*/

	if (const auto GI = Cast<UBattleBlasterGameInstance>(GetGameInstance())) {
		if (IsVictory) {
			// load next level
			GI->LoadNextLevel();
		}
		else {
			// reload level
			GI->RestartCurrentLevel();
		}
	}

}
