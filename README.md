### Тестовое задание

## Предварительные требования
Перед началом убедитесь, что у вас установлено:
- **Git** (для клонирования репозитория)
- **Docker Desktop** (запущен и работает)
- **Visual Studio Code** с расширением [Remote - Containers]

## Инструкция для запуска
- Cкопируйте репозиторий git clone https://github.com/chekalexey/test_task.git
- Перейдите на ветку git checkout "echo_server"

# Запуск через docker

- Откройте папку с проектом в vs code
- Нажмите  F1 -> Dev Containers: Reopen in Container
- Скомпилируйте код g++ ./echo.cpp -o echo
- Запустите ./echo
- Откройте новый терминал, не закрывая этот
- Введите curl http://localhost:8080/ и выведется запрос
- curl -X POST http://localhost:8080/ -d "Hello Docker!"ost:8080/ Выведет запрос и "Hello Docker!"
