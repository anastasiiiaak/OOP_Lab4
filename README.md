# ЛР 4 — логирование магазина

Проект на C++17. Открываю `OOP4.xcodeproj`, Cmd+B, Cmd+R. При старте идут 4 демонстрационных сценария, потом консоль `shop>`. `help` — команды, `exit` — выход.

Цены храню в копейках (`int64_t`), ввожу в рублях и перевожу через `llround(rub * 100)`. Количество — `int`, вес — `double` в кг, для ключа кеша доставки перевожу в граммы. Лимит — 5 активных заказов на клиента, склады `main` на 50 позиций и `backup` на 20.

Логирование сделала через интерфейс `ILogger`: `ConsoleLogger`, `FileLogger` (открывает `std::ofstream` в конструкторе и закрывает в деструкторе, копирование запрещено) и `NullLogger`. Форматы — через `ILogFormatter` и паттерн Adapter: `TextFormatter`, `JsonFormatter` (с экранированием), `CsvFormatter` (заменяет `;` и переводы строк). Переключение логгера и формата на лету — через `LoggingProxy` (паттерн Proxy), команды `set_logger` и `set_format`.

Логирую 5 категорий: `USER` (команды), `ORDER` (создание, смена статуса, отмена), `PRICE` (старая и новая цена), `ERROR` (ошибки), `WAREHOUSE` (приём, удаление, перенос, отгрузка). Для `Product`, `Order` и `Warehouse` перегружен `operator<<`, его строковое представление используется в сообщениях логов.

Примеры команд:
```text
set_logger console
set_format text
add product smartphone 500.00 3 0.2
create order "Иван" 1:1 courier discount10
confirm payment 1
set_logger file logs.json
set_format json
set price 1 850.00
set_format csv
show warehouse
