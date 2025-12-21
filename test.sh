#!/bin/bash
echo "Testing echo server..."

echo "1. GET request:"
curl http://localhost:8080

echo -e "\n2. POST request:"
curl -X POST http://localhost:8080 -d "Hello World"

echo -e "\n3. Another test:"
curl -X POST http://localhost:8080 -d "2 + 2 * 3"