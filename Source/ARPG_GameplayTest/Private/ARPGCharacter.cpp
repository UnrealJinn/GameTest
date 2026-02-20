// ARPGCharacter.cpp
#include "ARPGCharacter.h"
#include "ARPG_GameplayTest/GameplayAbilitySystem/PlayerAttributeSet.h"
#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbility.h"
#include "GameplayEffect.h"
#include "GameplayTagContainer.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "InputAction.h"
// ────────────────────────────────────────────────────────────────────────────

AARPGCharacter::AARPGCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
    AbilitySystemComponent->SetIsReplicated(true);
    AbilitySystemComponent->SetReplicationMode(ReplicationMode);

    PlayerAttributeSet = CreateDefaultSubobject<UPlayerAttributeSet>(TEXT("PlayerAttributeSet"));
}

UAbilitySystemComponent* AARPGCharacter::GetAbilitySystemComponent() const
{
    return AbilitySystemComponent;
}

void AARPGCharacter::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);

    if (AbilitySystemComponent)
    {
        AbilitySystemComponent->InitAbilityActorInfo(this, this);
    }
}

void AARPGCharacter::OnRep_PlayerState()
{
    Super::OnRep_PlayerState();

    if (AbilitySystemComponent)
    {
        AbilitySystemComponent->InitAbilityActorInfo(this, this);
    }
}

void AARPGCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (!AbilitySystemComponent) return;

    // ── 1. Give Ability ──────────────────────────────────────────────────────
    if (GrantedAbilityClass)
    {
        FGameplayAbilitySpec AbilitySpec(GrantedAbilityClass, 1, INDEX_NONE, this);
        AbilitySystemComponent->GiveAbility(AbilitySpec);
    }

    // ── 2. Send Gameplay Event to Actor ──────────────────────────────────────
    {
        FGameplayTag EventTag = FGameplayTag::RequestGameplayTag(FName("Event.Character.Spawn"));
        FGameplayEventData EventData;
        EventData.Instigator = this;
        EventData.Target     = this;

        UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, EventTag, EventData);
    }

    // ── 3. Bind Mana Attribute Change Delegate ───────────────────────────────
    ManaChangedDelegateHandle = AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
        UPlayerAttributeSet::GetManaAttribute()
    ).AddUObject(this, &AARPGCharacter::HandleManaChanged);

    // ── 4. Register Enhanced Input Mapping Context ───────────────────────────
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(DefaultMappingContext, 0);
        }
    }
}

void AARPGCharacter::HandleManaChanged(const FOnAttributeChangeData& Data)
{
    const float NewValue = Data.NewValue;
    const float OldValue = Data.OldValue;

    if (NewValue < OldValue)
    {
        // Mana decreased — remove active effects with granted tags
        AbilitySystemComponent->RemoveActiveEffectsWithGrantedTags(ManaEffectGrantedTags);

        // After 2.5s apply restore effect to self
        FTimerDelegate DelayedApply;
        DelayedApply.BindLambda([this]()
        {
            if (AbilitySystemComponent && ManaRestoreEffect)
            {
                FGameplayEffectContextHandle ContextHandle = AbilitySystemComponent->MakeEffectContext();
                ContextHandle.AddSourceObject(this);

                FGameplayEffectSpecHandle SpecHandle = AbilitySystemComponent->MakeOutgoingSpec(
                    ManaRestoreEffect, 1, ContextHandle
                );

                if (SpecHandle.IsValid())
                {
                    AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
                }
            }
        });

        GetWorldTimerManager().SetTimer(ManaDelayTimerHandle, DelayedApply, 2.5f, false);
    }
    else
    {
        // Mana did not decrease — check if mana is now at max
        if (PlayerAttributeSet && NewValue >= PlayerAttributeSet->GetManaMax())
        {
            AbilitySystemComponent->RemoveActiveEffectsWithGrantedTags(ManaEffectGrantedTags);
        }
    }
}

void AARPGCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (IA_LeftShift)
        {
            EIC->BindAction(IA_LeftShift, ETriggerEvent::Started, this, &AARPGCharacter::Input_LeftShift);
        }
    }
}

void AARPGCharacter::Input_LeftShift(const FInputActionValue& Value)
{
    if (AbilitySystemComponent && GrantedAbilityClass)
    {
        AbilitySystemComponent->TryActivateAbilityByClass(GrantedAbilityClass);
    }
}

void AARPGCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (AbilitySystemComponent)
    {
        AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
            UPlayerAttributeSet::GetManaAttribute()
        ).Remove(ManaChangedDelegateHandle);
    }

    Super::EndPlay(EndPlayReason);
}

void AARPGCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}