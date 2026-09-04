// Copyright Epic Games, Inc. All Rights Reserved.

#include "DungeonCrawlerCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "InventorySystem.h"
#include "Blueprint/UserWidget.h"
#include "Components/ArrowComponent.h"
#include "DungeonCrawler/DungeonCrawler.h"
#include "DungeonCrawler/AssetGen/EnemyGenerator.h"
#include "DungeonCrawler/AssetGen/ItemGenerator.h"
#include "DungeonCrawler/AssetGen/WeaponGenerator.h"
#include "DungeonCrawler/PassiveItems/PassiveItemBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

//////////////////////////////////////////////////////////////////////////
// ADungeonCrawlerCharacter

ADungeonCrawlerCharacter::ADungeonCrawlerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Create overlap capsule
	OverlapCapsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("OverlapCapsule"));
	OverlapCapsule->SetupAttachment(RootComponent);
	
	HealingItemComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HealingItem"));
	HealingItemComponent->SetupAttachment(GetMesh());
	
	NavigationArrow = CreateDefaultSubobject<UArrowComponent>(TEXT("NavigationArrow"));
	NavigationArrow->SetupAttachment(RootComponent);

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)

	//setting stat values
	MaxHealth = 100.f;
	Health = MaxHealth;
	MaxStamina = 100.f;
	Stamina = MaxStamina;
	Money = 0.f;

	//setting up inventory and weapon
	InventorySystem = CreateDefaultSubobject<UInventorySystem>(TEXT("InventorySystem"));
	CurrentWeapon = nullptr;
	
	IsInventoryOpen = false;

	TeamId = PlayerTeamId;

	EnemiesKilled = 0;
}

void ADungeonCrawlerCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	// empty the inventory
	InventorySystem->Weapons.Empty();
	InventorySystem->BuffItems.Empty();
	
	HealingItemComponent->SetHiddenInGame(true);
	
	FAttachmentTransformRules AttachmentRules(EAttachmentRule::SnapToTarget, true);
	HealingItemComponent->AttachToComponent(GetMesh(), AttachmentRules, FName("Hand_L_Pot"));

	//setup logic for player UI
	if (IsLocallyControlled() && PlayerStatsWidgetClass)
	{
		PlayerStatsWidget = CreateWidget(GetController<APlayerController>(), PlayerStatsWidgetClass);
		if (PlayerStatsWidget)
		{
			PlayerStatsWidget->AddToViewport();
		}
	}

	// this should fire every time a montage ends
	if (UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance())
	{
		AnimInstance->OnMontageEnded.AddDynamic(this, &ADungeonCrawlerCharacter::HandleMontageEnded);
		AnimInstance->OnPlayMontageNotifyBegin.AddDynamic(this, &ADungeonCrawlerCharacter::HandleMontageNotifies);
	}

	//Inital broadcast to catch UI issues
	OnUISetup.Broadcast(Health, MaxHealth, Stamina, MaxStamina, InventorySystem->CurrentHealingItems);
	
	// if (TestItem)
	// {
	// 	APassiveItemBase* NewItem = NewObject<APassiveItemBase>(this, TestItem);
	// 	if (NewItem)
	// 	{
	// 		NewItem->OnEquip(this); 
	// 	}
	// }
}

void ADungeonCrawlerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	static float Timer = 0.f;
	Timer += DeltaTime;
	if (Timer >= 0.5f)
	{
		// Update lock on every half second (can definatly move this to a timer)
		UpdateLockOn();
		Timer = 0.f;
	}

	if (LockOnTarget)
	{
		FVector ZOffset = FVector(0, 0, 150);
		FRotator NewRotation = UKismetMathLibrary::FindLookAtRotation(GetActorLocation() + ZOffset,
			LockOnTarget->GetActorLocation());

		
		GetController()->SetControlRotation(FMath::RInterpTo(GetControlRotation(),NewRotation,
			GetWorld()->GetDeltaSeconds(), 5.0f));
	}
	else
	{
		GetCharacterMovement()->bOrientRotationToMovement = true;
		bUseControllerRotationYaw = false;
	}

	if (isSprinting == true)
	{
		Stamina -= (SprintUseRate * DeltaTime);
		Stamina = FMath::Clamp(Stamina, 0, MaxStamina);
		OnStaminaChanged.Broadcast(Stamina,MaxStamina);

		if (Stamina <= 0)
		{
			EndSprint();
		}
	}
}

FGenericTeamId ADungeonCrawlerCharacter::GetGenericTeamId() const
{
	return TeamId;
}

//////////////////////////////////////////////////////////////////////////
// Input

void ADungeonCrawlerCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void ADungeonCrawlerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::Look);

		//interact
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::Interact);

		//equip weapon slots
		EnhancedInputComponent->BindAction(EquipWeaponSlot1, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::EquipSlot1);
		EnhancedInputComponent->BindAction(EquipWeaponSlot2, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::EquipSlot2);
		EnhancedInputComponent->BindAction(EquipWeaponSlot3, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::EquipSlot3);
		EnhancedInputComponent->BindAction(EquipWeaponSlot4, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::EquipSlot4);
		EnhancedInputComponent->BindAction(EquipWeaponSlot5, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::EquipSlot5);
		
		//change weapon and buff
		EnhancedInputComponent->BindAction(EquipWeaponScrollAction, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::ChangeWeapon);
		EnhancedInputComponent->BindAction(EquipBuffItemScrollAction, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::ChangeBuffItem);
		
		//Use item
		EnhancedInputComponent->BindAction(UseItemAction, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::UseItem);
		
		//drop weapon
		EnhancedInputComponent->BindAction(DropWeapon, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::DropCurrentWeapon);
		
		//attack
		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::Attack);

		//inventory
		EnhancedInputComponent->BindAction(InventoryAction, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::AccessInventory);

		//pause
		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::PauseGame);

		//lock-on
		EnhancedInputComponent->BindAction(LockOnAction, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::LockOnTrace);

		//dodge
		EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::Dodge);

		//sprint
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &ADungeonCrawlerCharacter::StartSprint);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &ADungeonCrawlerCharacter::EndSprint);

		//healing
		EnhancedInputComponent->BindAction(HealAction, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::Heal);
		
		//Navigation
		EnhancedInputComponent->BindAction(NavigationAction, ETriggerEvent::Triggered, this, &ADungeonCrawlerCharacter::NavigationToExit);
	}
	else
	{
		UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void ADungeonCrawlerCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	
		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void ADungeonCrawlerCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void ADungeonCrawlerCharacter::Jump()
{
	Super::Jump();
	
	if (IsJumping == false)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), JumpSound, GetActorLocation());
		IsJumping = true;
	}
}

void ADungeonCrawlerCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
	
	IsJumping = false;
	UGameplayStatics::PlaySoundAtLocation(GetWorld(), LandSound, GetActorLocation());
}

void ADungeonCrawlerCharacter::EquipWeapon(AWeaponGenerator* WepToEquip)
{
	if (!WepToEquip) // no weapon to equip
	{
		return;
	}

	if (CurrentWeapon) // if we already have a current weapon
	{
		// hide then swap to the new weapon
		CurrentWeapon->SetWeaponActive(false);
		CurrentWeapon = WepToEquip;
		CurrentWeapon->SetWeaponActive(true);
	}
	else // if this is our first weapon
	{
		CurrentWeapon = WepToEquip;
		CurrentWeapon->SetWeaponActive(true);
	}
	
	//attach to player hand
	FAttachmentTransformRules AttachmentRules(EAttachmentRule::SnapToTarget, true);
	CurrentWeapon->AttachToComponent(GetMesh(), AttachmentRules, FName("Hand_R_Sword"));
	
	//equip sound
	UGameplayStatics::PlaySound2D(GetWorld(),WeaponEquipSound);
	
	//equip anim
	PlayAnimMontage(EquipMontage, 1);
}

void ADungeonCrawlerCharacter::EquipItem(AItemGenerator* BuffToEquip)
{
	if (!BuffToEquip) // no buff to equip
	{
		return;
	}

	if (CurrentItem) // if we already have a current item
	{
		// hide then swap to the new item
		CurrentItem->SetItemActive(false);
		CurrentItem = BuffToEquip;
		CurrentItem->SetItemActive(true);
	}
	else // if this is our first item
	{
		CurrentItem = BuffToEquip;
		CurrentItem->SetItemActive(true);
	}
	
	//attach to player socket 
	FAttachmentTransformRules AttachmentRules(EAttachmentRule::SnapToTarget, true);
	CurrentItem->AttachToComponent(GetMesh(), AttachmentRules, FName("Buff_Socket"));
	
	//equip sound
	UGameplayStatics::PlaySound2D(GetWorld(),BuffEquipSound);
}

void ADungeonCrawlerCharacter::ChangeWeapon()
{
	WeaponIndex++;
	
	// if the system is active and weapons isnt empty
	if (InventorySystem && InventorySystem->Weapons.IsEmpty() == false)
	{
		// if the index isnt valid then set it to the first 
		if (!InventorySystem->Weapons.IsValidIndex(WeaponIndex))
		{
			WeaponIndex = 0;
		}
		
		AWeaponGenerator* WepToEquip = InventorySystem->Weapons[WeaponIndex];
		EquipWeapon(WepToEquip);
		OnWeaponChanged.Broadcast(WepToEquip);
	}
	else
	{
		UE_LOG(LogTemp, Display, TEXT("System isnt working or you have no weapons"));
	}
}

