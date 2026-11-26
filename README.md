# Third-Person Action Prototype - Unreal Engine 5 (C++)

Technical prototype of a third-person character controller, physics interactions, hitscan combat, and shader-driven elements built natively with **C++** and **Blueprints** in **Unreal Engine 5**.

Developed for the **Graphics Engines** course as part of the **Master's Degree in Video Game Design and Development** at Universitat Oberta de Catalunya (UOC).

## 🎥 Video Demos
- **Milestone 1 (PAC 1) Showcase:** [Watch on YouTube](https://www.youtube.com/watch?v=phF6DxUIqK8&t=3s)
- **Milestone 2 (PAC 2) Showcase:** [Watch on YouTube](https://youtu.be/UFBHweaRsiY?si=NGVNAXlgcCry3XNS)

---

## 🎮 Controls

| Input | Action |
| :--- | :--- |
| **W / A / S / D** | Move character |
| **Mouse** | Rotate camera (Yaw & Pitch aiming) |
| **Spacebar** | Jump |
| **Left Mouse Button** | Fire weapon (Line Trace / Hitscan) |
| **E** | Interact with world objects (e.g., Doors) |

---

## ⚙️ Key Implementations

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

## 🛠️ Tech Stack & Environment
- **Engine:** Unreal Engine 5 (Lumen Global Illumination & Reflections enabled)
- **Language:** C++17 / C++20
- **IDE:** Visual Studio 2022
- **Assets:** Paragon: Lt. Belica & Starter Content (Epic Games Marketplace)

---

## 🚀 Getting Started
1. Clone the repository.
2. Right-click `MyProject.uproject` and select **Generate Visual Studio project files**.
3. Open `MyProject.sln` in Visual Studio, set the configuration to **Development Editor / Win64**, and build the solution (`Ctrl + Shift + B`).
4. Double-click `MyProject.uproject` to open the project in Unreal Engine 5 (`Level_01` is set as the default startup map).