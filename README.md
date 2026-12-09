# Project_Beket_

An **Unreal Engine 5.8** (C++ & Blueprints) action-RPG prototype featuring a modular **Fragment-based Inventory & Equipment System** backed by an embedded **SQLite 3** relational database (`SQLiteCore`) for transactional save/load persistence, item cataloging, and inventory analytics.

---

## Documentation

- **[Technical Architecture](docs/ARCHITECTURE.md)** — C++ inventory/equipment fragments, `GameplayTags`, interaction/locomotion setup, and the `SQLiteCore` 3NF persistence layer.
- **[Game Design Overview](docs/GAME_DESIGN.md)** — Slavic-mythology survival-horror vision, *Kharakternyk* protagonist, day/night micro-loop, boss macro-arc, spirits, and inspirations (*Prey*, *Deathloop*, *Medieval Dynasty*).
- **[Development Roadmap](docs/ROADMAP.md)** — Current prototype status alongside planned combat, procedural world generation (chunks, Voronoi, Marching Cubes), and settlement systems.
- **[SQLite Schema](Database/schema.sql)** — Full DDL/DML script (10 tables, 3 indexes, 2 views, 2 triggers, seed data).
- **[Coursework Materials](Coursework/)** — UML/ER diagrams and PIE/SQLite verification screenshots.

---

## Project Goals

1. **Modular Item & Equipment Architecture**: Build a scalable, data-driven inventory and equipment system in UE5 using `UItemDefinition`, `UItemInstance`, `UInventoryItemFragment` subclasses, and `GameplayTags`.
2. **Relational Persistence (3NF + Class Table Inheritance)**: Design and integrate a normalized SQLite 3 database schema (`Database/schema.sql`) directly into the UE5 `UGameInstanceSubsystem` lifecycle via `SQLiteCore`, avoiding flat binary/JSON save blobs in favor of queryable, referentially intact relational data.
3. **Transactional Save & Load**: Atomically persist and restore player coordinates, inventory slots, dynamic per-instance stats (e.g., durability, remaining uses), hotbar bindings, and equipped gear.
4. **In-Database Analytics & Auditing**: Provide SQL views (`v_full_inventory`, `v_slot_rarity_summary`) and automatic audit triggers (`inventory_events_log`) for inspecting game state and item distributions.

---

## What Is Currently Implemented

### 1. C++ Inventory & Equipment System (`Source/Project_Beket_/InventorySystem/`)
- **Items (`Items/`)**:
  - `UItemDefinition` (`ItemDefinition.h/.cpp`): Abstract data-asset base class defining item metadata (`ItemName`, `ItemDescription`, `ItemIcon`, `E_itemRarity`, `FGameplayTagContainer`, `CanBeDestroyed`) and an instanced array of `UInventoryItemFragment`s with `FindFragmentByClass`.
  - `UItemInstance` (`ItemInstance.h/.cpp`): Runtime item instance holding dynamic per-instance state and stats.
- **Fragments (`Fragments/`)**:
  - `InventoryItemFragment.h`: Base fragment class for composable item behaviors.
  - `InventoryFragment_Eqquippable.h`: Marks items as equippable and links equipment definitions/slots.
  - `InventoryFragment_IUseble.h/.cpp`: Defines usable/consumable item behavior.
  - `InventoryFragment_WorldRepresintation.h`: World mesh/pickup representation metadata.
- **Equipment (`Equipment/`)**:
  - `EquipmentDefinition.h/.cpp` & `EquipmentInstance.h/.cpp`: Manages equipment slot mapping (`Equipment.Slot.*` GameplayTags) and spawned/attached equipment instances.
- **Item Actions (`ItemActions/`)**:
  - `ItemActions.h/.cpp`: Action definitions mapped to `Item.Action.*` GameplayTags (`Use`, `Equip`, `Unequip`, `Drop`, `Delete`).

