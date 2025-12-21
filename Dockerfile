FROM gcc:latest

WORKDIR /app
COPY . .

RUN g++ -std=c++11 server.cpp -o server
RUN g++ -std=c++11 client.cpp -o calc

EXPOSE 8080

CMD ["./server"]