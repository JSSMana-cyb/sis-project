# ---------- build stage ----------
FROM ubuntu:24.04 AS build
RUN apt-get update \
    && apt-get install -y --no-install-recommends g++ cmake make pkg-config libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /src
COPY CMakeLists.txt ./
COPY include/ include/
COPY src/ src/
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DSIS_BUILD_TESTS=OFF \
    && cmake --build build

# ---------- test stage (only built by scripts/test.sh) ----------
FROM build AS test
COPY tests/ tests/
RUN cmake -S . -B build-test -DCMAKE_BUILD_TYPE=Release -DSIS_BUILD_TESTS=ON \
    && cmake --build build-test
CMD ["ctest", "--test-dir", "build-test", "--output-on-failure"]

# ---------- runtime stage (the default image) ----------
FROM ubuntu:24.04
RUN apt-get update \
    && apt-get install -y --no-install-recommends libpqxx-7.8t64 \
    && rm -rf /var/lib/apt/lists/* \
    && useradd --create-home --shell /usr/sbin/nologin sis
COPY --from=build /src/build/sis /usr/local/bin/sis
USER sis
WORKDIR /home/sis
ENV LOG_FILE=/home/sis/sis.log
ENTRYPOINT ["sis"]
CMD ["help"]
