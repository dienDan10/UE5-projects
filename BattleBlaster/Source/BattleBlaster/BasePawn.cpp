// Fill out your copyright notice in the Description page of Project Settings.


#include "BasePawn.h"
#include "Projectile.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ABasePawn::ABasePawn()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// initialize components
	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule Component"));
	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Base Mesh"));
	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Turret Mesh"));
	ProjectileSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("Projectile Spawn Point"));

	SetRootComponent(CapsuleComp);
	BaseMesh->SetupAttachment(CapsuleComp);
	TurretMesh->SetupAttachment(BaseMesh);
	ProjectileSpawnPoint->SetupAttachment(TurretMesh);

	//CapsuleComp->SetSimulatePhysics(true);
	//CapsuleComp->SetEnableGravity(true);
}

EPawnTeam ABasePawn::GetTeam() const
{
	return Team;
}

void ABasePawn::HandleDestruction()
{
	if (DeathEffect) {

		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), DeathEffect,
			GetActorLocation(), GetActorRotation());
	}

	if (ExplodeSound) {

		UGameplayStatics::PlaySoundAtLocation(GetWorld(), ExplodeSound, GetActorLocation());
	}

	if (DeathCameraShakeClass) {
		if (auto* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0)) {
			PlayerController->ClientStartCameraShake(DeathCameraShakeClass);
		}
	}
	//UE_LOG(LogTemp, Display, TEXT("Base Pawn Destroyed"));
}

void ABasePawn::Fire()
{
	FVector spawnLocation = ProjectileSpawnPoint->GetComponentLocation();
	FRotator spawnRotation = ProjectileSpawnPoint->GetComponentRotation();

	FActorSpawnParameters params;
	params.Owner = this;
	params.Instigator = this;
	AProjectile* projectile = GetWorld()->SpawnActor<AProjectile>(ProjectileClass, spawnLocation, spawnRotation, params);
	projectile->SetDamage(ProjectileDamage);
}



