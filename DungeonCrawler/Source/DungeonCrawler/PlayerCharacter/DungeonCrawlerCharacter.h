// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GenericTeamAgentInterface.h"
#include "DungeonCrawler/AssetGen/EnemyGenerator.h"
#include "DungeonCrawler/AssetGen/WeaponGenerator.h"
#include "DungeonCrawler/PlayerCharacter/InventorySystem.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "DungeonCrawlerCharacter.generated.h"

class APassiveItemBase;
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

//class UInventorySystem;
//class AWeaponGenerator;
class AItemGenerator;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FiveParams(FOnUISetup, float, CurrentHealth, float, MaxHealth, float, CurrentStam, float, MaxStam, float, CurrentHealableAmount);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnPlayerHealthChanged, float, CurrentHealth, float, MaxHealth, bool, IsDamage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPlayerStaminaChanged, float, CurrentStam, float, MaxStam);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerMoneyChanged, float, CurrentMoney);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealAmountChanged, float, CurrentHealableAmount);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerSprint, bool, IsSprinting);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerDeath);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeaponChanged, AWeaponGenerator*, NewWeapon);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBuffItemChanged, AItemGenerator*, NewBuff);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBuffItemUsed, AItemGenerator*, ItemUsed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnPlayerAttack, float, DamageToDeal,float, StaminaCost ,float, KnockbackForce);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerLockon, AEnemyGenerator*, EnemyToAttachTo);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnError, FString, ErrorText);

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
	
	// Jumping and landing overrides for sounds
	void Jump() override;
	void Landed(const FHitResult& Hit) override;
	bool IsJumping = false;
	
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

	//Active healing 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* HealAction;
	void Heal();
	
	//Static mesh and comp for healing item
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* HealingItemComponent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Health")
	UStaticMesh* HealingItem; //future development with different items

	UPROPERTY(BlueprintAssignable, Category = "PlayerStats | Health")
	FOnHealAmountChanged OnHeal;

	//HP regeneration & Timer properties for adding health over time 
	FTimerHandle HealthRegenTimerHandle;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Health")
	float HealAmount = 25.0f; 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PlayerStats | Health")
	float HealthRegenInterval = 0.03f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PlayerStats | Health")
	float PendingRegen = 0.0f; 
	void HealthRegen();

	//heal montage
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Anims)
	UAnimMontage* HealMontage;

	//used for damage, can be called by enemies negative value = damage / positive value = healing (In case needed)
	UFUNCTION(BlueprintCallable, Category = "PlayerStats | Health")
	void ApplyPlayerHealthChange(float Value); 
	UPROPERTY(BlueprintAssignable, Category = "PlayerStats | Health")
	FOnPlayerHealthChanged OnHealthChanged;

	//hit reaction
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Anims)
	UAnimMontage* HitReactionMontage;
	//player death
	UPROPERTY(BlueprintAssignable, Category = PlayerStats)
	FOnPlayerDeath OnPlayerDeath;

	//Stamina
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Stamina")
	float Stamina;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Stamina")
	float MaxStamina;

	//stamina regeneration & Timer properties for adding stamina over time 
	FTimerHandle StaminaRegenTimerHandle;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PlayerStats | Stamina")
	float StaminaRegenRate = 5.0f; 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PlayerStats | Stamina")
	float StaminaRegenInterval = 0.1f;
	
	UFUNCTION(BlueprintCallable, Category = "PlayerStats | Stamina")
	void StartStaminaRegen(); // for beginning regen separately
	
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
	UPROPERTY(BlueprintAssignable, Category = UI)
	FOnUISetup OnUISetup;
	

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
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Combat")
	float DamageMultiplier = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlayerStats | Combat")
	float DamageResistance = 0.0f; //no natural resistace to begin with

	//knockback 
	UFUNCTION(BlueprintCallable, Category = "Combat | Knockback")
	void ApplyKnockbackToTarget(AEnemyGenerator* EnemyToKnockback, float KnockbackPower);
	
	//Hitstop (TODO: MAKE THIS A COMPONENT SO THAT THE ENEMY AND PLAYER CAN USE IT)
	UFUNCTION(BlueprintCallable, Category = "Combat | Hitstop")
	void ApplyHitstopToSelf();
	UFUNCTION(Category = "Combat | Hitstop")
	void EndHitstop();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat | Hitstop")
	float HitstopDuration;
	FTimerHandle HitstopTimerHandle;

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
	
	UPROPERTY(BlueprintAssignable, Category = "Sprint")
	FOnPlayerSprint OnSprint; // used for buleprint FOV timeline
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat | Dodge")
	UAnimMontage* DodgeForwardMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat | Dodge")
	UAnimMontage* DodgeBackwardMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat | Dodge")
	UAnimMontage* DodgeLeftMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat | Dodge")
	UAnimMontage* DodgeRightMontage;

	UFUNCTION() // for handling montage ends and notifies
	void HandleMontageEnded(UAnimMontage* Montage, bool bInterupted);
	UFUNCTION()
	void HandleMontageNotifies(FName NotifyName, const FBranchingPointNotifyPayload& BranchingPointPayload);

	//enemies killed
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float EnemiesKilled;
	
	//interact function and input
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* InteractAction;
	void Interact();

	//interact montage
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Anims)
	UAnimMontage* InteractMontage;
	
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
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* EquipWeaponScrollAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* EquipBuffItemScrollAction;
	
	//Weapon/item equip and input
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat | Weapons")
	AWeaponGenerator* CurrentWeapon;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat | Items")
	AItemGenerator* CurrentItem;

	UFUNCTION(BlueprintCallable, Category = "Combat | Weapons")
	void EquipWeapon(AWeaponGenerator* WepToEquip);
	
	UFUNCTION(BlueprintCallable, Category = "Combat | Items")
	void EquipItem(AItemGenerator* BuffToEquip);
	
	int32 WeaponIndex = 0;
	int32 BuffItemIndex = 0;
	
	void ChangeWeapon();
	void ChangeBuffItem();
	
	UPROPERTY(BlueprintAssignable, Category = "Combat | Weapons")
	FOnWeaponChanged OnWeaponChanged;
	UPROPERTY(BlueprintAssignable, Category = "Combat | Items")
	FOnBuffItemChanged OnItemChanged;
	
	// Use item action + function
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* UseItemAction;
	UFUNCTION(BlueprintCallable, Category = "Combat | Items")
	void UseItem();
	
	UPROPERTY(BlueprintAssignable, Category = "Combat | Items")
	FOnBuffItemUsed OnItemUsed;
	
	//equip montage
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Anims)
	UAnimMontage* EquipMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Anims)
	UAnimMontage* UseBuffMontage;
	
	
	//Weapon drop
	UFUNCTION()
	void DropCurrentWeapon();
	//Drop montage
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Anims)
	UAnimMontage* DropMontage;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* DropWeapon;
	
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
	// set to whoever is locked on to (Can only be an enemy)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = LockOnSettings)
	AEnemyGenerator* LockOnTarget; 
	// lock on widget to use
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = LockOnSettings)
	TSubclassOf<AActor> LockOnWidgetActorClass; 
	// actor for the widget
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = LockOnSettings)
	AActor* LockOnWidget; 
	// range for the lock on trace
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = LockOnSettings)
	float LockOnRange;
	UPROPERTY(BlueprintAssignable, Category = LockOnSettings)
	FOnPlayerLockon OnPlayerLockon; // TODO: Link this to UI for enemy stats
	// handles the trace for the lock on and logic
	void LockOnTrace();
	// Updates lock on distance to check if delock is needed
	void UpdateLockOn();
	
	//Audio
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Audio)
	USoundBase* JumpSound;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Audio)
	USoundBase* LandSound;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Audio)
	USoundBase* HealingSound;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Audio)
	USoundBase* PickupSound;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Audio)
	USoundBase* MoneySound;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Audio)
	USoundBase* HealableSound;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Audio)
	USoundBase* ErrorSound;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Audio)
	USoundBase* WeaponEquipSound;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Audio)
	USoundBase* BuffEquipSound;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Audio)
	USoundBase* NavAppearSound;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Audio)
	USoundBase* NavDisappearSound;
	
	//Navigation system
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* NavigationAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = NavSystem)
	UArrowComponent* NavigationArrow;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Anims)
	UAnimMontage* NavigationMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = NavSystem)
	TSubclassOf<AActor> ExitBP;
	
	void NavigationToExit();
	void PointArrowToTarget();
	
	FTimerHandle NavigationTimerHandle;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = NavSystem)
	float NavTimer = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = NavSystem)
	float NavUptimeTimer = 4.0f;
	
	//In-game error handling
	UPROPERTY(BlueprintAssignable, Category = "Error")
	FOnError OnError;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TSubclassOf<APassiveItemBase> TestItem;
	
	
private:
	FGenericTeamId TeamId;

	
#pragma  endregion
	
};



