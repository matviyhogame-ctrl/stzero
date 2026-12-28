#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ZeroPointCharacter.generated.h"
class UCameraComponent;
class USkeletalMeshComponent;

UCLASS()
class ZEROPOINT_API AZeroPointCharacter : public ACharacter {
 GENERATED_BODY()
public:
 AZeroPointCharacter();
protected:
 virtual void BeginPlay() override;
 virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
 void MoveForward(float Value); void MoveRight(float Value);
 void Turn(float Value); void LookUp(float Value);
 void StartSprint(); void StopSprint(); void Fire();
 UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="View") TObjectPtr<UCameraComponent> FirstPersonCamera;
 UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="View") TObjectPtr<USkeletalMeshComponent> FirstPersonArms;
 UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement") float WalkSpeed=360.f;
 UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement") float SprintSpeed=560.f;
 UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat") float FireRange=12000.f;
 UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat") float FireDamage=25.f;
};