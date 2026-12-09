# Game Design Overview — Project "Beket"

> [!NOTE]
> This document summarizes the **target game design vision** from the project's design bible. The systems described here represent the full design scope; see the root [README](../README.md) and [Technical Architecture](ARCHITECTURE.md) for what is currently implemented in the UE5.8 prototype.

---

## 1. High Concept

**Project "Beket"** (working title) is an open-world **survival horror action-RPG** set in a world steeped in **Slavic mythology**, combining tense resource-scarce combat with **settlement management**.

- **Protagonist**: A young **Kharakternyk** (*характерник*) who has recently transitioned from being a *dzhura* (apprentice) and is beginning to master his teacher's wisdom and mystical abilities.
- **Core Inspirations**:
  - **Prey (2016)**: Resource scarcity, mimic-style paranoia (disguised threats among people or objects), fast two-way Time-to-Kill (TTK), interactive/immersive combat environments, and enemy weaknesses learned through observation.
  - **Deathloop**: Knowledge-driven progression (building a bestiary through observation) rather than relying solely on raw stat scaling.
  - **Medieval Dynasty**: Settlement management integrated with survival, crafting, and NPC interactions.

---

## 2. Core Game Loop

The game loop operates on two nested scales:

### 2.1 Micro-Loop (Day / Night Cycle)
- **Day — Expedition**: Scouting, gathering resources, and preparing for the known weaknesses of a target threat in the wild.
- **Night — Fork**:
  - **On the Road**: Continued encounter risk in hostile territory.
  - **At Home**: Maintaining the homestead—keeping the hearth lit (required to sustain spirit bindings), making offerings, cooking, and resting to restore stamina.

### 2.2 Macro-Arc (Boss Preparation)
- A sequence of micro-loops leading up to a confrontation with a major boss (discovered either through story quests or open-world exploration).
- **Three Outcomes**: Victory, Retreat, or Death.
- **Death Without Dead-End**: Death resets the current macro-arc rather than ending the run, carrying item-loss stakes or recovery via the **Skarbnyk** (*Скарбник*) spirit mechanic depending on the player's preparation.

---

## 3. World Inhabitants & Mythology

The world is populated by six distinct categories of inhabitants, each with unique behaviors and ecological/narrative roles:

1. **Undead (*Нежить*)** — hostile threats that can be deterred or countered with specific consecrated items and tactics.
2. **Spirits (*Духи*)** — nuanced supernatural entities spanning household spirits, nature spirits, and liminal/threshold spirits (such as *Skarbnyk* for item safekeeping/ransom and *Zherdyay* with territorial/offering/banishment mechanics).
3. **Humans (*Люди*)** — settlers, allies, and potential threats.
4. **Gods (*Боги*)** — higher mythological forces.
5. **Humanoids (*Человекоподобные*)**
6. **Animals (*Животные*)**

---

## 4. Planned Gameplay Pillars

- **Combat System**: Melee (one-handed, two-handed, polearms), shields, ranged firearms (pistols, long guns, bombards), and thrown weapons; physical damage types vs. armor multipliers; stamina/exhaustion, limb damage, trauma, and poison.
- **Homestead & Settlement**: Pre-designated building plots with free rotation/positioning in early stages, homestead strength/hearth upkeep, alchemy, cooking with food freshness/quality tiers, and consecrated gear.
- **Knowledge & Observation**: Studying enemies in the field to unlock bestiary entries and exploit tactical weaknesses.