void ADungeonCrawlerCharacter::ChangeBuffItem()
{
	BuffItemIndex++;
	
	// if the system is active and weapons isnt empty
	if (InventorySystem && InventorySystem->BuffItems.IsEmpty() == false)
	{
		// if the index isnt valid then set it to the first 
		if (!InventorySystem->BuffItems.IsValidIndex(BuffItemIndex))
		{
			BuffItemIndex = 0;
		}
		UE_LOG(LogTemp, Display, TEXT("New index = %i"), BuffItemIndex);
		
		AItemGenerator* BuffToEquip = InventorySystem->BuffItems[BuffItemIndex];
		EquipItem(BuffToEquip); 
		OnItemChanged.Broadcast(BuffToEquip);
	}
	else
	{
		UE_LOG(LogTemp, Display, TEXT("System isnt working or you have no items"));
	}
}

void ADungeonCrawlerCharacter::UseItem()
{
	if (CurrentItem)
	{
		bool ItemUsed = CurrentItem->UseItem(CurrentItem->Stats.BuffType, this);
		
		if (ItemUsed == true)
		{
			FAttachmentTransformRules AttachmentRules(EAttachmentRule::SnapToTarget, true);
			CurrentItem->AttachToComponent(GetMesh(), AttachmentRules, FName("Hand_L_Buff"));
			UGameplayStatics::PlaySound2D(GetWorld(),HealingSound); // use the same drinking noise
			PlayAnimMontage(UseBuffMontage, 1);
			OnItemUsed.Broadcast(CurrentItem); // for UI
			UE_LOG(LogTemp, Display, TEXT("Item used"));
			
		}
		else
		{
			UE_LOG(LogTemp, Display, TEXT("Item not used"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Display, TEXT("No item"));
	}
}

void ADungeonCrawlerCharacter::DropCurrentWeapon()
{
	// only if weapon is valid
	if (CurrentWeapon)
	{
		// disable input and play montage
		DisableInput(UGameplayStatics::GetPlayerController(this, 0));
		PlayAnimMontage(DropMontage, 1);
	}
}

void ADungeonCrawlerCharacter::EquipSlot1()
{
	
	if (InventorySystem && InventorySystem->Weapons.IsValidIndex(0))
	{
		AWeaponGenerator* WepToEquip = InventorySystem->Weapons[0];
		EquipWeapon(WepToEquip);
		OnWeaponChanged.Broadcast(WepToEquip);
	}

}

void ADungeonCrawlerCharacter::EquipSlot2()
{
	if (InventorySystem && InventorySystem->Weapons.IsValidIndex(1))
	{
		AWeaponGenerator* WepToEquip = InventorySystem->Weapons[1];
		EquipWeapon(WepToEquip);
		OnWeaponChanged.Broadcast(WepToEquip);
	}

}

void ADungeonCrawlerCharacter::EquipSlot3()
{
	if (InventorySystem && InventorySystem->Weapons.IsValidIndex(2))
	{
		AWeaponGenerator* WepToEquip = InventorySystem->Weapons[2];
		EquipWeapon(WepToEquip);
		OnWeaponChanged.Broadcast(WepToEquip);
	}

}

void ADungeonCrawlerCharacter::EquipSlot4()
{
	if (InventorySystem && InventorySystem->Weapons.IsValidIndex(3))
	{
		AWeaponGenerator* WepToEquip = InventorySystem->Weapons[3];
		EquipWeapon(WepToEquip);
		OnWeaponChanged.Broadcast(WepToEquip);
		
	}

}

void ADungeonCrawlerCharacter::EquipSlot5()
{
	if (InventorySystem && InventorySystem->Weapons.IsValidIndex(4))
	{
		AWeaponGenerator* WepToEquip = InventorySystem->Weapons[4];
		EquipWeapon(WepToEquip);
		OnWeaponChanged.Broadcast(WepToEquip);
		
	}
	
}

void ADungeonCrawlerCharacter::PauseGame()
{
	
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	
		UGameplayStatics::SetGamePaused(this,true);

		if (PauseWidgetClass)
		{
			PauseWidget = CreateWidget<UUserWidget>(PlayerController, PauseWidgetClass);
			if (PauseWidget)
			{
				PauseWidget->AddToViewport();

				FInputModeGameAndUI InputModeData;
				PlayerController->SetInputMode(InputModeData);
				PlayerController->SetShowMouseCursor(true);
			}
		}
		
	//tried unpause here, didnt work (added button in pause menu)
}


void ADungeonCrawlerCharacter::ApplyPlayerHealthChange(float Value)
{
	//negative value = damage / positive value = healing (In case needed)
	if (Value < 0) //aka if its damage
	{
		Health += Value + DamageResistance;
		UE_LOG(LogTemp, Warning, TEXT("%f"), Health);
		Health = FMath::Clamp(Health, 0, MaxHealth);
		
		// stop sprinting and healing if hit
		EndSprint(); 
		if (GetWorld()->GetTimerManager().IsTimerActive(HealthRegenTimerHandle))
		{
			GetWorld()->GetTimerManager().ClearTimer(HealthRegenTimerHandle);
		}
		if (HitReactionMontage)
		{
			PlayAnimMontage(HitReactionMontage, 1.0f);
		}
		
		//for the UI
		OnHealthChanged.Broadcast(Health, MaxHealth, true);
	}
	else
	{
		Health += Value;
		Health = FMath::Clamp(Health, 0, MaxHealth);
		
		//for the UI
		OnHealthChanged.Broadcast(Health, MaxHealth, false);
	}

	if (Health <= 0)
	{
		//clear all timers if player is dead
		GetWorld()->GetTimerManager().ClearAllTimersForObject(this);
		OnPlayerDeath.Broadcast();
	}

}

void ADungeonCrawlerCharacter::Heal()
{
	// if the inventory is valid and we have enough heals
	if (InventorySystem && InventorySystem->CurrentHealingItems > 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("Healing for %f") ,HealAmount);
		
		InventorySystem->CurrentHealingItems--;//Deincrement healing items
		
		HealingItemComponent->SetHiddenInGame(false); //show the potion
		
		PlayAnimMontage(HealMontage, 1); //play heal montage
		
		UGameplayStatics::PlaySound2D(GetWorld(),HealingSound); //play heal sound
		
		OnHeal.Broadcast(InventorySystem->CurrentHealingItems); //broadcast for the UI
		
		PendingRegen += HealAmount; //pool regen amount

		//if timer isnt already valid, start one
		if (!GetWorld()->GetTimerManager().IsTimerActive(HealthRegenTimerHandle))
		{
			GetWorld()->GetTimerManager().SetTimer(
				HealthRegenTimerHandle,
				this,
				&ADungeonCrawlerCharacter::HealthRegen,
				GetWorld()->GetDeltaSeconds(),
				true
				);
		}
		
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Ether yur system aint valid or you out of heals my boy"));
	}
	
	/* TODO: Add this
	 * also add an animation for when you have no healables
	 */
}

void ADungeonCrawlerCharacter::HealthRegen()
{
	float HealthPerTick = HealAmount * HealthRegenInterval;

	// if theres not enough left in the pool, set it to whats left
	if (PendingRegen < HealthPerTick)
	{
		HealthPerTick = PendingRegen;
	}
	
	Health += HealthPerTick; 
	Health = FMath::Clamp(Health, 0, MaxHealth);

	PendingRegen -= HealthPerTick; // tick the bucket down

	OnHealthChanged.Broadcast(Health,MaxHealth, false);

	if (Health >= MaxHealth || PendingRegen <= 0)
	{
		//clear timer and pool if health is max or theres no more regeneration
		GetWorld()->GetTimerManager().ClearTimer(HealthRegenTimerHandle);
		PendingRegen = 0.0f; 
	}
}

void ADungeonCrawlerCharacter::ApplyStaminaChange(float Value)
{
	//negative value = loss / positive value = gain (In case needed)
	Stamina += Value;
	Stamina = FMath::Clamp(Stamina, 0, MaxStamina);
	//for the UI
	OnStaminaChanged.Broadcast(Stamina,MaxStamina);
		
}

void ADungeonCrawlerCharacter::StartStaminaRegen()
{
	if (!GetWorld()->GetTimerManager().IsTimerActive(StaminaRegenTimerHandle))
	{
		GetWorld()->GetTimerManager().SetTimer(
			StaminaRegenTimerHandle,
			this,
			&ADungeonCrawlerCharacter::StaminaRegen,
			GetWorld()->GetDeltaSeconds(),
			true
			);
		
	}
}

void ADungeonCrawlerCharacter::StaminaRegen()
{
	//add stamina back with a consistent rate
	Stamina += StaminaRegenRate * StaminaRegenInterval; 
	Stamina = FMath::Clamp(Stamina, 0, MaxStamina);

	OnStaminaChanged.Broadcast(Stamina,MaxStamina);

	if (Stamina >= MaxStamina)
	{
		//clear timer if stamina is max
		GetWorld()->GetTimerManager().ClearTimer(StaminaRegenTimerHandle);
	}
}

void ADungeonCrawlerCharacter::AccessInventory()
{

	//InventorySystem->PrintInventoryToScreen(); //test
	
	if (IsInventoryOpen == false)
	{
		UE_LOG(LogTemp, Display, TEXT("Inventory System Accessed"));
		if (InventoryWidgetClass)
		{
			InventoryWidget = CreateWidget(GetController<APlayerController>(), InventoryWidgetClass);
			if (InventoryWidget)
			{
				InventoryWidget->AddToViewport();
				IsInventoryOpen = true;
		
				
		
				for (int32 i = 0; i < InventorySystem->Weapons.Num(); ++i)
				{
					AWeaponGenerator* Weapon = InventorySystem->Weapons[i];
					if (Weapon)
					{
						float AttackDamage = Weapon->Stats.Damage;
						UE_LOG(LogTemp, Warning, TEXT("A weapon with %.1f damage!"), AttackDamage);
					}
				}
			}
		}
	}
	else
	{
		UE_LOG(LogTemp, Display, TEXT("Inventory System Closed"));
		if (InventoryWidgetClass)
		{
			if (InventoryWidget)
			{
				InventoryWidget->Destruct();
				IsInventoryOpen = false;
			}
		}
	}
}

void ADungeonCrawlerCharacter::Attack()
{
	if (CurrentWeapon)
	{
		float StaminaCost = CurrentWeapon->Stats.StaminaCost;
		
		if (StaminaCost < Stamina)
		{
			// stamina cost and regen moved to attack script in BP for now
			
			float AttackDamage = CurrentWeapon->Stats.Damage * DamageMultiplier;
			float KnockbackForce = CurrentWeapon->Stats.KnockbackForce;

			OnPlayerAttack.Broadcast(-AttackDamage, -StaminaCost ,KnockbackForce); // new logic for animations
			
			#pragma region // old attack function
			// //Trace and trace params
			// FVector Start = GetActorLocation();
			// FVector End = Start + (GetActorForwardVector() * 200.f); //trace forward 200m
			// float Radius = 50.f; //radius of sphere
			// TArray<AActor*> IgnoringActors;
			// IgnoringActors.Add(this);
			//
			// TArray<TEnumAsByte<EObjectTypeQuery>> ObjectType;
			// ObjectType.Add(UEngineTypes::ConvertToObjectType(ECC_GameTraceChannel3)); // Enemy channel
			//
			// FHitResult HitResult;
			//
			// bool AttackTrace = UKismetSystemLibrary::SphereTraceSingleForObjects(
			// GetWorld(),
			// Start,
			// End,
			// Radius,
			// ObjectType,
			// false,
			// IgnoringActors,
			// EDrawDebugTrace::ForDuration,
			// HitResult,
			// true
			// );
			//
			// //stamina cost for attack (regardless of hit)
			//
			// if (AttackTrace)
			// {
			// 	AEnemyGenerator* HitEnemy = Cast<AEnemyGenerator>(HitResult.GetActor());
			// 	if (HitEnemy)
			// 	{
			// 		
			// 		
			// 		if (HitEnemy->Stats.Health <= AttackDamage && !HitEnemy->IsDead) //enemy is going to die
			// 		{
			// 			EnemiesKilled ++;
			// 		}
			//
			// 		HitEnemy->ApplyEnemyHealthChange(-AttackDamage);
			// 		ApplyKnockbackToTarget(HitEnemy, 1000.f); // test number
			// 		
			// 	}
			// }
			#pragma endregion 

			
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Naw dude you cant swing that"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Punching with fists (No weapon equipped)"));
	}
}

