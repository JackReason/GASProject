
#include "MyCharacter.h"
#include "Components/InputComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

#include "MyASC.h"
#include "MyASet.h"
#include "GameplayEffect.h"
#include "MyGAb.h"



AMyCharacter::AMyCharacter()
{
	AbilitySystemComponent = CreateDefaultSubobject<UMyASC>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(AbilityReplicationMode);
	
	AttributeSet = CreateDefaultSubobject<UMyASet>("AttributeSet");
}

void AMyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void AMyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMappingContext,0);
		}
	}
	
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyCharacter::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyCharacter::Look);
	}
	

	
}

// Ability System

void AMyCharacter::InitAttributes()
{
	if (AbilitySystemComponent && DefaultEffect)
	{
		FGameplayEffectContextHandle ContextHandle = AbilitySystemComponent->MakeEffectContext();
		
		ContextHandle.AddSourceObject(this);
		
		FGameplayEffectSpecHandle SpecHandle = (AbilitySystemComponent->MakeOutgoingSpec(DefaultEffect, 1 ,ContextHandle));
		if (SpecHandle.IsValid())
		{
			AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
		}
	}
}



UAbilitySystemComponent* AMyCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}



void AMyCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this,this);
	}
	
	//InitAttributes();
	
	//InitDefaultAbilities();
}

void AMyCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this,this);
	}
	
	//InitAttributes();
	
	// if (AbilitySystemComponent && InputComponent)
	// {
	// 	const FGameplayAbilityInputBinds InputBinds("Confirm",
	// 		"Cancel",
	// 		"EGamePlayAbilityInputID",
	// 		static_cast<int32>(EGamePlayAbilityInputID::Confirm),
	// 		static_cast<int32>(EGamePlayAbilityInputID::Cancel));
	// 	
	// 	AbilitySystemComponent->BindAbilityActivationToInputComponent(InputComponent,InputBinds );
	// }
	//
	
}

void AMyCharacter::InitDefaultAbilities()
{
	if (AbilitySystemComponent && HasAuthority())
	{
		for (TSubclassOf<UMyGAb>& Ability : DefaultAbilities)
		{
			int32 InputId = static_cast<int32>(Ability.GetDefaultObject()->AbilityInputID);
			
			AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(Ability, 1, InputId, this));
		}
	}
}


// input

void AMyCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	
	const FRotator Rotation = Controller->GetControlRotation();
	const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);
	
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	AddMovementInput(ForwardDirection, MovementVector.X);
	
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
	AddMovementInput(RightDirection, MovementVector.Y);
}


void AMyCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D LookVector = Value.Get<FVector2D>();
	
	//AddControllerRollInput(LookVector.Y);
	AddControllerYawInput(LookVector.X);
	AddControllerPitchInput(LookVector.Y*(-1));
}

