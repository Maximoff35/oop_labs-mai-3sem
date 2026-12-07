# Лабораторная работа №6

Вариант 6. Библиотека-филиал — книги, филиалы и выдачи.

Программа реализует консольную систему управления библиотекой с несколькими филиалами. Данные хранятся в оперативной памяти в контейнерах STL. Основная сущность — экземпляр книги (`BookCopy`), который может быть печатным (`PrintedBook`) или электронным (`ElectronicBook`). Срок выдачи печатной книги составляет 14 дней, электронной — 30 дней.

Поиск по варианту 6 реализован по автору и по филиалу. Добавление новых типов книг и критериев поиска осуществляется через регистрацию фабрик без изменения кода меню и сервисов (для типов книг с общим набором входных параметров).

## Что реализовано

Контракт классов:

| Класс | Назначение | Основные методы |
|---|---|---|
| `BookCopy` | Абстрактный базовый класс книги; ID, название, автор, количество страниц и ссылка на филиал | `id()`, `title()`, `author()`, `pageCount()`, `branch()`, сеттеры, виртуальные `loanPeriodDays()` и `typeName()` |
| `PrintedBook`, `ElectronicBook` | Печатные и электронные книги | Переопределение `loanPeriodDays()` и `typeName()` |
| `Branch` | Филиал библиотеки, владеющий книгами | `addBook()`, `removeBook()`, `findBook()`, `bookCount()` |
| `Loan` | Запись об активной выдаче книги читателю | `id()`, `book()`, `reader()`, `days()`, `setReader()` |
| `LibraryStorage` | Хранение трёх таблиц | Добавление, поиск, удаление и получение списков записей |
| `BookCriterion` | Абстрактный интерфейс критерия отбора | `matches(const BookCopy&) const` |
| `ByAuthor`, `ByBranch` | Отбор книг по автору и ID филиала | `matches()` |
| `LibraryCommands` | Операции изменения данных | CRUD, перемещение книг, выдача и возврат, `deleteByCriterion()` |
| `LibraryQueries` | Операции чтения данных | Поиск по ID, получение списков, `search()`, `count()`, `sumPages()`, `averagePages()`, `topN()` |
| `FactoryRegistry<Result, Args...>` | Шаблонный реестр фабрик на основе `std::function` | `registerFactory()`, `create()`, `names()` |
| `Menu` | Консольный интерфейс | `run()`, подменю филиалов, книг, выдач и статистики |

Особенности реализации:

- В каждой таблице идентификаторы уникальны и положительны. ID книг уникальны во всей библиотеке, а не только внутри одного филиала.
- Поиск по автору выполняется точным сравнением строк с учётом регистра, по филиалу — сравнением ID.
- Одна копия книги может иметь только одну активную выдачу. Срок выдачи определяется виртуальным методом `loanPeriodDays()` при создании `Loan`.
- При возврате книги запись о выдаче удаляется. История завершённых выдач не хранится.
- При удалении книги удаляются связанные выдачи и запись в общем индексе. При удалении филиала каскадно удаляются его книги.
- При перемещении книги между филиалами сохраняется исходный объект; существующие выдачи и общий индекс не изменяются.
- `sumPages()` и `averagePages()` вычисляют сумму и среднее количество страниц по всем существующим книгам. Для пустой библиотеки среднее равно 0.
- `topN()` сортирует книги по убыванию количества страниц, при равенстве — по возрастанию ID.

### Владение и время жизни

В `LibraryStorage` используются три таблицы:

- `std::map<int, std::shared_ptr<Branch>>` — филиалы;
- `std::map<int, std::weak_ptr<BookCopy>>` — общий невладеющий индекс книг;
- `std::map<int, Loan>` — активные выдачи, хранящиеся по значению.

Каждый филиал хранит собственный `std::map<int, std::shared_ptr<BookCopy>>` и является постоянным владельцем принадлежащих ему книг. Обратная связь книги с филиалом хранится в `std::weak_ptr<const Branch>`, ссылка выдачи на книгу — в `std::weak_ptr<const BookCopy>`. Для установки обратной связи `Branch` наследуется от `std::enable_shared_from_this<Branch>`.

