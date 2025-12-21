### Тестовое задание

## Предварительные требования
Перед началом убедитесь, что у вас установлено:
- **Git** (для клонирования репозитория)
- **Docker Desktop** (запущен и работает)
- **Visual Studio Code** с расширением [Remote - Containers]

## Инструкция для запуска
- Cкопируйте репозиторий git clone https://github.com/chekalexey/test_task.git
- Перейдите на ветку git checkout "calculations"

# Запуск через docker

- Откройте папку с проектом в vs code
- Нажмите  F1 -> Dev Containers: Reopen in Container
- Скомпилируйте сервер  docker build -t server .
- Запустите сервер docker run -p 8080:8080 server
- Откройте новый терминал
- Запрос: curl -X POST http://localhost:8080   -H "Content-Type: application/json"   -d '{"exp":"2+2"}'

# Калькулятор поддерживает

- Операции +,-,*,/, ^
- Порядок операций, а также его изменение скобками
- Присваивание переменными
- Функции sin, abs, cos, tan, atg
- Константы пи и е