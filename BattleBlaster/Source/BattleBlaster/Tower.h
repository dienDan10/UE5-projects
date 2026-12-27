// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "Tower.generated.h"

class ATank;
struct FTimerHandle;

/**
 *
 */
UCLASS()
class BATTLEBLASTER_API ATower : public ABasePawn
{
	GENERATED_BODY()

public:
	ATower();


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void HandleDestruction() override;
private:
	void ScanForTarget();

	void RotateToTarget();

private:
	TWeakObjectPtr<ATank> Target;
	FTimerHandle ScanTimer;
	FTimerHandle FireTimer;

	UPROPERTY(EditAnywhere)
	float TargetDetectionRange = 1500.0f;

	UPROPERTY(EditAnywhere)
	float TargetScanInterval = 0.25f;

	UPROPERTY(EditAnywhere)
	float FireInterval = 2.0f;
};
