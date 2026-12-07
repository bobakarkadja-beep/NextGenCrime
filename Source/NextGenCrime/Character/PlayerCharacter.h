#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnhancedInputComponent.h"
#include "SpringArmComponent.h"
#include "Camera/CameraComponent.h"
UCLASS()
class ANextGenCrimeCharacter : public ACharacter {
 GENERATED_BODY()
public:
 ANextGenCrimeCharacter();
 virtual void SetupPlayerInputComponent(UInputComponent*) override;
 UPROPERTY(VisibleAnywhere) USpringArmComponent* SpringArm;
 UPROPERTY(VisibleAnywhere) UCameraComponent* FollowCamera;
 UPROPERTY(EditAnywhere) float WalkSpeed=300.f;
 UPROPERTY(EditAnywhere) float SprintSpeed=600.f;
 void Move(const FInputActionValue&);
 void Look(const FInputActionValue&);
 void StartSprint(); void StopSprint();
};