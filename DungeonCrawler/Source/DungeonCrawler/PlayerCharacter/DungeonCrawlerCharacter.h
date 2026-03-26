// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GenericTeamAgentInterface.h"
#include "DungeonCrawler/AssetGen/EnemyGenerator.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "DungeonCrawlerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

class UInventorySystem;
class AWeaponGenerator;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPlayerHealthChanged, float, CurrentHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPlayerStaminaChanged, float, CurrentStam, float, MaxStam);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerMoneyChanged, float, CurrentMoney);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerDeath);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeaponChanged, float, WeaponSlot);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPlayerAttack, float, DamageToDeal, float, KnockbackForce);

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UENUM(BlueprintType) 
enum class EDodgeDirection : uint8
{
	Forward,
	Backward,
	Left,
	Right,
};

UCLASS(config=Game)
class ADungeonCrawlerCharacter : public ACharacter, public IGenericTeamAgentInterface
{
#pragma region //BaseUECharacterSettings
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	/** Overlap For items */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCapsuleComponent* OverlapCapsule;
	
	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;

public:
	ADungeonCrawlerCharacter();

	void BeginPlay() override;

	void Tick(float DeltaTime) override;

	virtual FGenericTeamId GetGenericTeamId() const override;

protected:

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);
	
	virtual void NotifyControllerChanged() override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
#pragma endregion

#pragma region //Added stuff for the game
	//Stats + UI
	//HP
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Health")
	float Health;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Health")
	float MaxHealth;

	//Passive healing prototype
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Health")
	float HealthRegenRate = 1.0f; //amount of health to add
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Health")
	float HealthRegenInterval = 1.0f; //How often to add health

	//Active healing prototype
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* HealAction;
	void Heal();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Health")
	float HealthRecoveryAmount;

	//HP regeneration
	FTimerHandle HealthRegenTimerHandle;
	void HealthRegen();

	UFUNCTION(BlueprintCallable, Category = "PlayerStats | Health")
	void ApplyPlayerHealthChange(float Value); //used for damage, can be called by enemies
	UPROPERTY(BlueprintAssignable, Category = "PlayerStats | Health")
	FOnPlayerHealthChanged OnHealthChanged;
	
	//player death
	UPROPERTY(BlueprintAssignable, Category = PlayerStats)
	FOnPlayerDeath OnPlayerDeath;

	//Stamina
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Stamina")
	float Stamina;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Stamina")
	float MaxStamina;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Stamina")
	float StaminaRegenRate = 5.0f; //amount of stamina to add
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Stamina")
	float StaminaRegenInterval = 0.1f; //How often to add stamina

	//stamina regeneration
	FTimerHandle StaminaRegenTimerHandle;
	void StaminaRegen();
	
	UFUNCTION(BlueprintCallable, Category = "PlayerStats | Stamina")
	void ApplyStaminaChange(float Value); //used for stamina, can be called by enemies
	UPROPERTY(BlueprintAssignable, Category = "PlayerStats | Stamina")
	FOnPlayerStaminaChanged OnStaminaChanged;
	

	//score/money
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = PlayerStats)
	float Money;
	UPROPERTY(BlueprintAssignable, Category = PlayerStats)
	FOnPlayerMoneyChanged OnMoneyChanged;

	//player UI
	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<UUserWidget> PlayerStatsWidgetClass;
	UPROPERTY()
	UUserWidget* PlayerStatsWidget;

	//inventory + UI
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Inventory)
	UInventorySystem* InventorySystem;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* InventoryAction;

	void AccessInventory();
	bool IsInventoryOpen;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<UUserWidget> InventoryWidgetClass;
	UPROPERTY()
	UUserWidget* InventoryWidget;

	//attack and attack action
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* AttackAction;
	void Attack();

	//knockback 
	UFUNCTION(BlueprintCallable, Category = Combat)
	void ApplyKnockbackToTarget(AEnemyGenerator* EnemyToKnockback, float KnockbackPower);

	UPROPERTY(BlueprintAssignable, Category = PlayerStats)
	FOnPlayerAttack OnPlayerAttack;

	//Dodge and dodge action
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* DodgeAction;

	void Dodge();
	EDodgeDirection GetDodgeDirection();
	bool isDodging;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Stamina")
	float DodgeCost = 20.0f;

	//Sprint and sprint action
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* SprintAction;

	void StartSprint();
	void EndSprint();
	bool isSprinting;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Stamina")
	float SprintUseRate = 10.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat | Dodge")
	UAnimMontage* DodgeForwardMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat | Dodge")
	UAnimMontage* DodgeBackwardMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat | Dodge")
	UAnimMontage* DodgeLeftMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat | Dodge")
	UAnimMontage* DodgeRightMontage;

	UFUNCTION() // for handling a dodge end
	void HandleMontageEnded(UAnimMontage* Montage, bool bInterupted);

	//hit reaction
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Combat)
	UAnimMontage* HitReactionMontage;

	//enemies killed
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float EnemiesKilled;
	
	//interact function and input
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* InteractAction;

	void Interact();

	//Weapon equip and input
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Combat)
	AWeaponGenerator* CurrentWeapon;

	UFUNCTION(BlueprintCallable, Category = Combat)
	void EquipWeapon(AWeaponGenerator* WepToEquip);

	UPROPERTY(BlueprintAssignable, Category = Combat)
	FOnWeaponChanged OnWeaponChanged;

	//not good practice but until i figure out inventory systems it'll have to do

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* EquipWeaponSlot1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* EquipWeaponSlot2;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* EquipWeaponSlot3;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* EquipWeaponSlot4;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* EquipWeaponSlot5;
	
	void EquipSlot1();
	void EquipSlot2();
	void EquipSlot3();
	void EquipSlot4();
	void EquipSlot5();

	//pause menu and input
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* PauseAction;

	void PauseGame();

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<UUserWidget> PauseWidgetClass;
	UPROPERTY()
	UUserWidget* PauseWidget;

	//Lock-on and input
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LockOnAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = LockOnSettings)
	AActor* LockOnTarget;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = LockOnSettings)
	TSubclassOf<AActor> LockOnWidgetActorClass;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = LockOnSettings)
	AActor* LockOnWidget;
	
	void LockOn();

private:
	FGenericTeamId TeamId;

	
#pragma  endregion
	
};



