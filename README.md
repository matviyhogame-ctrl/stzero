# ZERO POINT — UE5 FPS Starter

Original competitive first-person shooter starter for Unreal Engine 5.4.

## Requirements
- Unreal Engine 5.4
- Visual Studio 2022 with Game development with C++
- Windows 10/11

## Setup
1. Download/clone this repository.
2. Right-click `ZeroPoint.uproject` and generate Visual Studio project files.
3. Build the editor target in Visual Studio.
4. Open the project in Unreal Editor.
5. Create a Blueprint child of `AZeroPointCharacter`, set it as the Default Pawn in a GameMode, and place a PlayerStart.
6. Assign a rigged first-person arms skeletal mesh to the `FirstPersonArms` component.

## Controls
WASD move · Mouse look · Shift sprint · Space jump · Left mouse fire/trace.

## Skins and animation plans
- `Content/Data/skins.json`: 24 glove skin concepts/design briefs.
- `Content/Data/animation_blueprint_plan.json`: 10 animation-state briefs.

These are design data, **not finished 3D models, material textures, audio, or animation clips**. Import original or properly licensed assets and create material instances/animation montages in Unreal Editor.

## Package EXE
In Unreal Editor choose Platforms → Windows → Package Project. GitHub-hosted runners do not include Unreal Engine; the workflow here validates project metadata only and does not produce a game executable.

## Current scope
Starter C++ FPS pawn and hitscan damage hook. No finished map, weapon assets, target health system, multiplayer, matchmaking, anti-cheat, or backend yet. Do not use Standoff 2 proprietary assets.
