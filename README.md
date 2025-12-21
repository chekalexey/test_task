### Тестовое задание

## Предварительные требования
Перед началом убедитесь, что у вас установлено:
- **Git** (для клонирования репозитория)
- **Docker Desktop** (запущен и работает)
- **Visual Studio Code** с расширением [Remote - Containers]
- **CMake** (версия 3.10 или выше, только для локального запуска без Docker)
- **Visual Studio** для запуска в одном способе 

## Инструкция для запуска
Cкопируйте репозиторий git clone https://github.com/chekalexey/test_task.git

# Запуск через docker

- Откройте папку с проектом в vs code
- Нажмите  F1 -> Dev Containers: Reopen in Container
- Скомпилируйте код g++ ./helloworld.cpp -o hello
- Запустите ./hello

# Запуск через CMake

- Создайте папку build и перейдите в нее
- Откройте консоль и введите cmake ..
- После сбора решения в папке появится test_task.sln
- Откройте его в Visual Studio и запустите.  