-- ============================================================================
-- Project_Beket_ — Реляційна база даних ігрового інвентарю та збережень (SQLite)
-- Нормальна форма: 3НФ + спеціалізація сутностей (Class Table Inheritance)
-- ============================================================================

PRAGMA foreign_keys = ON;

-- ----------------------------------------------------------------------------
-- 1. ДОВІДНИК ПРЕДМЕТІВ ТА ЇХ СПЕЦІАЛІЗАЦІЙ (Статичні дані та баланс)
-- ----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS item_categories (
    id           INTEGER PRIMARY KEY AUTOINCREMENT,
    tag_name     TEXT    NOT NULL UNIQUE,   -- напр. 'Item.Categories.Weapon'
    display_name TEXT    NOT NULL
);

CREATE TABLE IF NOT EXISTS items (
    id               INTEGER PRIMARY KEY AUTOINCREMENT,
    class_path       TEXT    NOT NULL UNIQUE, -- шлях до UItemDefinition Blueprint-класу в UE5
    display_name     TEXT    NOT NULL,
    rarity           TEXT    NOT NULL CHECK (rarity IN ('None', 'Common', 'Uncommon', 'Rare', 'Epic', 'Legendary', 'Mythical')),
    category_id      INTEGER NOT NULL,
    can_be_destroyed INTEGER NOT NULL DEFAULT 1 CHECK (can_be_destroyed IN (0, 1)),
    max_stack        INTEGER NOT NULL DEFAULT 1 CHECK (max_stack > 0),
    FOREIGN KEY (category_id) REFERENCES item_categories(id) ON DELETE RESTRICT
);

