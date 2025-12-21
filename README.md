### Тестовое задание

## Предварительные требования
Перед началом убедитесь, что у вас установлено:
- **Git** (для клонирования репозитория)
- **Docker Desktop** (запущен и работает)
- **Visual Studio Code** с расширением [Remote - Containers]

## Инструкция для запуска
- Cкопируйте репозиторий git clone https://github.com/chekalexey/test_task.git
- Перейдите на ветку git checkout "stateful"

# Запуск через docker

- Откройте папку с проектом в vs code
- Нажмите  F1 -> Dev Containers: Reopen in Container
- Скомпилируйте сервер docker build -t calculator .
- Запустите сервер docker run -p 8080:8080 -d --name calc-server calculator
- Откройте новый терминал
- Скомпилируйте клиент g++ -std=c++11 client.cpp -o calc
- Запрос: ./calc "2+2"

# Калькулятор поддерживает

- Операции +,-,*,/, ^
- Порядок операций, а также его изменение скобками
- Унарный минус
- Присваивание переменным
- Функции sin, abs, cos, tan, atg
- Константы пи и е
- Добавлен метод очистки переменных clear