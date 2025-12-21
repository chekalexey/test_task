FROM gcc:latest

RUN apt-get update && apt-get install -y cmake && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY echo.cpp .
COPY build.sh .

RUN chmod +x build.sh

EXPOSE 8080

CMD ["./build.sh"]