void ADungeonCrawlerCharacter::ApplyKnockbackToTarget(AEnemyGenerator* EnemyToKnockback, float KnockbackPower)
{
	//Knockback logic
	FVector PlayerLocation = GetActorLocation();
	FVector EnemyLocation = EnemyToKnockback->GetActorLocation();
	FVector KnockbackDirection = (EnemyLocation - PlayerLocation).GetSafeNormal();
	FVector KnockbackForce = KnockbackDirection * KnockbackPower;
	KnockbackForce.Z += 75.f; // Upward knock

	//Knockback enemy
	EnemyToKnockback->LaunchCharacter(KnockbackForce, true, true);
}

void ADungeonCrawlerCharacter::ApplyHitstopToSelf()
{
	CustomTimeDilation = 0.0f;
	
	if (!GetWorld()->GetTimerManager().IsTimerActive(HitstopTimerHandle))
	{
		GetWorld()->GetTimerManager().SetTimer(HitstopTimerHandle, 
			this,
			&ADungeonCrawlerCharacter::EndHitstop,
			HitstopDuration);
	}
}

void ADungeonCrawlerCharacter::EndHitstop()
{
	CustomTimeDilation = 1.0f;
}

void ADungeonCrawlerCharacter::Dodge()
{
	if (isDodging == false && Stamina >= DodgeCost)
	{
		//if when we dodge we are regenerating, clear regeneration
		if (GetWorld()->GetTimerManager().IsTimerActive(StaminaRegenTimerHandle))
		{
			GetWorld()->GetTimerManager().ClearTimer(StaminaRegenTimerHandle);
		}
		
		isDodging = true;

		//rather than use ApplyStaminaChange, remove it manually then start regen once dodge is over
		Stamina -= DodgeCost;
		OnStaminaChanged.Broadcast(Stamina,MaxStamina);

		GetMesh()->SetCollisionProfileName("DodgeProfile", true);
		
		EDodgeDirection DodgeDirection = GetDodgeDirection();
		UAnimMontage* DodgeToUse = nullptr;

		switch (DodgeDirection)
		{
		case EDodgeDirection::Forward:
			DodgeToUse = DodgeForwardMontage;
			break;
		case EDodgeDirection::Backward:
			DodgeToUse = DodgeBackwardMontage;
			break;
		case EDodgeDirection::Right:
			DodgeToUse = DodgeRightMontage;
			break;
		case EDodgeDirection::Left:
			DodgeToUse = DodgeLeftMontage;
			break;
		}

		if (DodgeToUse)
		{
			PlayAnimMontage(DodgeToUse, 1.0f);
		}
	}
}

