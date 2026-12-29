// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BasePawn.h"

#include "Projectile.generated.h"

class UNiagaraSystem;
class UNiagaraComponent;
class UProjectileMovementComponent;
UCLASS()
class BATTLEBLASTER_API AProjectile : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AProjectile();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void SetDamage(float BaseDamage);

private:
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		FVector NormalImpulse, const FHitResult& Hit);


private:
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> ProjectileMesh;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr <UProjectileMovementComponent> ProjectileMovementComp;

	UPROPERTY(EditAnywhere)
	float Damage = 25.0f;

	EPawnTeam Team = EPawnTeam::Neutral;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UNiagaraComponent> TrailParticle;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UNiagaraSystem> HitParticles;

	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> LaunchSound;

	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> HitSound;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UCameraShakeBase> HitCameraShakeClass;
};
