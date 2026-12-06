# GASGame

Learning project for Unreal Engine 5.6 — a third-person action game built around the
Gameplay Ability System (GAS): the player (Paragon Boris) fights melee and ranged
minions with a combo attack, an area slam with knockback and a third ability, while the
enemies search for the player, chase and attack on their own. Built to practice C++ in
UE: GAS (Ability System Component, Attribute Sets, Gameplay Abilities, Gameplay
Effects, Gameplay Events, Gameplay Cues, native Gameplay Tags, ability tasks), Enhanced
Input, AI movement with `UAITask_MoveTo`, anim notifies, projectiles, replication and
attribute-driven UMG widgets.

Started from a blank C++ project (`Source/GASGame/`), with Blueprint wrappers,
abilities, effects, animations, input assets and the level in `Content/GASGame/`.
Character models — Paragon Boris and Paragon Minions (not included in the repository,
see [Third-party assets](#third-party-assets-not-included-in-the-repository)).

## Custom code

The module root is added to `PublicIncludePaths`, so includes are written relative to
`Source/GASGame/` (e.g. `#include "Characters/GAS_BaseCharacter.h"`).

### Characters

`Characters/GAS_BaseCharacter.h/.cpp` — the abstract base `ACharacter` for the player
and the enemies, implements `IAbilitySystemInterface`:

- `StartupAbilities` — granted on spawn by `GiveStartupAbilities()`
- `InitializeAttributesEffect` / `ResetAttributesEffect` — Gameplay Effects that set
  the starting attributes and restore them on respawn (`ResetAttributes()`)
- `OnASCInitialized` — a delegate fired once the ASC is ready (used by the widgets)
- `OnHealthChanged()` → `HandleDeath()` when Health drops to zero; replicated `bAlive`
  with `IsAlive()`/`SetAlive()`, `HandleRespawn()`
- `RotateToTarget(AActor*)` — `BlueprintImplementableEvent` used by the AI before an
  attack; `SearchRange` — how far the AI looks for the player

`Characters/GAS_PlayerCharacter.h/.cpp` — the player (`AGAS_BaseCharacter`):
`CameraBoom` + `FollowCamera` third-person camera, movement settings, `Player` actor
tag. The ASC and Attribute Set live on the Player State; they're initialized in
`PossessedBy()` (server) and `OnRep_PlayerState()` (client).

`Characters/GAS_EnemyCharacter.h/.cpp` — an enemy (`AGAS_BaseCharacter`) with its own
ASC (`Minimal` replication) and Attribute Set, initialized in `BeginPlay()`:

- AI settings: `AcceptanceRadius`, `MinAttackDelay`/`MaxAttackDelay`;
  `GetTimelineLength()` (`BlueprintImplementableEvent`) — how long to wait before
  attacking
- `StopMovementUntilLanded()` — stops the AI while the enemy is knocked into the air
  (replicated `bIsBeingLaunched`); on landing sends `Events.Enemy.EndAttack` so the AI
  resumes searching
- `HandleDeath()` stops the AI movement

### Player

`Player/GAS_PlayerState.h/.cpp` — holds the player's `UGAS_AbilitySystemComponent`
(`Mixed` replication) and `UGAS_AttributeSet`, so they survive pawn respawns.

`Player/GAS_PlayerController.h/.cpp` — Enhanced Input: adds `InputMappingContexts`,
binds jump/move/look and the three ability actions; abilities are activated by tag
(`GASAbilities.Primary/Secondary/Tertiary`) via `TryActivateAbilitiesByTag`. All input
is ignored while the character is dead.

### Ability System

`AbilitySystem/GAS_AbilitySystemComponent.h/.cpp` — the project's ASC:

- abilities tagged `GASAbilities.ActivateOnGiven` are activated as soon as they're
  granted (`OnGiveAbility`, and on clients in `OnRep_ActivateAbilities`)
- `SetAbilityLevel()` / `AddToAbilityLevel()` — change an ability's level (server only)

`AbilitySystem/GAS_AttributeSet.h/.cpp` — replicated `Health`, `MaxHealth`, `Mana`,
`MaxMana`; `PostGameplayEffectExecute()` sends `Events.KillScored` to the instigator
when the target's Health reaches zero; `bAttributesInitialized` +
`OnAttributesInitialized` let the UI wait for the first values.

`AbilitySystem/Abilities/GAS_GameplayAbility.h/.cpp` — the base ability class with a
`bDrawDebugs` flag (prints the ability name on activation).

`AbilitySystem/Abilities/Player/GAS_Primary.h/.cpp` — base for the player's melee
attack: hit box settings (`HitBoxRadius`, `HitBoxForwardOffset`,
`HitBoxElevationOffset`) and `SendHitReactEventToActors()`.

`AbilitySystem/Abilities/Enemy/GAS_SearchForTarget.h/.cpp` — the enemy AI loop as a
server-only ability (activated on grant): wait a random delay → find the closest live
actor tagged `Player` within `SearchRange` → move to it with `UAITask_MoveTo` → rotate,
wait `GetTimelineLength()` → activate the ability tagged `GASAbilities.Enemy.Attack`;
restarts on `Events.Enemy.EndAttack` (unless the enemy is airborne).

`AbilitySystem/Abilities/Enemy/GAS_HitReact.h/.cpp` — base for enemy hit reactions:
`CacheHitDirection()` stores the avatar's forward vector and the direction to the
attacker for choosing the montage section.

`AbilitySystem/AbilityTasks/GAS_WaitGameplayEvent.h/.cpp` — a
`UAbilityAsync_WaitGameplayEvent` subclass that can be created and started from C++
(`WaitGameplayEventToActorProxy()` + `StartActivation()`).

### Other

`GameplayTags/GASTags.h/.cpp` — native Gameplay Tags (`GASTags::...`): `None`,
`SetByCaller.Projectile`, `GASAbilities.*` (Primary, Secondary, Tertiary,
ActivateOnGiven, Enemy.Attack), `Events.*` (KillScored, Player.HitReact/Death,
Enemy.HitReact/EndAttack/MeleeTraceHit). Tags created in the editor are in
`Config/DefaultGameplayTags.ini`.

`Utils/GAS_BlueprintLibrary.h/.cpp` — static helpers for C++ and Blueprints:

- `GetHitDirection()` / `GetHitDirectionName()` — `EHitDirection` (Left, Right,
  Forward, Back) from a dot/cross product, and the matching montage section name
- `FindClosestActorWithTag()` — closest live `AGAS_BaseCharacter` with a tag within a
  range
- `SendDamageEventToPlayer()` / `SendDamageEventToPlayers()` — send the HitReact or
  Death event (or `EventTagOverride`) and apply a damage Gameplay Effect with a
  SetByCaller magnitude
- `HitBoxOverlapTest()` — sphere overlap in front of the avatar, returns live
  characters hit (optional debug drawing via `DrawHitBoxDebug()`)
- `ApplyKnockback()` — launches hit characters away from and up from the avatar, with
  force falling off between `InnerRadius` and `OuterRadius`

`GameObjects/GAS_Projectile.h/.cpp` — the ranged enemy's projectile
(`UProjectileMovementComponent`, replicated): on overlap with the player sends a
damage event with `DamageEffect` (SetByCaller `Projectile`), calls
`SpawnImpactEffects()` (`BlueprintImplementableEvent`) and destroys itself.

`Notifies/GAS_MeleeAttack.h/.cpp` — an `AnimNotifyState` for enemy melee attacks:
every tick sweeps a sphere from a mesh socket (`SocketName`, `SphereTraceRadius`) and
sends `Events.Enemy.MeleeTraceHit` with the hit result for each live player hit.

`Tasks/GAS_AttributeChangeTask.h/.cpp` — a Blueprint async action
(`ListenForAttributeChange`) that fires `OnAttributeChanged` with the new and old value.

`UI/GAS_WidgetComponent.h/.cpp` — a `UWidgetComponent` that waits for the ASC and
attributes to be initialized, then binds every `UGAS_AttributeWidget` in its widget
tree to the attribute pairs in `AttributeMap` (e.g. Health → MaxHealth).

`UI/GAS_AttributeWidget.h/.cpp` — a `UUserWidget` base with `Attribute`/`MaxAttribute`;
calls `BP_OnAttributeChange(Value, MaxValue)` whenever they change.

## Content

Everything project-specific is in `Content/GASGame/`:

- `AbilitySystem/Abilities/` — player abilities (`BP_GA_Primary`, `BP_GA_Secondary`,
  `BP_GA_Tertiary`, `GA_GAS_Death_Child_Player`, `GA_GAS_ListenForKillScored`,
  `GA_GAS_PlayerImpactCues`), enemy abilities (`GA_GAS_SearchForTarget`,
  `GA_GAS_HitReact`, melee/ranged attack, hit react and death variants) and shared
  ones (`GA_GAS_Death`, `GA_GAS_ListenForHealthChange`)
- `AbilitySystem/GameplayEffects/` — attribute init/reset, death, mana pickup, player
  and enemy damage, Secondary cost and cooldown, `CT_PlayerDamage` curve table
- `AbilitySystem/GameplayCues/` — `GC_HitReact`
- `Characters/Player/` — `BP_GAS_PlayerCharacter`, `Boris_AnimBlueprint`, attack,
  ability, hit react, death and level start montages
- `Characters/Enemy/` — `BP_GAS_EnemyBase`, `BP_EnemyMelee`, `BP_EnemyRanged`,
  `ABP_EnemyMelee`, `ABP_EnemyRanged`, attack/hit react/death montages, knock-up and
  landing animations, physics assets
- `Player/` — `BP_GAS_PlayerController`, `BP_GAS_PlayerState`, `BP_EnemyController`
- `GameObjects/` — `BP_GAS_Projectile`, `BP_ManaPickUp`, projectile mesh/material
- `Notifies/` — `AN_MeleeAttack`, `AN_SendEventToActor` (sends a gameplay event from a
  montage)
- `UI/` — `BP_GAS_WidgetComponent`, `WBP_HealthBar`, `WBP_ManaBar`,
  `WBP_PlayerStatsWidget`
- `Input/` — Enhanced Input assets: `IMC_Movement`, `IMC_Abilities`, `IA_Move`,
  `IA_Look`, `IA_Jump`, `IA_Primary`, `IA_Secondary`, `IA_Tertiary`,
  `IA_LevelUpAbility`
- `Game/` — `BP_GameMode`
- `Maps/` — `GASMap` (default map)

## Controls

- Move / look — `IA_Move` / `IA_Look` (bound in `IMC_Movement`)
- Jump — `IA_Jump`
- Abilities — `IA_Primary`, `IA_Secondary`, `IA_Tertiary` (bound in `IMC_Abilities`)
- Level up an ability — `IA_LevelUpAbility` (handled in `BP_GAS_PlayerCharacter`)

## Requirements

- **Unreal Engine 5.6**
- **Visual Studio 2022** with the *Game development with C++* workload (or JetBrains Rider)
- **Git LFS** — `.uasset` / `.umap` files are stored in LFS. Run `git lfs install` once before cloning.

## Third-party assets (not included in the repository)

The characters use free Epic Games assets from **Fab**. They are excluded from the repository because of their size (~6 GB), so you need to add them yourself, otherwise characters will load without meshes and animations.

| Asset pack | Expected folder |
|---|---|
| **Paragon: Boris** | `Content/ParagonBoris` |
| **Paragon: Minions** | `Content/ParagonMinions` |

How to add them:

1. Open [Fab](https://www.fab.com) (or the Epic Games Launcher → Fab Library) and add **Paragon: Boris** and **Paragon: Minions** to your library (both are free).
2. In the Epic Games Launcher choose **Add to Project** for each pack and select this project (`GASGame`) with engine version 5.6.
3. Make sure the packs ended up exactly in `Content/ParagonBoris` and `Content/ParagonMinions` — the project's Blueprints reference assets by these paths. Do not rename or move the folders.

Both folders are listed in `.gitignore`, so they will not be committed by accident.

> **Optional:** the melee enemy mesh (`ParagonMinions/.../White_Camp_Minion/Meshes/Minion_melee`) ships without a Physics Asset. Gameplay hit detection uses the capsule and does not need it, but if you want mesh collision or ragdoll, right-click the mesh → **Create → Physics Asset → Create and Assign**.

## Tech notes

- Engine: UE 5.6 (engine installed at `D:\UE_5.6`)
- Module dependencies: `EnhancedInput`, `GameplayAbilities`, `GameplayTasks`,
  `GameplayTags`, `UMG`, `AIModule`
- Gameplay Cue path: `/Game/GASGame/AbilitySystem/GameplayCues`
  (`GameplayCueNotifyPaths` in `Config/DefaultGame.ini`)
- Default map `GASMap` and game mode `BP_GameMode` are set in `Config/DefaultEngine.ini`
- Git LFS for binary assets (`.uasset`, `.umap`, textures, audio, `.fbx`)
- Generated folders (`Binaries/`, `Intermediate/`, `Saved/`, `DerivedDataCache/`) are
  gitignored

## Building

1. Clone the repository (with Git LFS installed).
2. Add the asset packs as described above.
3. Right-click `GASGame.uproject` → **Generate Visual Studio project files**.
4. Open `GASGame.sln`, select the **Development Editor** configuration and build the `GASGame` project.
5. Open `GASGame.uproject`. The default map is `Content/GASGame/Maps/GASMap`.
