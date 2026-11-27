# Meal System — Feature Design Document

**Related Tech Doc:** [Technical Design](./tech.md)  
**Status:** In Progress

## 1. Feature Overview & Goals
* **Summary:** An interactive meal system for an open-world game with quest integration, allowing players to go out for a meal, overhear conversations/quest triggers, have a conversation over a meal during quests.
* **Player Experience Goal:** To improve player immersion in conversations and reduce "skip dialogue" trigger-fingeredness during long expositions by giving the player something to interact with, and to encourage natural acquisition of new quests by giving the player reason to linger in quest hubs.
* **Non-Goals:** Open-world or general RPG mechanics

## 2. User Flow & Controls
**Simplified Order Activity:**

<img width="673" height="995" alt="customer-server-activity-simple" src="https://github.com/user-attachments/assets/31ca5f85-c847-4ace-964d-f28d0afa34a1" />

**Eat Flow:**

<img width="812" height="1311" alt="eat-flow" src="https://github.com/user-attachments/assets/530b948a-8092-4f57-a8db-28e0aecb1c2e" />

**Inputs / Controls:**
* Selection mode:
  * **Hold mouse R button and drag** to manually move hand over interactable items on table
  * Camera follows hand movement
* Free mode:
  * Free camera
  * **F** to interact with interactable item camera is pointing at
  * **L CTRL** to call server over
* Menu mode:
  * **Hold mouse R button and drag** to manually move hand over menu items
  * **Mouse L click** on +/- buttons to adjust item quantities
  * **Enter** to confirm orders and return menu to server 

## 3. Rules, Mechanics & Edge Cases
* **Core Rules:**
  * **Table settings:** Limits for number of placeable food items, by type. Variable, configured per asset (eg. table setting at a restaurant has more space than a picnic setting)
  * **Sharing/stealing:** Whether the player should be restricted to eating food from their setting, or be allowed to take items from a neighbouring setting. Configurable by setting, or by quest
  * **Character effects:** GAS attributes effects how much food/drink can be eaten. Player can order more than they can finish
  * **Payment:** Cost of items ordered should be tallied and presented at the end of the meal

* **System Interactions:**
  * Game systems with higher priority should interrupt meals (eg combat).
  * Player movement should be disabled while eating.
  * Player should be able to engage in nearby conversations using a common dialogue component.

* **Design Edge Cases:**
  * **Table setting is full when player wants to order:** server should ask player to select existing dishes to remove from table, or cancel order taking. Player should not be able to order items that can't be served
  * **Food item fails to be served:** Offer to replace with existing item on table, or bring back to the kitchen for later. Player should not be billed for any item that was ordered but not received
  * **Player leaves during a meal:** Clear table after a timeout, or after player leaves food service area
  * **Player moves to a different table during a meal:** Server asks player if they want to have their food moved to their new table. Move food or clear previous table depending on answer
  * **Player attempts to leave service area without paying:** Dialogue with server to request payment, can be refused (consequences not included in this feature)
  * **Player is forced out of meal before paying (quest, combat, etc):** Player shouldn't be punished
