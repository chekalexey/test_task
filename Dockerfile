FROM gcc:latest
COPY . .
RUN g++ main.cpp -o calculator
CMD ["./calculator"]