# 1 Сборка и запуск
```bash
g++ -std=c++20 -Wall -Werror -Wextra -pedantic -fsanitize=address,undefined -g main.cpp -o main
./main
```

# 2 Схема наследования
Два абстрактных класса (лежат в "Inventory.hpp") IInventoryItem и IEnergyConsumer
От ITransport наследуются: IBike, IElectricScooter (множественное наследование от ITransport и IEnergyConsumer), то же и с IElectricBike и IMonowheel (у него ещё переопределён метод IsForNowice)  (все объявлены в "Transport.hpp")
От IInventoryItem наследуются: IHelmet, IDocStation (оба в "Things.hpp"), ITransport - класс для прокатной техники
Ромбовидного наследования нет, потому что IInventoryItem и IEnergyConsumer не имеют общего родителя, поэтому virtual наследование не требуется.

# 3 Перегрузка операторов Inventory.hpp
operator<< - печать позиции баланса (id и имя через виртуальный Describe()).
operator< - сравнение позиций по инвентарному номеру InventoryId() (используется при сортировке в list).
operator== - сравнение двух позиций по InventoryId() (используется в AcceptItem для защиты от дубликатов id).

# 4 Умные указатели ServiceCenter.hpp, Transport.hpp, Registry.hpp
1)std::unique_ptr - единоличное владение новой единицей техники на этапе создания и техосмотра. При отказе техосмотра или ошибке валидации объект уничтожается автоматически
2)std::shared_ptr - хранение принятых позиций в парке fleet_ и спецификация модели ModelSpec на которую ссылаются все единицы одного типа
3)std::weak_ptr - витрина focus_ и история витрины focus_history_. не продлевает время жизни объекта

# 5 Исключения Errors.hpp
FleetError - базовое исключение сервиса.
InspectionError : FleetError - отказ техосмотра (в имени встречается подстрока broken без учёта регистра).
CmdError : FleetError - ошибки команд и аргументов (неизвестная команда/тип, неверные или отсутствующие аргументы, пустой или дублирующийся id, простота вне 1..10, отрицательная энергия, обращение к несуществующему id)
Все throw выполняются в логике ServiceCenter и разборе команд; перехват и вывод централизованно в catch в main

# 6 Шаблоны Registry.hpp, ServiceCenter.hpp
Шаблонный класс Registry<T, Cap> - журнал с Add, Size, operator[], operator<<. Используется для event_log_
Частичная специализация Registry<std::weak_ptr<IInventoryItem>, Cap> - он не добавляет умершие ссылки и безопасно выводит живые объекты через lock(). Используется для focus_history_
Шаблонный метод ServiceCenter::AcceptItem<T> - единая процедура проверки, защиты от дубликатов, перенос владения из unique_ptr в fleet_ и запись в журнал для всех типов инвентаря.

# 7 креативная часть 
Новый класс IMonowheel (Transport.hpp) и команда add monowheel: наследуется от ITransport и IEnergyConsumer, переопределяет IsForNovice() с более строгим порогом (score >= 8 вместо >= 6)
max_energy - полиморфно находит и выводит позицию с максимальным суточным энергопотреблением
info id - выводит карточку позиции вместе с общей спецификацией ModelSpec (категория и максимальная скорость) и энергопотреблением
event_log и focus_history - печать журналов Registry (общего шаблона и специализации).

# 8 Использованиее ИИ
ИИ использовал (Gemini) для:
1) Разбора работы умных указателей и незнакомых мне методов (вроде std::istringstream,dynamic_cast) 
2) проверка граничных случаев и генерация тестов 
3) дебаг 
4) планирование работы в целом 