EDodgeDirection ADungeonCrawlerCharacter::GetDodgeDirection()
{
	// get the last movement direction
	FVector Input = GetLastMovementInputVector();

	if (Input.IsNearlyZero()) // if not moving. dodge back
	{
		return EDodgeDirection::Backward;
	}

	// dot products based on where the player is facing
	Input.Normalize();
	float ForwardDot = FVector::DotProduct(Input, GetActorForwardVector());
	float RightDot = FVector::DotProduct(Input, GetActorRightVector());

	if (FMath::Abs(ForwardDot) > FMath::Abs(RightDot)) // forward or back
	{
		if (ForwardDot > 0.0f)
		{
			return EDodgeDirection::Forward;
		}
		else
		{
			return EDodgeDirection::Backward;
		}
	}
	else // left or  right
	{
		if (RightDot > 0.0f)
		{
			return EDodgeDirection::Right;
		}
		else
		{
			return EDodgeDirection::Left;
		}
	}
}

void ADungeonCrawlerCharacter::StartSprint()
{
	UCharacterMovementComponent* PlayerMovement = GetCharacterMovement();
	if (isSprinting == false)
	{
		isSprinting = true;
		PlayerMovement->MaxWalkSpeed *= 1.5;
		UE_LOG(LogTemp, Warning, TEXT("Sprinting at %f"), PlayerMovement->MaxWalkSpeed);
		OnSprint.Broadcast(true); // for FOV change

		//if regening stamina, stop 
		if (GetWorld()->GetTimerManager().IsTimerActive(StaminaRegenTimerHandle)) 
		{
			GetWorld()->GetTimerManager().ClearTimer(StaminaRegenTimerHandle);
		}
	}
}

