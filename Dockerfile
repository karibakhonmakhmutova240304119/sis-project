FROM ubuntu:24.04

RUN apt-get update && apt-get install -y \
    g++ cmake make pkg-config libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY CMakeLists.txt .
COPY include ./include
COPY src ./src

RUN cmake -S . -B build && cmake --build build

CMD ["./build/sis_app"]
