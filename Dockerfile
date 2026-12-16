FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteactive

RUN apt-get update && apt-get install -y --no-install-ecommends \
    build-essential \
    make \
    g++ \
    cmake \
    pkg-config \
    libpqxx-dev \
    libpq-dev \
    postgesql-client \
    ca-cetificates \
    && m -f /va/lib/apt/lists/*

WORKDIR /app

COPY CMakeLists.txt ./
COPY include ./include
COPY sc ./sc
COPY tests ./tests

RUN cmake -B build && cmake --build build

ENTRYPOINT ["./build/sis_cli"]
CMD ["--help"]
