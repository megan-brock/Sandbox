# Sandbox

Sandbox is an Unreal Engine 5.8 prototype for experimenting with character animation, interaction, dialogue, and the Gameplay Ability System.

The goal of this project is to create a demo for having a conversation over a shared meal, with a focus on creating an immersive and interactive gameplay experience.

The project includes a runtime game module, custom gameplay systems, and an editor/runtime plugin for authoring dialogue.

## Project Overview

This project is built with:

- Unreal Engine 5.8
- C++20
- Gameplay Ability System
- Enhanced Input

## Features

### Meal System

- Actor components for food serving and meal participation
- Gameplay Abilities for meal interactions (eating food, calling waiter)
- Three food types (drinks, handhelds, and mains) with different behavior and animations

https://github.com/user-attachments/assets/2937cb7a-d1b9-4e2c-aab5-cafd94eff634

### Interaction System

- The player can directly move either hand to interact with food on the table, or to point to items on the menu to order them

<img width="2560" height="1440" alt="Menu" src="https://github.com/user-attachments/assets/a9a6b6d2-f4d7-4e8f-b3c9-f3a3cc505227" />

<img width="2560" height="1440" alt="TableInteraction" src="https://github.com/user-attachments/assets/5bbbfc5c-f189-4f68-bc6d-acb6460f5c43" />

### Dialogue System

- Custom plugin for creating branching dialogue assets
- World subsystem for managing active conversations
- Actor components for player and NPC participation in conversations

<img width="2560" height="1440" alt="DialogueEditor" src="https://github.com/user-attachments/assets/450168e4-ff3f-45de-a7e0-5f6fe95ce141" />

<img width="2567" height="1447" alt="ScreenShot00000" src="https://github.com/user-attachments/assets/94595ada-017f-49b9-a815-78e9777a46d9" />

## Project Status

This prototype is a work in progress. Systems may change frequently as mechanics are developed and tested, and builds may be unstable.

## Usage

This repository is made public for portfolio use. External contributions and pull requests are not accepted.
