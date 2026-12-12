FROM ubuntu:24.04

RUN apt-get update && apt-get install -y --no-install-recommends \
    g++ cmake make pkg-config libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY CMakeLists.txt .
COPY include ./include
COPY src ./src
COPY tests ./tests

RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --target sis \
    && install -m 0755 build/sis /usr/local/bin/sis

# The container stays running; commands are executed inside it with: ./sis <command>
CMD ["sleep", "infinity"]
