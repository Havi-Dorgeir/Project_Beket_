# Technical Architecture (`Project_Beket_`)

This document describes the technical architecture of the **Unreal Engine 5.8** prototype in `Project_Beket_`, covering the currently implemented C++/Blueprint systems and the relational SQLite 3 persistence layer.

---

## 1. Module & Dependency Layout

- **Module**: `Project_Beket_` (`Source/Project_Beket_/Project_Beket_.Build.cs`)
- **Public Dependencies**:
  - `Core`, `CoreUObject`, `Engine`, `InputCore`
  - `GameplayTags` — hierarchical tag-driven classification for item categories, equipment slots, actions, and dynamic stats.
  - `SQLiteCore` — embedded SQLite 3 engine module used by `UInventoryDatabaseSubsystem`.
- **Enabled Plugins** (`Project_Beket_.uproject`):
  - `GameplayStateTree`, `AnimationWarping`, `AnimationLocomotionLibrary`, `ModelingToolsEditorMode`, `ModelContextProtocol`, `AllToolsets`.

---

## 2. Data-Driven Inventory & Equipment System

Located in `Source/Project_Beket_/InventorySystem/`:

### 2.1 Item Definitions & Instances (`Items/`)
- **`UItemDefinition`** (`ItemDefinition.h/.cpp`):
  - `Abstract`, `Const`, `Blueprintable` base class for static item archetypes.
  - Holds display metadata (`ItemName`, `ItemDescription`, `ItemIcon`, `E_itemRarity`), `FGameplayTagContainer TagContainer`, `CanBeDestroyed`, and an `Instanced` array of `UInventoryItemFragment`s.
  - Provides `FindFragmentByClass` for Blueprint/C++ fragment lookup.
- **`UItemInstance`** (`ItemInstance.h/.cpp`):
  - Runtime representation of an item stack/instance in the player's inventory or world.
  - Tracks dynamic per-instance stats (`StatsMap` keyed by `Item.Stat.*` GameplayTags, such as `Item.Stat.Durability` or `Item.Stat.UsesLeft`).

### 2.2 Fragment Pattern (`Fragments/`)
Item capabilities are composed via modular fragments rather than deep inheritance trees:
- `InventoryItemFragment.h` — base fragment class.
- `InventoryFragment_Eqquippable.h` — attaches equipment metadata and target slot tags (`Equipment.Slot.*`).
- `InventoryFragment_IUseble.h/.cpp` — defines consumable/usable item behavior.
- `InventoryFragment_WorldRepresintation.h` — defines world-drop / pickup visual representation.

### 2.3 Equipment & Item Actions (`Equipment/`, `ItemActions/`)
- `EquipmentDefinition.h/.cpp` & `EquipmentInstance.h/.cpp` — manages spawning, attaching, and detaching equipped items to character sockets/slots (`Equipment.Slot.Head`, `Equipment.Slot.Body.Torso.Chest`, `Equipment.Slot.Body.Hands.LeftHand`, `Equipment.Slot.Body.Hands.RightHand`, etc.).
- `ItemActions.h/.cpp` — encapsulates UI/gameplay actions mapped to `Item.Action.*` tags (`Use`, `Equip`, `Unequip`, `Drop`, `Delete`).

### 2.4 GameplayTags Configuration (`Config/DefaultGameplayTags.ini`)
- **Equipment Slots**: `Equipment.Slot.Head`, `Equipment.Slot.Body.Torso.Chest`, `Equipment.Slot.Body.Torso.Back`, `Equipment.Slot.Body.Torso.Shoulders`, `Equipment.Slot.Body.Legs`, `Equipment.Slot.Body.Hands.LeftHand`, `Equipment.Slot.Body.Hands.RightHand`, and forehand sub-slots.
- **Item Categories**: `Item.Categories.Weapon`, `Item.Categories.Armor`, `Item.Categories.Shields`, `Item.Categories.Consumable`.
- **Item Actions**: `Item.Action.Use`, `Item.Action.Equip`, `Item.Action.Unequip`, `Item.Action.Drop`, `Item.Action.Delete`.
- **Item Stats**: `Item.Stat.Attack`, `Item.Stat.Durability`, `Item.Stat.MovementSpeed`, `Item.Stat.UsesLeft`.

---

## 3. Interaction & Locomotion Systems (`Content/`)

- **Interaction System** (`Content/Interaction_System/`): Component-based world interaction supporting multiple interaction modes (instant tap, hold, dynamic prompts, NPC/object interactables).
- **Character & Locomotion** (`Content/AdvancedLocomotionV4/`, `Content/Characters/`, `Content/tranim/`): Third-person locomotion setup utilizing `AnimationWarping` and `AnimationLocomotionLibrary` alongside distance-matched / ALS-style movement concepts.

---

## 4. Relational SQLite 3 Persistence Layer (`Source/Project_Beket_/DataBase/` & `Database/schema.sql`)

### 4.1 `UInventoryDatabaseSubsystem`
- Subclasses `UGameInstanceSubsystem` so the database lifecycle is tied to the running game instance.
- On `Initialize()`:
  - Creates `Saved/InventoryDatabase/` and opens `InventoryDatabase.db`.
  - Enables `PRAGMA foreign_keys = ON` and WAL journaling mode.
  - Executes `Database/schema.sql` idempotently (`CREATE ... IF NOT EXISTS`, `INSERT OR IGNORE`).
- Exposes Blueprint-callable transactional operations:
  - `SaveInventoryToSlot(SlotName, PlayerLocation, PlayerYaw, SavedItems)`
  - `LoadInventoryFromSlot(SlotName, OutPlayerLocation, OutPlayerYaw, OutSavedItems)`
  - `GetAllSaveSlots()` → `TArray<FSaveSlotSummary>`
  - `GetSlotRarityAnalytics(SlotName)` → `TArray<FRarityAnalyticsRow>`
  - `DeleteSaveSlot(SlotName)`

### 4.2 Database Schema (3NF + Class Table Inheritance)
Defined in [`Database/schema.sql`](../Database/schema.sql):

| Group | Tables | Purpose |
| :--- | :--- | :--- |
| **Static Catalog** | `item_categories`, `items` | Master catalog of UE5 `UItemDefinition` class paths, rarity, stack limits, and categories |
| **Class Table Inheritance (1:1)** | `weapons`, `armor`, `consumables` | Type-specific attributes (`base_attack`, `defense`, `movement_speed_mod`, `heal_amount`, `max_durability`, `slot_tag`) |
| **Player Save State** | `save_slots`, `inventory_instances`, `item_instance_stats`, `equipped_items` | Per-slot player transform, inventory grid/hotbar indices, dynamic `StatsMap` values, and equipped gear |
| **Audit & Analytics** | `inventory_events_log` | Populated automatically by `trg_log_inventory_insert` and `trg_log_inventory_delete` |

- **Views**: `v_full_inventory` (human-readable joined inventory + equipped slot) and `v_slot_rarity_summary` (aggregated stack/item counts per rarity).
- **Indexes**: `idx_inv_save_id`, `idx_inv_item_id`, `idx_equip_save_id`.
