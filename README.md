# Third-Person Action Prototype - Unreal Engine 5 (C++)

Technical prototype of a third-person character controller, physics interactions, hitscan combat, shader-driven elements, and complete level design built with **C++** and **Blueprints** in **Unreal Engine 5**.

Developed for the **Graphics Engines** course as part of the **Master's Degree in Video Game Design and Development** at Universitat Oberta de Catalunya (UOC).

## Video Demos
- **Milestone 1 (PAC 1) Showcase:** [Watch on YouTube](https://www.youtube.com/watch?v=phF6DxUIqK8&t=3s)
- **Milestone 2 (PAC 2) Showcase:** [Watch on YouTube](https://youtu.be/UFBHweaRsiY?si=NGVNAXlgcCry3XNS)
- **Milestone 3 (PAC 3) Showcase:** [Watch on YouTube](https://www.youtube.com/watch?v=6O8LTutUC_E)

---

## Controls

| Input | Action |
| :--- | :--- |
| **W / A / S / D** | Move character |
| **Mouse** | Rotate camera (Yaw & Pitch aiming) |
| **Spacebar** | Jump |
| **Left Mouse Button** | Fire weapon (Line Trace / Hitscan) |
| **E** | Interact with world objects (e.g., Doors) |

---

## Key Implementations

### Milestone 3 (PAC 3 — Level Design, World Building & Environment)
- **BSP Blockout (`Level_02_Blocking`):**
  - Greybox level designed strictly with **BSP Geometry Brushes** (`Box`, `Cylinder`, `Linear Stair`) aligned to a modular grid (`Grid Snapping`) using real-world scale (`1uu = 1cm`).
  - Demonstrates **Additive & Subtractive** brushwork (hollow guardhouse with doorway and windows) and vertex/edge manipulation via **Brush Editing** (pitched roof).
  - Structured around clear player flow, verticality, combat cover, flanking walkway, and a distant landmark tower visible from spawn.
- **Environment Art & World Building (`Level_02_Final`):**
  - **Landscape & Multi-Layer Material (`M_Terreno`):** Sculpted surrounding terrain and moat with a custom PBR landscape material combining `LandscapeLayerCoords` and dual `LandscapeLayerBlend` nodes (`Base Color` & `Normal`, `Roughness = 1.0`) for **Weight-Blended** painting (`Grass`, `Rock`, `Soil`) using **Fab / Quixel Megascans** textures.
  - **Modular Architecture & Props:** Full greybox-to-art pass replacing BSP geometry with **InfinityBlade: Grasslands** ruins, stairs, bridge, statues, and landmark tower, complemented by **Fab / Quixel** 3D boulders and dynamic water via the **Water Plugin**.
  - **Foliage System:** Populated perimeter hills and ruin borders with instanced trees, bushes, and ground vegetation using **Foliage Mode**.
- **Atmosphere, Lighting & VFX:**
  - **Dynamic Day/Night Cycle:** Driven in the Level Blueprint by rotating a movable `DirectionalLight` on the `Pitch` axis via `Event Tick` (`Delta Seconds * DaySpeed`), paired with real-time `SkyLight` capture and `ExponentialHeightFog`.
  - **Niagara GPU Rain (`NG_Rain`):** Custom GPU-simulated particle system (`Fountain` emitter, `Fixed` bounds, linear velocity, velocity-aligned non-uniform sprites) dynamically anchored above the player character via Level Blueprint.
  - **Ambient Details:** `WindDirectionalSource` for vegetation movement and an interactive campfire zone combining `P_Fire`, warm `PointLight`, and 3D distance-attenuated audio (`Fire01`).
- **Gameplay Integration:**
  - Full traversal and combat validation with `BP_PlayerCharacter` and static `BP_EnemyActor` targets placed across the combat arena and sanctuary approach.

### Milestone 2 (PAC 2 — Physics, Line Tracing, Interfaces & Materials)
- **Custom Collision & Overlap Volumes:**
  - Configured a dedicated `Projectile` collision channel and preset in Project Settings, updating `AProjectileActor` with rigid-body hit notifications and step-up restrictions.
  - **`APushCharacterActor`:** Overlap trigger (`UBoxComponent`) filtered strictly to `ECC_Pawn` that repels characters backward using `LaunchCharacter`.
- **Interactive Level Elements (`IInteractuable`, `ADoorActor`, `AMovingPlatformActor`):**
  - **`IInteractuable`:** Native Unreal Interface (`BlueprintNativeEvent`) decoupling interaction logic from specific actor classes.
  - **`ADoorActor`:** Implements `IInteractuable` to toggle door position offsets when targeted by the player's interaction line trace (`E` key).
  - **`AMovingPlatformActor`:** Smooth sine-wave interpolation (`FMath::Lerp`) oscillating between start and target offset positions.
- **Line Tracing Weapon & Damage System (`UGunComponent`, `UHealthComponent`, `AEnemyActor`):**
  - **`UGunComponent`:** Modular `UStaticMeshComponent` attached to the player that performs instant hitscan firing (`LineTraceSingleByChannel` on `ECC_Visibility`), combining muzzle location with the player controller's vertical `Pitch` rotation.
  - **`UHealthComponent` & `AEnemyActor`:** Reusable health component attached to static cube enemies that tracks damage and automatically destroys the actor once health drops below zero.
- **Animated Material & Teleportation Portal (`M_Portal`, `APortalActor`):**
  - **`M_Portal`:** Shader-animated material driven by a `FlipBook` spritesheet node, tinted and boosted via `Multiply` into `Base Color` and `Emissive Color` to cast dynamic light with **Lumen**.
  - **`APortalActor`:** Overlap-based teleporter transporting characters to a configurable `TeleportTargetActor` (`TargetPoint`) or local 3D `TeleportOffset`.

### Milestone 1 (PAC 1 — Core Character, Retargeting & Projectiles)
- **Core Framework (`AMyGameModeBase`):** Custom GameMode architecture configured to spawn and possess the custom C++ player character.
- **Third-Person Character (`APlayerCharacter`):**
  - Camera boom (`USpringArmComponent`) and follow camera (`UCameraComponent`) with pawn control rotation.
  - Locomotion and camera look functionality powered by the **Enhanced Input System** (`UInputMappingContext` & `UInputAction`).
- **Animation System (`UMyCharacterAnimInstance`):**
  - **IK Retargeting:** Full skeletal retargeting from the UE5 Mannequin to the *Paragon: Lt. Belica* asset.
  - **Native C++ AnimInstance:** Real-time calculation of planar velocity (`Size2D`), vertical velocity, airborne state (`IsFalling`), and camera pitch angle.
  - **State Machine & 1D Blend Space:** Smooth transitions between Idle, Run, Jump Start, Jump Loop, and Jump End states.
  - **Procedural Spine Aiming:** Dynamic upper-body bone rotation (`Transform (Modify) Bone`) driven by camera pitch.
- **Projectile System (`AProjectileActor`):**
  - Root sphere collision detection (`USphereComponent`), visual mesh, and linear trajectory via `UProjectileMovementComponent`.
  - Dynamic hit event binding (`OnComponentHit`) for automatic destruction upon impact or lifespan expiration.

---

## Tech Stack & Environment
- **Engine:** Unreal Engine 5 (Lumen Global Illumination & Reflections, Water Plugin, Niagara VFX)
- **Language:** C++17 / C++20 & Blueprints
- **IDE:** Visual Studio 2022
- **Assets:** Paragon: Lt. Belica, InfinityBlade: Grasslands, Fab / Quixel Megascans & Starter Content

---

## Getting Started
1. Clone the repository.
2. Right-click `MyProject.uproject` and select **Generate Visual Studio project files**.
3. Open `MyProject.sln` in Visual Studio, set the configuration to **Development Editor / Win64**, and build the solution (`Ctrl + Shift + B`).
4. Double-click `MyProject.uproject` to open the project in Unreal Engine 5 (`Level_02_Final` is set as the default startup map; `Level_02_Blocking` and `Level_01` are available in `Content/Levels`).
