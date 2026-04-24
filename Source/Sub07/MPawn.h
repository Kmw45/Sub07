#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "MPawn.generated.h"

class UBoxComponent;
class USkeletalMeshComponent;
class USpringArmComponent;
class UCameraComponent;
class UInputComponent;
struct FInputActionValue;
class UInputMappingContext;
class UInputAction;

UCLASS()
class SUB07_API AMPawn : public APawn
{
	GENERATED_BODY()

public:
	AMPawn();

private:
	void Move(const FInputActionValue& InValue);
	void Look(const FInputActionValue& InValue);
	void Jump(const FInputActionValue& InValue);

protected:
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	float Velocity = 0.0f;
	bool bIsJumping = false;
	float Gravity = -500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pawn|BoxComponent")
	UBoxComponent* BoxComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pawn|SkeletalMesh")
	USkeletalMeshComponent* SkeletalMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pawn|SpringArm")
	USpringArmComponent* SpringArm;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pawn|Camera")
	UCameraComponent* Camera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|InputMappingContext")
	UInputMappingContext* IMC;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|InputAction")
	UInputAction* IAMove;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|InputAction")
	UInputAction* IALook;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|InputAction")
	UInputAction* IAJump;

};