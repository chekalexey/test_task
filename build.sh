#!/bin/bash
echo "🔨 Компилирую сервер..."
g++ -o echo_server echo.cpp -std=c++11
echo "✅ Сервер скомпилирован!"
echo "🚀 Запускаю сервер на порту 8080..."
echo "📡 Тестируйте: curl http://localhost:8080/"
echo "🛑 Для остановки: Ctrl+C"
./echo_server