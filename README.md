# README

## На русском

### Обзор проекта
Это десктопное приложение для управления продажей авиабилетов, разработанное на C++ с использованием Windows Forms. Программа представляет собой портирование консольного приложения "Касса аэропорта" в графический интерфейс с расширенным функционалом.

### Основные функции
- **Управление тарифами**: Добавление, редактирование и удаление авиационных тарифов с указанием направления, цены и класса обслуживания
- **Продажа билетов**: Оформление билетов для пассажиров с валидацией паспортных данных
- **Финансовые операции**: Расчет общей выручки и стоимости билетов для конкретных пассажиров
- **Работа с данными**:
  - Импорт/экспорт данных через файлы
  - Ручной ввод информации
  - Сортировка и фильтрация данных
- **Визуализация**: Отображение данных в таблицах (DataGridView) с обновлением в реальном времени
- **Проверка данных**: Встроенная валидация вводимой информации для предотвращения ошибок

### Технические особенности
- Минимально два окна с перегруженными конструкторами
- Реализация паттерна Singleton для класса TicketOffice
- Разделение кода: классы данных в отдельных файлах
- Использование стандартных диалоговых окон (OpenFileDialog)
- Компиляция в исполняемый файл

### Классы системы
- **Passenger**: Хранение данных пассажира (ФИО, паспорт)
- **Tariff**: Описание тарифов (направление, цена, класс)
- **Ticket**: Билет, связывающий пассажира и тариф
- **TicketOffice**: Основной класс системы (Singleton)

---

## English Version

### Project Overview
This is a desktop application for managing airline ticket sales, developed in C++ using Windows Forms. The program is a port of the console application "Airport Ticket Office" to a graphical interface with extended functionality.

### Key Features
- **Tariff Management**: Add, edit, and delete aviation tariffs with destination, price, and service class specifications
- **Ticket Sales**: Issue tickets for passengers with passport data validation
- **Financial Operations**: Calculate total revenue and ticket costs for specific passengers
- **Data Management**:
  - Import/export data via files
  - Manual information input
  - Data sorting and filtering
- **Visualization**: Display data in tables (DataGridView) with real-time updates
- **Data Validation**: Built-in input validation to prevent errors

### Technical Features
- Minimum two windows with overloaded constructors
- Singleton pattern implementation for TicketOffice class
- Code separation: data classes in separate files
- Use of standard dialog windows (OpenFileDialog)
- Compilation to executable file

### System Classes
- **Passenger**: Stores passenger data (full name, passport)
- **Tariff**: Describes tariffs (destination, price, class)
- **Ticket**: Ticket linking passenger and tariff
- **TicketOffice**: Main system class (Singleton)