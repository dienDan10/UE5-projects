// Fill out your copyright notice in the Description page of Project Settings.


#include "BattleBlasterGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Tower.h"
#include "Tank.h"

void ABattleBlasterGameMode::BeginPlay()
{
	Super::BeginPlay();

	TArray<AActor*> Towers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATower::StaticClass(), Towers);
	ActiveTowers = Towers.Num();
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
	if (destroyedActor == PlayerTank) {
		PlayerTank->HandleDestruction();
	}
	else if (destroyedActor == Cast<ATower>(destroyedActor)) {
		Cast<ATower>(destroyedActor)->HandleDestruction();
		ActiveTowers--;
		if (ActiveTowers == 0) {
			UE_LOG(LogTemp, Display, TEXT("All tower destroyed, you win!"));
		}
	}
}