### 2. SQLite Database Subsystem (`Source/Project_Beket_/DataBase/`)
- `UInventoryDatabaseSubsystem` (`UGameInstanceSubsystem`):
  - Automatically initializes `Saved/InventoryDatabase/InventoryDatabase.db` on `GameInstance` startup, enables `PRAGMA foreign_keys = ON` and WAL journaling, and applies `Database/schema.sql`.
  - Exposes Blueprint-callable APIs:
    - `SaveInventoryToSlot` — atomically saves player transform (`Location`, `Yaw`), inventory instances, dynamic stats, and equipped items inside a SQL transaction.
    - `LoadInventoryFromSlot` — restores player position, `UItemInstance` objects, stats, and equipped gear from a given slot.
    - `GetAllSaveSlots` — returns `TArray<FSaveSlotSummary>`.
    - `GetSlotRarityAnalytics` — queries `v_slot_rarity_summary` and returns `TArray<FRarityAnalyticsRow>`.
    - `DeleteSaveSlot` — cascades deletion across related save tables.
- `InventoryDatabaseTypes.h/.cpp`: Blueprint-exposed DTO structs (`FSavedInventoryItemData`, `FSaveSlotSummary`, `FRarityAnalyticsRow`).

### 3. Relational Database Schema (`Database/schema.sql`)
- **10 Normalized Tables (3NF + Class Table Inheritance)**:
  - Catalog & specializations: `item_categories`, `items`, `weapons`, `armor`, `consumables`
  - Player state: `save_slots`, `inventory_instances`, `item_instance_stats`, `equipped_items`, `inventory_events_log`
- **3 Indexes**: `idx_inv_save_id`, `idx_inv_item_id`, `idx_equip_save_id`
- **2 Views**: `v_full_inventory`, `v_slot_rarity_summary`
- **2 Triggers**: `trg_log_inventory_insert`, `trg_log_inventory_delete`
- **Seed Data**: Pre-populated categories and sample items (*Deer Sword*, *Golden Armor*, *Helmet*, *Shield*, *Cake*).

### 4. UE5 Content, GameplayTags & Coursework Documentation
- **GameplayTags (`Config/DefaultGameplayTags.ini`)**: Configured tags for `Equipment.Slot.*`, `Item.Action.*`, `Item.Categories.*`, and `Item.Stat.*`.
- **Content (`Content/`)**: Blueprints, UI/HUD widgets, input actions (`IA_Save`, `IA_Load`), character/locomotion setup, and item/armor/weapon assets. *(Note: large third-party sample packs such as `Content/ProjectMegaSample/` are excluded via `.gitignore`.)*
- **Documentation & Diagrams (`Coursework/`)**: UML diagrams (`Coursework/diagrams/` — Use Case, Class, Sequence, Activity, ER) and PIE/DB verification screenshots (`Coursework/screenshots/`).

---

## Tech Stack

- **Engine**: Unreal Engine 5.8 (`C++20` + Blueprints)
- **UE5 Modules**: `Core`, `CoreUObject`, `Engine`, `InputCore`, `GameplayTags`, `SQLiteCore`
- **Enabled Plugins**: `ModelingToolsEditorMode`, `GameplayStateTree`, `AnimationWarping`, `AnimationLocomotionLibrary`, `ModelContextProtocol`, `AllToolsets`
- **Database**: Embedded SQLite 3 (WAL mode, `PRAGMA foreign_keys = ON`)

---

## Getting Started

1. **Clone the repository**:
   ```bash
   git clone https://github.com/Havi-Dorgeir/Project_Beket_.git
   ```
2. **Generate project files & build**:
   - Right-click `Project_Beket_.uproject` → *Generate Visual Studio project files* (or open directly in JetBrains Rider / Visual Studio 2022).
   - Build the `Project_Beket_` target.
3. **Run in Unreal Editor**:
   - Open `Project_Beket_.uproject` in **Unreal Engine 5.8** and press **Play (PIE)**.
   - On startup, `UInventoryDatabaseSubsystem` creates `Saved/InventoryDatabase/InventoryDatabase.db` and applies `Database/schema.sql`.
   - Use the in-game save/load input actions (`IA_Save` / `IA_Load`) to test persistence, and inspect `Saved/InventoryDatabase/InventoryDatabase.db` with **DB Browser for SQLite**.
