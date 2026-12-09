# Development Roadmap

This roadmap tracks the progression of `Project_Beket_` from its current **UE5.8 Core Prototype** toward the full survival-RPG and procedural world architecture.

---

## Phase 1: Core Systems & Persistence *(Implemented)*

- [x] **Data-Driven Inventory & Equipment**: `UItemDefinition`, `UItemInstance`, composable `UInventoryItemFragment`s, equipment slots, item actions, stacking, hotbar, and rarity tiers.
- [x] **SQLite 3 Relational Database (`SQLiteCore`)**: `UInventoryDatabaseSubsystem` with WAL mode, `PRAGMA foreign_keys = ON`, 10-table 3NF + Class Table Inheritance schema (`Database/schema.sql`), analytics views, and audit triggers.
- [x] **Transactional Save / Load**: Atomic saving and restoring of player transform, inventory slots, dynamic item stats, and equipped gear (`IA_Save` / `IA_Load`).
- [x] **Interaction & Locomotion Prototype**: Component-based interaction system and third-person ALS-style / AnimationWarping locomotion setup.

---

## Phase 2: Combat, Stats & Bestiary *(Planned)*

- [ ] **Health, Stamina & Trauma**: Stamina cost per action, exhaustion states, stamina regeneration tied to rest/hearth, limb-specific damage, and poison/debuffs.
- [ ] **Damage & Armor Model**: Damage type vs. armor multipliers across melee, shields, thrown weapons, and black-powder firearms.
- [ ] **Kharakternyk Abilities**: Mystical skills and consecrated items for countering undead and spirits.
- [ ] **Observation-Driven Bestiary**: Discovering enemy weaknesses through field observation.

---

## Phase 3: Procedural World Generation *(R&D / Planned)*

Planned modular C++ world generator following strict determinism and seam-free chunking principles:

- [ ] **Mesh Core & Noise**: Deterministic 2D grid, Perlin FBM, Voronoi / hybrid terrain blending, and land/water mesh separation.
- [ ] **Deterministic Chunk Streaming**: Global-coordinate generation driven by `World Seed`, independent of chunk load order, with a `Chunk Manager` separating background data generation from `UObject`/Actor updates.
- [ ] **Seamlessness & Normals**: Analytical normals and world-space UVs across chunk boundaries, plus LOD stitching.
- [ ] **Terrain & Biome Features**: Marching Cubes volumetric/cliff support, procedural `InstancedStaticMesh` (ISM) / foliage scattering, and water plane / sea-level modeling.

---

## Phase 4: Settlement, Spirits & Game Loop *(Planned)*

- [ ] **Day/Night Micro-Loop & Boss Macro-Arc**: Expedition vs. homestead upkeep cycle leading to non-linear boss encounters.
- [ ] **Spirit Mechanics**: Threshold/household spirits, *Skarbnyk* item recovery/ransom, and *Zherdyay* territory/offering/banishment behaviors.
- [ ] **Homestead & Settlement**: Buildable structures, cooking with food freshness/tiers, alchemy, and settler management.