-- Зв'язок 1:1 (item_id одночасно PK і FK)
CREATE TABLE IF NOT EXISTS weapons (
    item_id        INTEGER PRIMARY KEY,
    base_attack    REAL    NOT NULL CHECK (base_attack >= 0),
    max_durability REAL    NOT NULL CHECK (max_durability > 0),
    slot_tag       TEXT    NOT NULL,          -- напр. 'Equipment.Slot.Body.Hands.RightHand'
    FOREIGN KEY (item_id) REFERENCES items(id) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS armor (
    item_id            INTEGER PRIMARY KEY,
    defense            REAL    NOT NULL CHECK (defense >= 0),
    movement_speed_mod REAL    NOT NULL DEFAULT 0,
    max_durability     REAL    NOT NULL CHECK (max_durability > 0),
    slot_tag           TEXT    NOT NULL,      -- напр. 'Equipment.Slot.Head', 'Equipment.Slot.Body.Torso.Chest'
    FOREIGN KEY (item_id) REFERENCES items(id) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS consumables (
    item_id        INTEGER PRIMARY KEY,
    heal_amount    REAL    NOT NULL DEFAULT 0 CHECK (heal_amount >= 0),
    max_uses       INTEGER NOT NULL DEFAULT 1 CHECK (max_uses > 0),
    consume_on_use INTEGER NOT NULL DEFAULT 1 CHECK (consume_on_use IN (0, 1)),
    FOREIGN KEY (item_id) REFERENCES items(id) ON DELETE CASCADE
);

-- ----------------------------------------------------------------------------
-- 2. ОБЛІК СТАНУ ГРАВЦЯ (Слоти збережень, екземпляри, стати, екіпірування)
-- ----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS save_slots (
    id         INTEGER PRIMARY KEY AUTOINCREMENT,
    slot_name  TEXT    NOT NULL UNIQUE,
    created_at TEXT    NOT NULL DEFAULT (datetime('now')),
    updated_at TEXT    NOT NULL DEFAULT (datetime('now')),
    player_x   REAL    NOT NULL DEFAULT 0,
    player_y   REAL    NOT NULL DEFAULT 0,
    player_z   REAL    NOT NULL DEFAULT 0,
    player_yaw REAL    NOT NULL DEFAULT 0
);

CREATE TABLE IF NOT EXISTS inventory_instances (
    id           INTEGER PRIMARY KEY AUTOINCREMENT,
    save_id      INTEGER NOT NULL,
    item_id      INTEGER NOT NULL,
    slot_index   INTEGER NOT NULL CHECK (slot_index >= 0),
    quantity     INTEGER NOT NULL DEFAULT 1 CHECK (quantity > 0),
    hotbar_index INTEGER NOT NULL DEFAULT -1, -- -1 = не призначено на хотбар
    FOREIGN KEY (save_id) REFERENCES save_slots(id) ON DELETE CASCADE,
    FOREIGN KEY (item_id) REFERENCES items(id)      ON DELETE RESTRICT
);

-- Динамічні стати з UItemInstance::StatsMap (Durability, UsesLeft, Attack тощо)
CREATE TABLE IF NOT EXISTS item_instance_stats (
    instance_id INTEGER NOT NULL,
    stat_tag    TEXT    NOT NULL,
    stat_value  REAL    NOT NULL,
    PRIMARY KEY (instance_id, stat_tag),
    FOREIGN KEY (instance_id) REFERENCES inventory_instances(id) ON DELETE CASCADE
);

-- Одягнене екіпірування з BP_EquipmentManagerComponent
CREATE TABLE IF NOT EXISTS equipped_items (
    save_id            INTEGER NOT NULL,
    equipment_slot_tag TEXT    NOT NULL,      -- напр. 'Equipment.Slot.Head'
    instance_id        INTEGER NOT NULL UNIQUE,
    PRIMARY KEY (save_id, equipment_slot_tag),
    FOREIGN KEY (save_id)     REFERENCES save_slots(id)          ON DELETE CASCADE,
    FOREIGN KEY (instance_id) REFERENCES inventory_instances(id) ON DELETE CASCADE
);

-- Журнал аудиту операцій з інвентарем (заповнюється тригерами)
CREATE TABLE IF NOT EXISTS inventory_events_log (
    id          INTEGER PRIMARY KEY AUTOINCREMENT,
    save_id     INTEGER NOT NULL,
    instance_id INTEGER NOT NULL,
    event_type  TEXT    NOT NULL CHECK (event_type IN ('INSERT', 'DELETE')),
    created_at  TEXT    NOT NULL DEFAULT (datetime('now'))
);

-- ----------------------------------------------------------------------------
-- 3. ІНДЕКСИ ДЛЯ ПРИСКОРЕННЯ ВИБІРОК
-- ----------------------------------------------------------------------------

CREATE INDEX IF NOT EXISTS idx_inv_save_id   ON inventory_instances(save_id);
CREATE INDEX IF NOT EXISTS idx_inv_item_id   ON inventory_instances(item_id);
CREATE INDEX IF NOT EXISTS idx_equip_save_id ON equipped_items(save_id);

-- ----------------------------------------------------------------------------
-- 4. ПРЕДСТАВЛЕННЯ (VIEWS) ДЛЯ АНАЛІТИКИ ТА ДЕМОНСТРАЦІЇ
-- ----------------------------------------------------------------------------

CREATE VIEW IF NOT EXISTS v_full_inventory AS
SELECT
    s.slot_name,
    inv.id              AS instance_id,
    i.display_name      AS item_name,
    c.display_name      AS category,
    i.rarity,
    inv.slot_index,
    inv.quantity,
    inv.hotbar_index,
    eq.equipment_slot_tag AS equipped_in_slot
FROM inventory_instances inv
JOIN save_slots      s  ON inv.save_id = s.id
JOIN items           i  ON inv.item_id = i.id
JOIN item_categories c  ON i.category_id = c.id
LEFT JOIN equipped_items eq ON eq.instance_id = inv.id;

CREATE VIEW IF NOT EXISTS v_slot_rarity_summary AS
SELECT
    s.slot_name,
    i.rarity,
    COUNT(inv.id)     AS stack_count,
    SUM(inv.quantity) AS total_quantity
FROM inventory_instances inv
JOIN save_slots s ON inv.save_id = s.id
JOIN items      i ON inv.item_id = i.id
GROUP BY s.slot_name, i.rarity;

-- ----------------------------------------------------------------------------
-- 5. ТРИГЕРИ (АВТОМАТИЧНЕ ЛОГУВАННЯ ОПЕРАЦІЙ)
-- ----------------------------------------------------------------------------

CREATE TRIGGER IF NOT EXISTS trg_log_inventory_insert
AFTER INSERT ON inventory_instances
BEGIN
    INSERT INTO inventory_events_log (save_id, instance_id, event_type)
    VALUES (NEW.save_id, NEW.id, 'INSERT');
END;

CREATE TRIGGER IF NOT EXISTS trg_log_inventory_delete
AFTER DELETE ON inventory_instances
BEGIN
    INSERT INTO inventory_events_log (save_id, instance_id, event_type)
    VALUES (OLD.save_id, OLD.id, 'DELETE');
END;

-- ----------------------------------------------------------------------------
-- 6. ПОЧАТКОВЕ НАПОВНЕННЯ ДОВІДНИКА РЕАЛЬНИМИ ПРЕДМЕТАМИ З PROJECT_BEKET_
-- ----------------------------------------------------------------------------

INSERT OR IGNORE INTO item_categories (id, tag_name, display_name) VALUES
    (1, 'Item.Categories.Weapon',     'Зброя'),
    (2, 'Item.Categories.Armor',      'Броня'),
    (3, 'Item.Categories.Shields',    'Щити'),
    (4, 'Item.Categories.Consumable', 'Витратні матеріали');

INSERT OR IGNORE INTO items (id, class_path, display_name, rarity, category_id, can_be_destroyed, max_stack) VALUES
    (1, '/Game/InventorySystem/Items/Item_Equipment_DeerSword.Item_Equipment_DeerSword_C',     'Deer Sword',   'Rare',      1, 1, 1),
    (2, '/Game/InventorySystem/Items/Item_Equipment_GoldenArmor.Item_Equipment_GoldenArmor_C', 'Golden Armor', 'Epic',      2, 1, 1),
    (3, '/Game/InventorySystem/Items/Item_Equipment_Helmet.Item_Equipment_Helmet_C',           'Helmet',       'Uncommon',  2, 1, 1),
    (4, '/Game/InventorySystem/Items/Item_Equipmnt_Shield.Item_Equipmnt_Shield_C',             'Shield',       'Common',    3, 1, 1),
    (5, '/Game/InventorySystem/Items/Item_Cake.Item_Cake_C',                                   'Cake',         'Common',    4, 1, 5);

INSERT OR IGNORE INTO weapons (item_id, base_attack, max_durability, slot_tag) VALUES
    (1, 25.0, 100.0, 'Equipment.Slot.Body.Hands.RightHand');

INSERT OR IGNORE INTO armor (item_id, defense, movement_speed_mod, max_durability, slot_tag) VALUES
    (2, 40.0, -20.0, 150.0, 'Equipment.Slot.Body.Torso.Chest'),
    (3, 15.0,   0.0, 100.0, 'Equipment.Slot.Head'),
    (4, 20.0, -10.0, 120.0, 'Equipment.Slot.Body.Hands.LeftHand');

INSERT OR IGNORE INTO consumables (item_id, heal_amount, max_uses, consume_on_use) VALUES
    (5, 30.0, 3, 1);