void ADungeonCrawlerCharacter::EndSprint()
{
	UCharacterMovementComponent* PlayerMovement = GetCharacterMovement();
	if (isSprinting == true)
	{
		PlayerMovement->MaxWalkSpeed /= 1.5;
		UE_LOG(LogTemp, Warning, TEXT("Sprinting at %f"), PlayerMovement->MaxWalkSpeed);
		isSprinting = false;
		OnSprint.Broadcast(false);
		StartStaminaRegen(); //kickstart stamina recovery
	}
	
}


void ADungeonCrawlerCharacter::HandleMontageEnded(UAnimMontage* Montage, bool bInterupted)
{
	// if the montage ending is any of our dodges, we're not dodging anymore
	if (Montage == DodgeForwardMontage || 
		Montage == DodgeBackwardMontage || 
		Montage == DodgeLeftMontage || 
		Montage == DodgeRightMontage)
	{
		isDodging = false;
		StartStaminaRegen(); //kickstart stamina recovery
		GetMesh()->SetCollisionProfileName("PlayerProfile", true);
	}
	
	if (Montage == HealMontage)
	{
		//hide healing potion after use
		HealingItemComponent->SetHiddenInGame(true);
	}
	
	if (Montage == NavigationMontage)
	{
		UGameplayStatics::PlaySound2D(GetWorld(),NavAppearSound);
		
		if (!GetWorld()->GetTimerManager().IsTimerActive(NavigationTimerHandle))
		{
			GetWorld()->GetTimerManager().SetTimer
			(NavigationTimerHandle,
				this,
				&ADungeonCrawlerCharacter::PointArrowToTarget,
				0.01,
				true);
		}
		
		NavigationArrow->SetVisibility(true, true);
	}
	
	if (Montage == DropMontage)
	{
		EnableInput(UGameplayStatics::GetPlayerController(this, 0));
	}
	
	if (Montage == UseBuffMontage)
	{
		InventorySystem->DropBuffItem(CurrentItem, true);
		CurrentItem = nullptr;
		OnItemChanged.Broadcast(CurrentItem);
	}
}

void ADungeonCrawlerCharacter::HandleMontageNotifies(FName NotifyName,
	const FBranchingPointNotifyPayload& BranchingPointPayload)
{
	// Just handles dropping a weapon currently
	if (NotifyName == TEXT("DropWeapon"))
	{
		InventorySystem->DropWeapon(CurrentWeapon);
		CurrentWeapon = nullptr;
		OnWeaponChanged.Broadcast(CurrentWeapon);
	}
}

