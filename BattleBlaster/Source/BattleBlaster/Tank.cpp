// Fill out your copyright notice in the Description page of Project Settings.


#include "Tank.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "InputMappingContext.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "BattleBlasterGameMode.h"


ATank::ATank() {
	Team = EPawnTeam::Player;
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm Component"));
	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera Component"));

	SpringArmComp->SetupAttachment(CapsuleComp);
	CameraComp->SetupAttachment(SpringArmComp);
}

// Called when the game starts or when spawned
void ATank::BeginPlay()
{
	Super::BeginPlay();

	// initialize variables
	ProjectileDamage = 30.0f;
	PlayerController = Cast<APlayerController>(Controller);
	SetPlayerControlEnable(false);

	if (auto* GM = GetWorld()->GetAuthGameMode<ABattleBlasterGameMode>()) {
		GM->SetPlayerTank(this);
	}

	RegisterInputMappingContextToEnhancedInputSubsystem();
}

// Called every frame
void ATank::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	RotateTurret();
}

// Called to bind functionality to input
void ATank::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* enhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		enhancedInput->BindAction(MoveInputAction, ETriggerEvent::Triggered, this, &ATank::MoveInput);
		enhancedInput->BindAction(FireInputAction, ETriggerEvent::Started, this, &ATank::Fire);
	}
}

void ATank::RegisterInputMappingContextToEnhancedInputSubsystem() const
{
	if (PlayerController) {
		if (ULocalPlayer* localPlayer = PlayerController->GetLocalPlayer()) {
			if (UEnhancedInputLocalPlayerSubsystem* subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(localPlayer)) {
				subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void ATank::MoveInput(const FInputActionValue& InputActionValue)
{
	FVector2D moveVector = InputActionValue.Get<FVector2D>();

	const float DeltaTime = GetWorld()->GetDeltaSeconds();

	AddActorLocalOffset(FVector(moveVector.Y * DeltaTime * MoveSpeed, 0.0f, 0.0f), true);
	AddActorLocalRotation(FRotator(0.0f, moveVector.X * DeltaTime * RotationSpeed, 0.0f));

}

void ATank::RotateTurret() const
{
	if (PlayerController) {
		FHitResult hitResult;
		PlayerController->GetHitResultUnderCursor(ECC_Visibility, false, hitResult);

		//DrawDebugSphere(GetWorld(), hitResult.ImpactPoint, 20, 10, FColor::Red);
		FVector directionToMouse = (hitResult.ImpactPoint - this->GetActorLocation()).GetSafeNormal2D();
		FRotator rotateAngle = FRotator(0.0f, directionToMouse.Rotation().Yaw, 0.0f);

		TurretMesh->SetWorldRotation(FMath::RInterpTo(TurretMesh->GetComponentRotation(), rotateAngle, GetWorld()->GetDeltaSeconds(), 10.f));
	}
}

void ATank::SetPlayerControlEnable(bool enable)
{
	if (!PlayerController) return;
	if (enable) {
		EnableInput(PlayerController);
	}
	else {
		DisableInput(PlayerController);
	}
	PlayerController->SetShowMouseCursor(enable);
}


void ATank::HandleDestruction()
{
	Super::HandleDestruction();
	SetActorHiddenInGame(true);
	SetActorTickEnabled(false);
	SetPlayerControlEnable(false);
	IsAlive = false;
	//UE_LOG(LogTemp, Display, TEXT("Tank Destroyed!"));
}

bool ATank::IsPlayerAlive() const
{
	return IsAlive;
}

