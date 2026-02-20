# ARPG Gameplay Test -- GAS-Based Leap Slam Implementation

## Overview

This project implements a modular Gameplay Ability System (GAS)
framework in Unreal Engine 5.5 using the Top-Down template as a base.
The primary objective was to design a scalable ARPG-oriented
architecture and implement the **Leap Slam** ability inspired by *Path
of Exile*.

The focus of this implementation is system design, extensibility,
scalability, and correct usage of Unreal's Gameplay Ability System.

------------------------------------------------------------------------

# Engine & Template

-   **Engine Version:** Unreal Engine 5.5\
-   **Base Template:** Top-Down Template (C++)

The template was extended to support a modular GAS-driven combat
framework.

------------------------------------------------------------------------

# Architectural Goals

This implementation prioritizes:

-   Modular gameplay systems
-   Proper use of GAS (no manual health manipulation)
-   Expandability toward a full ARPG
-   Clear separation of responsibilities
-   Multiplayer-ready architecture

------------------------------------------------------------------------

# Core Systems

## 1. Gameplay Ability System Integration

The `AbilitySystemComponent` (ASC) is attached to the player character.

Responsibilities:

-   Ability activation
-   GameplayEffect application
-   Attribute management
-   Replication handling

All gameplay interactions (damage, mana consumption, cooldowns) flow
through GAS.

------------------------------------------------------------------------

## 2. Attribute System

### AttributeSet: `UPlayerAttributeSet`

Implemented attributes:

-   Health
-   MaxHealth
-   Mana
-   MaxMana
-   AttackSpeed

All attributes use `FGameplayAttributeData` to support:

-   Replication
-   Modifier stacking
-   GameplayEffect interaction
-   Future scalability (buffs, debuffs, resistances)

### Attribute Accessors

Each attribute uses standard GAS macros:

``` cpp
ATTRIBUTE_ACCESSORS(UPlayerAttributeSet, Health)
```

Attributes are accessed using:

``` cpp
GetFloatAttributeFromAbilitySystemComponent;
```

### Attribute Handling

-   Clamps Health and Mana values
-   Handles death when Health reaches zero

This keeps combat logic centralized inside the AttributeSet.

------------------------------------------------------------------------

# 3. Leap Slam Ability

## Activation Flow

ActivateAbility\
→ CommitAbility\
→ PlayMontageAndWait\
→ ApplyRootMotionJumpForce (via Anim Notify)\
→ OnLanded → Apply AoE Damage and a dummy VFX using 'ExcuteGameplayCueOnOwner' \
→ EndAbility

------------------------------------------------------------------------

## Root Motion Implementation

Leap Slam uses:

``` cpp
ApplyRootMotionJumpForce
```

Reasons:

-   True arc movement (no teleport)
-   Proper collision handling
-   Network replication support
-   Clean landing event trigger

Arc height scales with distance:

``` cpp
Height = Clamp(Distance * 0.35f, 300.f, 800.f);
```

Duration does not scale with distance, matching Path of Exile behavior.

------------------------------------------------------------------------

## Attack Speed Scaling

Duration formula based on PoE:

Duration = ((1 / WeaponAttackSpeed) + 0.55) / GlobalAttackSpeed

Since no weapon system is implemented:

-   Base weapon speed = 1.0
-   AttackSpeed attribute represents global modifier

Final implementation:

``` cpp
Duration = 1.55f / AttackSpeed;
```

------------------------------------------------------------------------

# 4. Mana Consumption System

Leap Slam consumes Mana using GAS.

### Implementation:

-   Mana cost defined via GameplayEffect
-   `CommitAbility()` ensures Mana is deducted before execution
-   Ability fails if insufficient Mana

Mana changes are handled entirely through GameplayEffects --- no direct
value modification.

------------------------------------------------------------------------

# 5. Area of Effect Damage

AoE damage is applied on landing using:

-   Sphere overlap detection
-   `ApplyGameplayEffectToTarget`

GameplayEffect: `GE_Health_Damage`

-   Duration Policy: Instant
-   Modifier: Health (Additive, negative value)
-   Supports SetByCaller magnitude

No manual health subtraction occurs.

------------------------------------------------------------------------

# 6. Player UI (HUD)

A player HUD was implemented to display:

-   Health Bar
-   Mana Bar

### UI Architecture

-   UI updates are event-driven (no tick bindings)
-   Attribute change delegates update progress bars
-   Health and Mana values replicate correctly in multiplayer context

### Behavior

-   Health bar updates when damage is applied
-   Mana bar decreases when Leap Slam is performed
-   UI reflects attribute changes in real time

This ensures clean separation between gameplay logic and presentation
layer.

------------------------------------------------------------------------

# 7. Enemy Head-Up Health Bar

A floating health bar widget is attached to enemy characters.

### Implementation Details

-   Widget Component attached to enemy
-   Health updates via Attribute change delegate
-   Visibility toggled based on damage state

### Behavior

-   Health bar appears above enemy
-   Updates dynamically when damaged
-   Reflects remaining health percentage

------------------------------------------------------------------------

# 8. Dummy Enemy

A minimal enemy character includes:

-   AbilitySystemComponent
-   AttributeSet
-   Health
-   Damage handling via GAS
-   Head-up health bar widget

No AI system was implemented, per requirements.

------------------------------------------------------------------------

# Design Decisions

### No Direct Attribute Modification

All attribute changes use GameplayEffects for:

-   Consistency
-   Scalability
-   Extensibility

### UI Is Event-Driven

Avoided tick-based bindings for performance and scalability.

### System Expandability

This framework supports:

-   Additional abilities
-   Status effects (stun, slow, burn)
-   Weapon systems
-   Resistances and damage types
-   Multiplayer scaling

------------------------------------------------------------------------

# Conclusion

This implementation demonstrates:

-   Proper and scalable GAS architecture
-   ARPG-authentic Leap Slam behavior
-   Mana-based ability cost system
-   Event-driven UI updates
-   Modular enemy health bar system
-   Clean separation of gameplay and presentation layers

