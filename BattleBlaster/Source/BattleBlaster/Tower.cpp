// Fill out your copyright notice in the Description page of Project Settings.


#include "Tower.h"
#include "Tank.h"
#include "Engine/TimerHandle.h"
#include "Kismet/GameplayStatics.h"
#include "BattleBlasterGameMode.h"

ATower::ATower()
{
	Team = EPawnTeam::Enemy;

	ProjectileDamage = 20.0f;
}

void ATower::BeginPlay()
{
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(ScanTimer, this, &ATower::ScanForTarget, TargetScanInterval, true);
}

void ATower::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	RotateToTarget();
}

void ATower::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void ATower::HandleDestruction()
{
	Super::HandleDestruction();

	UE_LOG(LogTemp, Display, TEXT("Tower Destroyed"));
	Destroy();
}

void ATower::ScanForTarget()
{
	/**
	* code for multiplayer detection
	TArray<AActor*> targets;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATank::StaticClass(), targets);

	ATank* Nearest = nullptr;
	float NearestDistance = TargetDetectionRange;

	for (AActor* actor : targets) {
		const float Distance = FVector::Distance(GetActorLocation(), actor->GetActorLocation());

		if (Distance <= NearestDistance) {
			NearestDistance = Distance;
			Nearest = Cast<ATank>(actor);
		}
	}
	Target = Nearest;
	*/


	Target = nullptr;

	if (auto* GM = GetWorld()->GetAuthGameMode<ABattleBlasterGameMode>()) {
		ATank* Tank = GM->GetPlayerTank();

		if (Tank != nullptr && Tank->IsPlayerAlive() && GetDistanceTo(Tank) <= TargetDetectionRange) {
			Target = Tank;

			// start timer
			if (!GetWorldTimerManager().IsTimerActive(FireTimer)) {
				GetWorldTimerManager().SetTimer(FireTimer, this, &ATower::Fire, FireInterval);
			}
		}
		else {
			// clear timer
			GetWorldTimerManager().ClearTimer(FireTimer);
		}
	}
}

void ATower::RotateToTarget()
{
	ATank* target = Target.Get();
	if (target == nullptr) return;

	FVector directionToTarget = (target->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	FRotator rotateAngle = FRotator(0.0f, directionToTarget.Rotation().Yaw, 0.0f);

	TurretMesh->SetWorldRotation(FMath::RInterpTo(
		TurretMesh->GetComponentRotation(),
		rotateAngle,
		GetWorld()->GetDeltaSeconds(),
		5.f));
}
