FROM gcc:latest
COPY . .
RUN g++ server.cpp -o server
EXPOSE 8080
CMD ["./server"]