void ADungeonCrawlerCharacter::Interact()
{
	FVector StartPoint = GetActorLocation();
	FVector ForwardOffset = FollowCamera->GetForwardVector() * 100.f; //trace 500cm fowards
	FVector EndPoint = StartPoint + ForwardOffset; 
	FHitResult HitResult;

	// Array for detecting specific trace types by object
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectType;
	ObjectType.Add(UEngineTypes::ConvertToObjectType(ECC_GameTraceChannel5)); //Interactable

	TArray<AActor*> IgnoringActors;
	IgnoringActors.Add(this);
	//IgnoringActors.Add();
	
	//TArray<AActor*> EnemyActors;
	//UGameplayStatics::GetAllActorsOfClass(GetWorld(), AEnemyGenerator::StaticClass(), EnemyActors);
	//IgnoringActors.Append(EnemyActors);
	
	float Radius = 50.f; //radius of sphere
	
	//do the sphere trace
	
	bool ObjectTrace = UKismetSystemLibrary::SphereTraceSingleForObjects(
		GetWorld(),
		StartPoint,
		EndPoint,
		Radius,
		ObjectType,
		false,
		IgnoringActors,
		EDrawDebugTrace::ForOneFrame,
		HitResult,
		true
		);
	
	
	if (ObjectTrace)
	{
		AActor* TraceHit = HitResult.GetActor();
		
		if (TraceHit)
		{
			//play if you have hit an item
			PlayAnimMontage(InteractMontage, 1);
			UGameplayStatics::PlaySound2D(GetWorld(),PickupSound);
			
			// if its a weapon
			if (TraceHit->ActorHasTag(FName("Weapon")))
			{
				AWeaponGenerator* HitWeapon = Cast<AWeaponGenerator>(TraceHit);
			
				if (InventorySystem && HitWeapon)
				{
					if (InventorySystem->Weapons.Num() < InventorySystem->MaxWeaponSlots)
					{
						InventorySystem->AddWeapon(HitWeapon);
						if (InventorySystem->Weapons.Num() == 1) // is this our first weapon
						{
							EquipWeapon(HitWeapon);
							OnWeaponChanged.Broadcast(HitWeapon);
						}
					}
					else // Weapons are full
					{
						OnError.Broadcast(TEXT("WEAPON INVENTORY FULL"));
						UGameplayStatics::PlaySound2D(GetWorld(),ErrorSound);
					}
				}
			}
			// if its an item
			else if (TraceHit->ActorHasTag(FName("Item")))
			{
				AItemGenerator* HitItem = Cast<AItemGenerator>(TraceHit);

				if (HitItem) //TODO: Change this to be a switch statement
				{
					UE_LOG(LogTemp, Warning, TEXT("Item hit"));
					
					//if the item is a treasure, add its money
					if (HitItem->Stats.ItemType == EItemType::Treasure)
					{
						UE_LOG(LogTemp, Warning, TEXT("Treasure"));
						
						float ValueToAdd = HitItem->Stats.Value;
						Money += ValueToAdd;
						OnMoneyChanged.Broadcast(Money);
						UGameplayStatics::PlaySound2D(GetWorld(),MoneySound);
						HitItem->Destroy(false);
					}
					//if the item is a healing item, attempt to add to current healing item count
					else if (HitItem->Stats.ItemType == EItemType::Healable)
					{
						UE_LOG(LogTemp, Warning, TEXT("Heal"));
						//you have space
						if (InventorySystem->CurrentHealingItems < InventorySystem->MaxHealingItems)
						{
							// if the amount exceeds the max, set it to max
							if (HitItem->Stats.HealablesToAdd + InventorySystem->CurrentHealingItems > InventorySystem->MaxHealingItems)
							{
								InventorySystem->CurrentHealingItems = InventorySystem->MaxHealingItems;
							}
							else
							{
								InventorySystem->CurrentHealingItems += HitItem->Stats.HealablesToAdd;
							}
							
							UGameplayStatics::PlaySound2D(GetWorld(),HealableSound);
							OnHeal.Broadcast(InventorySystem->CurrentHealingItems);
							HitItem->Destroy(false);
							
						}
						else //you have no space
						{
							UE_LOG(LogTemp, Warning, TEXT("Nothing"));
							UGameplayStatics::PlaySound2D(GetWorld(),ErrorSound);
							OnError.Broadcast(TEXT("HEALING ITEMS FULL"));
						}
					}
					else if (HitItem->Stats.ItemType == EItemType::BuffItem)
					{
						UE_LOG(LogTemp, Warning, TEXT("buff"));
						if (InventorySystem->BuffItems.Num() < InventorySystem->MaxBuffItemSlots)
						{
							InventorySystem->AddBuffItem(HitItem);
							if (InventorySystem->BuffItems.Num() == 1)
							{
								EquipItem(HitItem);
								OnItemChanged.Broadcast(HitItem);
							}
						}
						else
						{
							OnError.Broadcast(TEXT("BUFF ITEMS FULL"));
							UGameplayStatics::PlaySound2D(GetWorld(),ErrorSound);
						}
						
					}
					
				}
			}
			else if (TraceHit->ActorHasTag(FName("Passive")))
			{
				UE_LOG(LogTemp, Warning, TEXT("Passive"));
				
				APassiveItemBase* HitPassive = Cast<APassiveItemBase>(TraceHit);
				
				if (HitPassive)
				{
					//TODO revert to single function for add and equip
					HitPassive->OnEquip(this);
					InventorySystem->AddPassiveItem(HitPassive);
				}
				
				//TODO Add stuff for equiping item and adding it to inventory 
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("Nothing to collect"));
			}
			
		}
		
	}
}

