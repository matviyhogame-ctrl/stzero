#include "ZeroPointCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

AZeroPointCharacter::AZeroPointCharacter() {
 PrimaryActorTick.bCanEverTick=true;
 bUseControllerRotationYaw=true;
 GetCharacterMovement()->bOrientRotationToMovement=false;
 GetCharacterMovement()->MaxWalkSpeed=WalkSpeed;
 FirstPersonCamera=CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
 FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
 FirstPersonCamera->SetRelativeLocation(FVector(0,0,64));
 FirstPersonCamera->bUsePawnControlRotation=true;
 FirstPersonArms=CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FirstPersonArms"));
 FirstPersonArms->SetupAttachment(FirstPersonCamera);
 FirstPersonArms->SetOnlyOwnerSee(true);
 FirstPersonArms->SetCastShadow(false);
 FirstPersonArms->SetRelativeLocation(FVector(12,0,-18));
}
void AZeroPointCharacter::BeginPlay(){ Super::BeginPlay(); GetCharacterMovement()->MaxWalkSpeed=WalkSpeed; }
void AZeroPointCharacter::SetupPlayerInputComponent(UInputComponent* P) {
 Super::SetupPlayerInputComponent(P);
 P->BindAxis("MoveForward",this,&AZeroPointCharacter::MoveForward);
 P->BindAxis("MoveRight",this,&AZeroPointCharacter::MoveRight);
 P->BindAxis("Turn",this,&AZeroPointCharacter::Turn);
 P->BindAxis("LookUp",this,&AZeroPointCharacter::LookUp);
 P->BindAction("Jump",IE_Pressed,this,&ACharacter::Jump);
 P->BindAction("Jump",IE_Released,this,&ACharacter::StopJumping);
 P->BindAction("Sprint",IE_Pressed,this,&AZeroPointCharacter::StartSprint);
 P->BindAction("Sprint",IE_Released,this,&AZeroPointCharacter::StopSprint);
 P->BindAction("Fire",IE_Pressed,this,&AZeroPointCharacter::Fire);
}
void AZeroPointCharacter::MoveForward(float V){ if(Controller && FMath::Abs(V)>KINDA_SMALL_NUMBER) AddMovementInput(GetActorForwardVector(),V); }
void AZeroPointCharacter::MoveRight(float V){ if(Controller && FMath::Abs(V)>KINDA_SMALL_NUMBER) AddMovementInput(GetActorRightVector(),V); }
void AZeroPointCharacter::Turn(float V){ AddControllerYawInput(V); }
void AZeroPointCharacter::LookUp(float V){ AddControllerPitchInput(V); }
void AZeroPointCharacter::StartSprint(){ GetCharacterMovement()->MaxWalkSpeed=SprintSpeed; }
void AZeroPointCharacter::StopSprint(){ GetCharacterMovement()->MaxWalkSpeed=WalkSpeed; }
void AZeroPointCharacter::Fire(){
 if(!FirstPersonCamera || !GetWorld()) return;
 const FVector Start=FirstPersonCamera->GetComponentLocation();
 const FVector End=Start+FirstPersonCamera->GetForwardVector()*FireRange;
 FHitResult Hit; FCollisionQueryParams Params(SCENE_QUERY_STAT(ZP_Fire),false,this);
 if(GetWorld()->LineTraceSingleByChannel(Hit,Start,End,ECC_Visibility,Params) && Hit.GetActor())
  UGameplayStatics::ApplyPointDamage(Hit.GetActor(),FireDamage,FirstPersonCamera->GetForwardVector(),Hit,GetController(),this,nullptr);
}