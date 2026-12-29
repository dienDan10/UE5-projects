// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "HealthComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"


// Sets default values
AProjectile::AProjectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Projectile Mesh"));
	ProjectileMovementComp = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Projectile Movement Component"));
	TrailParticle = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Trail Particle"));
	SetRootComponent(ProjectileMesh);
	TrailParticle->SetupAttachment(RootComponent);

	ProjectileMovementComp->InitialSpeed = 2000.0f;
	ProjectileMovementComp->MaxSpeed = 2000.0f;
}

// Called when the game starts or when spawned
void AProjectile::BeginPlay()
{
	Super::BeginPlay();

	if (AActor* owner = GetOwner()) {
		ProjectileMesh->IgnoreActorWhenMoving(owner, true);
		ProjectileMesh->IgnoreActorWhenMoving(this, true);
		const ABasePawn* shooter = Cast<ABasePawn>(owner);
		Team = shooter->GetTeam();
	}

	ProjectileMesh->OnComponentHit.AddDynamic(this, &AProjectile::OnHit);

	if (LaunchSound) {
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), LaunchSound, GetActorLocation());
	}
}

// Called every frame
void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AProjectile::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (AActor* owner = GetOwner()) {
		UGameplayStatics::ApplyDamage(OtherActor, Damage,
			owner->GetInstigatorController(), this, UDamageType::StaticClass());

		if (HitParticles) {
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), HitParticles,
				GetActorLocation(), GetActorRotation());
		}

		if (HitSound) {
			UGameplayStatics::PlaySoundAtLocation(GetWorld(), HitSound, GetActorLocation());
		}

		if (HitCameraShakeClass) {
			if (auto* PlayerController =
				UGameplayStatics::GetPlayerController(GetWorld(), 0))
				PlayerController->ClientStartCameraShake(HitCameraShakeClass);
		}
	}

	//if (ABasePawn* hitActor = Cast<ABasePawn>(OtherActor)) {
	//	if (UHealthComponent* hitActorHealthComp = hitActor->GetComponentByClass<UHealthComponent>()) {
	//		hitActorHealthComp->TakeDamage(Damage);
	//	}
	//}

	Destroy();
}

void AProjectile::SetDamage(float BaseDamage)
{
	this->Damage = BaseDamage;
}