Поиск книг и филиалов возвращает слабые указатели. Для чтения объекта вызывается `lock()`. Временные `shared_ptr` могут продлевать время жизни объектов, поэтому при удалении записи командный сервис явно обновляет все связанные таблицы, не полагаясь только на `expired()`.

Критерии поиска создаются через `std::unique_ptr<BookCriterion>`. Ручное выделение и освобождение памяти не используется.

### SOLID и CQRS

Операции изменения данных вынесены в `LibraryCommands`, а операции чтения — в `LibraryQueries`. Оба сервиса работают с одним хранилищем. `LibraryQueries` хранит константную ссылку на `LibraryStorage` и возвращает указатели на константные сущности.

`FactoryRegistry` хранит функции создания объектов в `std::map<std::string, std::function<Result(Args...)>>`. На его основе определены два реестра: `BookRegistry` и `CriterionRegistry`. Конкретные фабрики регистрируются в `main.cpp`, а меню формирует список доступных вариантов через `names()` и создаёт объекты через `create()`.

Новый тип книги с общим набором параметров добавляется отдельным наследником `BookCopy` и регистрацией фабрики. Для нового критерия создаётся наследник `BookCriterion` и регистрируется функция, считывающая необходимые параметры из потока. Методы поиска, подсчёта и удаления работают через абстрактный интерфейс `BookCriterion`.

### Использование STL

- `std::map` — таблицы данных и реестры фабрик;
- `std::vector` — результаты поиска и временные списки идентификаторов;
- `std::transform` — формирование списков филиалов и книг;
- `std::ranges::any_of` — проверка наличия активной выдачи;
- `std::ranges::copy_if`, `std::ranges::count_if` — поиск и подсчёт по критерию;
- `std::accumulate` — суммирование количества страниц;
- `std::erase_if`, `std::ranges::sort` — подготовка и сортировка топ-N;
- `std::views::keys` — получение названий зарегистрированных фабрик;
- `std::views::values` — чтение таблицы выдач без копирования объектов `Loan`.

## Структура проекта

```text
lab6/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── book_copy.hpp
│   ├── book_criterion.hpp
│   ├── branch.hpp
│   ├── by_author.hpp
│   ├── by_branch.hpp
│   ├── electronic_book.hpp
│   ├── factory_registry.hpp
│   ├── factory_registry.tpp
│   ├── input_utils.hpp
│   ├── library_commands.hpp
│   ├── library_queries.hpp
│   ├── library_registries.hpp
│   ├── library_storage.hpp
│   ├── loan.hpp
│   ├── menu.hpp
│   └── printed_book.hpp
├── src/
│   ├── book_copy.cpp
│   ├── branch.cpp
│   ├── by_author.cpp
│   ├── by_branch.cpp
│   ├── electronic_book.cpp
│   ├── input_utils.cpp
│   ├── library_commands.cpp
│   ├── library_queries.cpp
│   ├── library_storage.cpp
│   ├── loan.cpp
│   ├── main.cpp
│   ├── menu.cpp
│   └── printed_book.cpp
└── tests/
    ├── test_book.cpp
    ├── test_branch.cpp
    ├── test_commands.cpp
    ├── test_criteria.cpp
    ├── test_queries.cpp
    └── test_registry.cpp
```

## Сборка

Проект собирается через CMake 3.20+ с использованием стандарта C++20 и флагов `-Wall -Wextra -Wpedantic`. При первой конфигурации CMake загружает Google Test v1.15.2 через FetchContent, поэтому нужен доступ к GitHub.

Из каталога `lab6` в PowerShell:

```powershell
cmake -S . -B build -G Ninja
cmake --build build
```

Отдельные цели сборки — `library_core` (статическая библиотека), `lab6` (консольная программа) и `lab6_tests` (тесты).

## Запуск программы

```powershell
.\build\lab6.exe
```

