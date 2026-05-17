# 📒 Телефонная книга — Qt приложение

Десктопное приложение на **C++ / Qt 6** с хранением данных в **SQLite**
через стандартный модуль `Qt::Sql`.

---

## Функциональность

| Операция | Описание |
|----------|----------|
| **Добавить** | Открывает диалог с валидацией обязательных полей |
| **Изменить** | Редактирование выбранного контакта (двойной клик тоже работает) |
| **Удалить** | Удаление с подтверждением |
| **Поиск**  | Живой поиск по имени, телефону, e-mail и адресу |

Поля контакта: **Имя**, **Телефон**, E-mail, Адрес, Заметки.

---

## Структура проекта

```
phonebook/
├── CMakeLists.txt
├── README.md
└── src/
    ├── main.cpp            # точка входа
    ├── mainwindow.h/.cpp   # главное окно (таблица + поиск + кнопки)
    ├── contactdialog.h/.cpp# диалог добавления / редактирования
    ├── database.h/.cpp     # обёртка над QSqlDatabase (SQLite)
```

---

## Сборка

### Требования
- Qt 6.x (модули: `Core`, `Widgets`, `Sql`)
- CMake ≥ 3.16
- Компилятор с поддержкой C++17 (MSVC 2019+, GCC 10+, Clang 12+)

### Шаги

```bash
# 1. Клонировать / разархивировать проект
cd phonebook

# 2. Настроить сборку
cmake -B build -DCMAKE_BUILD_TYPE=Release

# 3. Собрать
cmake --build build --parallel

# 4. Запустить
./build/PhoneBook          # Linux / macOS
build\PhoneBook.exe        # Windows
```

> База данных `phonebook.db` (SQLite) создаётся автоматически
> в рабочем каталоге при первом запуске.

---

## Архитектура

```
main.cpp
  └─ MainWindow           (QMainWindow)
       ├─ Database         одиночный объект, открыт всё время работы
       │    └─ QSqlDatabase(QSQLITE) → phonebook.db
       ├─ QTableWidget     отображение контактов
       ├─ QLineEdit        живой поиск
       └─ ContactDialog    (QDialog) — добавить / редактировать
```

### Таблица БД

```sql
CREATE TABLE contacts (
    id      INTEGER PRIMARY KEY AUTOINCREMENT,
    name    TEXT NOT NULL,
    phone   TEXT NOT NULL,
    email   TEXT,
    address TEXT,
    notes   TEXT
);
```

---

## Ключевые классы Qt, задействованные в проекте

| Класс Qt | Назначение |
|----------|-----------|
| `QSqlDatabase` | Подключение к SQLite |
| `QSqlQuery` | Выполнение SQL-запросов с привязкой параметров (`:name`) |
| `QMainWindow` | Главное окно с тулбаром и статусной строкой |
| `QTableWidget` | Табличное отображение контактов |
| `QDialog` | Модальный диалог добавления / редактирования |
| `QFormLayout` | Форма с парами метка-поле |
| `QDialogButtonBox` | Стандартные кнопки OK / Отмена |
