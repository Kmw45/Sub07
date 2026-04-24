#include "MPawn.h"
#include "Components/BoxComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

AMPawn::AMPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	SetRootComponent(BoxComponent);

	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
	ConstructorHelpers::FObjectFinder<USkeletalMesh> FoundedMesh(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny.SKM_Manny"));

	if (FoundedMesh.Succeeded())
	{
		SkeletalMesh->SetSkeletalMeshAsset(FoundedMesh.Object);
	}
	SkeletalMesh->SetupAttachment(GetRootComponent());
	SkeletalMesh->SetRelativeLocation(FVector(0.0f, 0.0f, -90.0f));
	SkeletalMesh->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->TargetArmLength = 400.0f;
	SpringArm->bUsePawnControlRotation = false;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);

	BoxComponent->SetSimulatePhysics(false);
	BoxComponent->SetCollisionProfileName("OverlapAll");
}

void AMPawn::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = GetController<APlayerController>();
	if (IsValid(PC))
	{
		if (ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			{
				if (IMC)
				{
					Subsystem->AddMappingContext(IMC, 0);
				}
			}
		}
	}
}

void AMPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bIsJumping)
	{
		Velocity += Gravity * DeltaSeconds;
		FVector Jumping = FVector(0.f, 0.f, Velocity * DeltaSeconds);
		AddActorLocalOffset(Jumping, true);
	}
	if (GetActorLocation().Z <= 90.0f)
	{
		bIsJumping = false;
		Velocity = 0.0f;
	}
}


void AMPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInput->BindAction(IAMove, ETriggerEvent::Triggered, this, &ThisClass::Move);
		EnhancedInput->BindAction(IALook, ETriggerEvent::Triggered, this, &ThisClass::Look);
		EnhancedInput->BindAction(IAJump, ETriggerEvent::Triggered, this, &ThisClass::Jump);
	}
}

void AMPawn::Move(const FInputActionValue& InValue)
{
	FVector2D Movement = InValue.Get<FVector2D>();
	AddActorLocalOffset(FVector(Movement.X * 2.0f, Movement.Y * 2.0f, 0.0f), true);
}

void AMPawn::Look(const FInputActionValue& InValue)
{
	FVector2D LookInput = InValue.Get<FVector2D>();

	AddActorLocalRotation(FRotator(0.0f, LookInput.X, 0.0f));

	FRotator NewRotation = SpringArm->GetRelativeRotation();
	NewRotation.Pitch = FMath::Clamp(NewRotation.Pitch - LookInput.Y, -80.0f, 80.0f);
	SpringArm->SetRelativeRotation(FRotator(NewRotation.Pitch, 0.0f, 0.0f));
}

void AMPawn::Jump(const FInputActionValue& InValue)
{
	bool bIsPressed = InValue.Get<bool>();

	if (InValue.Get<bool>() && !bIsJumping)
	{
		Velocity = 200.0f;
		bIsJumping = true;
	}
}
