1. ПІБ, група студента:
   Байдюк Дмитро Петрович, 4 курс, група 346
   Факультет інтелектуальних систем управління
   Кафедра комп'ютерних наук та інформаційних технологій (№ 302)
   Спеціальність 122 «Комп'ютерні науки», ОП «Комп'ютеризація обробки інформації та управління»

2. Тема курсової роботи:
   Розробка реляційної бази даних для каталогу предметів та обліку інвентарю і екіпірування в ігровій системі на базі Unreal Engine 5.

3. Перелік файлів і їх призначення:
   - Пояснювальна_записка_Байдюк_346.docx — пояснювальна записка до курсової роботи (оформлена відповідно до ДСТУ 3008:2015 та ДСТУ 7.1:2006).
   - Презентація_Байдюк_346.pptx — графічний матеріал (презентація для захисту, 10 слайдів).
   - Доповідь_захист.md — текст доповіді для захисту курсової роботи (7–10 хв).
   - readme.txt — інформаційна картка курсової роботи.
   - diagrams/01_use_case.png — UML-діаграма прецедентів (Use Case).
   - diagrams/02_class_diagram.png — UML-діаграма класів (Class Diagram).
   - diagrams/03_sequence_diagram.png — UML-діаграма послідовності (Sequence Diagram).
   - diagrams/04_activity_diagram.png — UML-діаграма активності (Activity Diagram).
   - diagrams/05_er_diagram.png — ER-діаграма реляційної бази даних (10 таблиць, 3НФ).
   - ../Database/schema.sql — DDL/DML-скрипт створення схеми БД SQLite (10 таблиць, 3 індекси, 2 VIEW, 2 TRIGGER, початкові дані).
   - ../Source/Project_Beket_/DataBase/InventoryDatabaseTypes.h — DTO-структури C++/Blueprint (FSavedInventoryItemData, FSaveSlotSummary, FRarityAnalyticsRow).
   - ../Source/Project_Beket_/DataBase/InventoryDatabaseSubsystem.h — оголошення підсистеми UInventoryDatabaseSubsystem.
   - ../Source/Project_Beket_/DataBase/InventoryDatabaseSubsystem.cpp — реалізація транзакційного збереження, завантаження, видалення та аналітики SQLiteCore.
   - ../Saved/InventoryDatabase/InventoryDatabase.db — сформований файл реляційної БД SQLite із результатами тестування.

4. Дата й рік здачі курсової роботи:
   21.12.2026 р.

5. Вихідні дані:
   - Ігровий рушій: Unreal Engine 5.8 (C++20 + Blueprints), проєкт Project_Beket_.
   - СУБД: вбудована реляційна СУБД SQLite 3 (модуль UE5 SQLiteCore), режим журналювання WAL, контроль зовнішніх ключів PRAGMA foreign_keys = ON.
   - Нормальна форма схеми БД: третя нормальна форма (3НФ) зі спеціалізацією сутностей (Class Table Inheritance).
   - Інструменти верифікації: DB Browser for SQLite, Unreal Editor PIE (Play In Editor).

6. Короткий опис по установці й використанню програмної системи:
   6.1. Встановлення та запуск:
        1) Відкрити проєкт Project_Beket_.uproject в Unreal Engine 5.8 (за потреби зібрати C++-модуль у Visual Studio 2022 або JetBrains Rider).
        2) Запустити режим тестування PIE (кнопка Play у редакторі).
        3) При старті GameInstance підсистема UInventoryDatabaseSubsystem автоматично створює каталог Saved/InventoryDatabase/, відкриває файл InventoryDatabase.db, активує PRAGMA foreign_keys = ON і WAL та застосовує скрипт Database/schema.sql.
   6.2. Використання:
        1) Під час гри персонаж може підбирати, переміщувати, використовувати та екіпірувати предмети (Deer Sword, Golden Armor, Helmet, Shield, Cake).
        2) Натискання клавіші збереження (IA_Save) збирає стан інвентарю, динамічні характеристики (StatsMap), екіпірування та координати гравця і атомарно зберігає їх у слот "QuickSave" в рамках SQL-транзакції.
        3) Натискання клавіші завантаження (IA_Load) очищує поточну екіпіровку та інвентар, телепортує персонажа до збережених координат, відновлює екземпляри предметів (UItemInstance) з їхніми характеристиками та автоматично одягає збережене екіпірування.
        4) Для перегляду таблиць, представлень (v_full_inventory, v_slot_rarity_summary) та журналу тригерів (inventory_events_log) достатньо відкрити файл Saved/InventoryDatabase/InventoryDatabase.db у програмі DB Browser for SQLite.