void ADungeonCrawlerCharacter::LockOnTrace()
{
	// gets player movement for cam tracking
	UCharacterMovementComponent* PlayerMovement = GetCharacterMovement();

	//trace settings
	FVector StartPoint = GetActorLocation();
	FVector ForwardOffset = FollowCamera->GetForwardVector() * LockOnRange; //trace fowards based on the lockon range
	FVector EndPoint = StartPoint + ForwardOffset; 
	FHitResult HitResult;

	TArray<AActor*> IgnoringActors;
	IgnoringActors.Add(this);

	// Array for detecting specific trace types by object
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectType;
	ObjectType.Add(UEngineTypes::ConvertToObjectType(ECC_GameTraceChannel3)); //Enemy
	
	if (!LockOnTarget) // if you have no lock-on target, perform a lock on trace
	{
		bool ObjectTrace = UKismetSystemLibrary::SphereTraceSingleForObjects(
		GetWorld(),
		StartPoint,
		EndPoint,
		125.0f,
		ObjectType,
		false,
		IgnoringActors,
		EDrawDebugTrace::ForDuration,
		HitResult,
		true
		);

		if (ObjectTrace)
		{
			// the hit object can only be an enemy (For turning Enemy health bar off and on as well as other elements)
			AEnemyGenerator* TraceHit = Cast<AEnemyGenerator>(HitResult.GetActor());
			if (TraceHit)
			{
				//set the target and player movement
				LockOnTarget = TraceHit;
				bUseControllerRotationYaw = true;
				PlayerMovement->bOrientRotationToMovement = false;

				//Spawning lock on ball
				FVector TargetLocation = LockOnTarget->GetActorLocation();
				FRotator TargetRotation = LockOnTarget->GetActorRotation();

				FActorSpawnParameters SpawnParameters;
				SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

				FAttachmentTransformRules CustomRules(
				EAttachmentRule::SnapToTarget, 
				EAttachmentRule::SnapToTarget,    
				EAttachmentRule::SnapToTarget, 
				true                           
				);

				LockOnWidget = GetWorld()->SpawnActor<AActor>(LockOnWidgetActorClass, TargetLocation, TargetRotation, SpawnParameters);
				LockOnWidget->AttachToActor(LockOnTarget, CustomRules);
				if (LockOnTarget->Implements<ULockOnInterface>())
				{
					ILockOnInterface::Execute_OnPlayerLockOn(LockOnTarget);
				}
			}
		}
	}
	else // You are already locked onto a target
	{
		//clear the target and lock ball (Player movement handled by tick check)
		if (LockOnTarget->Implements<ULockOnInterface>())
		{
			ILockOnInterface::Execute_OnPlayerUnlock(LockOnTarget);
		}
		LockOnTarget = nullptr;
		LockOnWidget->Destroy();
		LockOnWidget = nullptr;
	}
}

void ADungeonCrawlerCharacter::UpdateLockOn()
{
	//Updates the lock on so that if the player moves too far away, Delock
	
	if (LockOnTarget)
	{
		float DistanceToTarget = FVector::Distance(this->GetActorLocation(), LockOnTarget->GetActorLocation());
		
		UE_LOG(LogTemp, Warning, TEXT("DistanceToTarget: %f"), DistanceToTarget);
		
		if (DistanceToTarget > LockOnRange)
		{
			if (LockOnTarget->Implements<ULockOnInterface>())
			{
				ILockOnInterface::Execute_OnPlayerUnlock(LockOnTarget);
			}
			LockOnTarget = nullptr;
			LockOnWidget->Destroy();
			LockOnWidget = nullptr;
		}
	}
}

void ADungeonCrawlerCharacter::NavigationToExit()
{
	/*
	 * pretty much a begin, plays the montage which upon finishing shows and points the arrow.
	 * Dont do if we already have a timer active
	 */
	if (!GetWorld()->GetTimerManager().IsTimerActive(NavigationTimerHandle))
	{
		PlayAnimMontage(NavigationMontage, 1);
	}
	else
	{
		UGameplayStatics::PlaySound2D(GetWorld(), ErrorSound);
	}
	
}

void ADungeonCrawlerCharacter::PointArrowToTarget()
{
	float TimerRate = 0.01f;
	
	NavTimer += TimerRate;
	
	UE_LOG(LogTemp, Warning, TEXT("Timer: %f"), NavTimer);
	
	FVector ExitLocation = UGameplayStatics::GetActorOfClass(GetWorld(), ExitBP)->GetActorLocation();;
	FVector ArrowLocation = NavigationArrow->GetComponentLocation();
	FRotator FacingRotation = UKismetMathLibrary::FindLookAtRotation(ArrowLocation,ExitLocation);
	
	NavigationArrow->SetWorldRotation(FacingRotation);
	
	if (NavTimer >= NavUptimeTimer)
	{
		NavigationArrow->SetVisibility(false,false);
		UGameplayStatics::PlaySound2D(GetWorld(),NavDisappearSound);
		NavUptimeTimer = 0.0f;
		GetWorld()->GetTimerManager().ClearTimer(NavigationTimerHandle);
	}
}