Главное меню:

```text
=== Library Management System ===
1. Branches
2. Books
3. Loans
4. Search and statistics
0. Exit
Select:
```

В подменю `Branches` доступны добавление, изменение, удаление, поиск и вывод всех филиалов. В `Books` дополнительно предусмотрено перемещение книг между филиалами. В `Loans` доступны выдача, изменение, возврат, поиск и вывод всех активных выдач.

Подменю поиска и статистики:

```text
=== Search and statistics ===
1. Search books
2. Count books by criterion
3. Sum of pages
4. Average page count
5. Top N books
6. Delete books by criterion
0. Back
Select:
```

При добавлении книги тип выбирается из `BookRegistry`, при поиске, подсчёте и удалении критерий выбирается из `CriterionRegistry`. Ввод выполняется построчно, некорректные числа и значения обрабатываются без завершения программы. При запуске библиотека пуста; после завершения программы данные не сохраняются.

## Тесты

Для тестирования используется Google Test (**12 тестов** в шести файлах).

| Файл | Тестов | Что проверяется |
|---|---:|---|
| `test_book.cpp` | 2 | Полиморфизм книг, сроки выдачи, валидация |
| `test_branch.cpp` | 1 | Владение книгами, перемещение, уничтожение объектов |
| `test_commands.cpp` | 4 | CRUD, уникальность ID, выдача и возврат, перемещение, каскадное удаление и удаление по критерию |
| `test_criteria.cpp` | 1 | Отбор по автору и филиалу, некорректные параметры |
| `test_queries.cpp` | 2 | Поиск, подсчёт, сумма, среднее, топ-N и пустая библиотека |
| `test_registry.cpp` | 2 | Регистрация фабрик, создание объектов, расширение меню новым типом книги и критерием, некорректный ввод |

Запуск тестов напрямую:

```powershell
.\build\lab6_tests.exe
```

Или через CTest:

```powershell
ctest --test-dir build --output-on-failure
```

В тесте `ExtendMenuWithoutModification` регистрируются дополнительные классы `AudioBook` и `ByTitle`, после чего через `std::istringstream` проверяется работа существующего меню без изменения его исходного кода.

## Проверка памяти

Для проверки ошибок обращения к памяти и неопределённого поведения используются AddressSanitizer и UndefinedBehaviorSanitizer со сборкой Clang в MSYS2 CLANG64. Флаги передаются при конфигурации отдельных каталогов сборки без изменения `CMakeLists.txt`.

AddressSanitizer:

```bash
cmake -S . -B build-asan -G Ninja \
  -DCMAKE_CXX_COMPILER=clang++ \
  -DCMAKE_BUILD_TYPE=Debug \
  "-DCMAKE_CXX_FLAGS=-fsanitize=address -fno-omit-frame-pointer"
cmake --build build-asan
ctest --test-dir build-asan --output-on-failure
```

UndefinedBehaviorSanitizer:

```bash
cmake -S . -B build-ubsan -G Ninja \
  -DCMAKE_CXX_COMPILER=clang++ \
  -DCMAKE_BUILD_TYPE=Debug \
  "-DCMAKE_CXX_FLAGS=-fsanitize=undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer"
cmake --build build-ubsan
ctest --test-dir build-ubsan --output-on-failure
```

**Результаты проверки:** Clang 22.1.8 (MSYS2 CLANG64).

| Сборка | Тесты | Время |
|---|---|---:|
| ASan | 12 из 12 | 0,22 с |
| UBSan | 12 из 12 | 0,12 с |

Сообщений об ошибках AddressSanitizer и UndefinedBehaviorSanitizer при выполнении тестов нет. Единственное предупреждение при сборке относится к сторонней библиотеке Google Test (`gtest-printers.h`, `-Wcharacter-conversion` при преобразовании `char8_t` в `char32_t`), а не к исходникам лабораторной.

Проверка ASan/UBSan не гарантирует обнаружение всех ошибок. Отдельная проверка утечек памяти через LeakSanitizer не проводилась.
