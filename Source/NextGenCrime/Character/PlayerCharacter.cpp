#include "PlayerCharacter.h"
#include "EnhancedInputSubsystems.h"
ANextGenCrimeCharacter::ANextGenCrimeCharacter(){
 PrimaryActorTick.bCanEverTick=true;
 SpringArm=CreateDefaultSubobject<USpringArmComponent>("SpringArm");
 SpringArm->SetupAttachment(RootComponent); SpringArm->TargetArmLength=300.f; SpringArm->bUsePawnControlRotation=true;
 FollowCamera=CreateDefaultSubobject<UCameraComponent>("FollowCamera"); FollowCamera->SetupAttachment(SpringArm);
 GetCharacterMovement()->MaxWalkSpeed=WalkSpeed;
}
void ANextGenCrimeCharacter::SetupPlayerInputComponent(UInputComponent* IC){
 if(UEnhancedInputComponent* EIC=Cast<UEnhancedInputComponent>(IC)){
  EIC->BindAction(MoveAction,ETriggerEvent::Triggered,this,&ANextGenCrimeCharacter::Move);
  EIC->BindAction(LookAction,ETriggerEvent::Triggered,this,&ANextGenCrimeCharacter::Look);
  EIC->BindAction(SprintAction,ETriggerEvent::Started,this,&ANextGenCrimeCharacter::StartSprint);
  EIC->BindAction(SprintAction,ETriggerEvent::Completed,this,&ANextGenCrimeCharacter::StopSprint);
 }
}
void ANextGenCrimeCharacter::Move(const FInputActionValue& V){
 FVector2D M=V.Get<FVector2D>();
 if(Controller){
  const FRotator R=Controller->GetControlRotation(); const FRotator Y(0,R.Yaw,0);
  AddMovementInput(FRotationMatrix(Y).GetUnitAxis(EAxis::X),M.Y);
  AddMovementInput(FRotationMatrix(Y).GetUnitAxis(EAxis::Y),M.X);
 }
}
void ANextGenCrimeCharacter::Look(const FInputActionValue& V){
 FVector2D L=V.Get<FVector2D>();
 if(Controller){AddControllerYawInput(L.X);AddControllerPitchInput(L.Y);}
}
void ANextGenCrimeCharacter::StartSprint(){GetCharacterMovement()->MaxWalkSpeed=SprintSpeed;}
void ANextGenCrimeCharacter::StopSprint(){GetCharacterMovement()->MaxWalkSpeed=WalkSpeed;}