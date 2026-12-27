# --- Compilation ---
FROM ubuntu:24.04 AS build

RUN apt-get update \
 && apt-get install -y --no-install-recommends \
      build-essential \
      autoconf \
      automake \
      libtool \
      pkg-config \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY . .

RUN test -x ./configure || autoreconf -fi
RUN ./configure --prefix=/usr/local \
 && make -j"$(nproc)" \
 && make install DESTDIR=/out

# --- Image finale ---
FROM ubuntu:24.04

COPY --from=build /out/usr/local/bin/bumprev /usr/local/bin/bumprev
RUN chmod +x /usr/local/bin/bumprev \
 && bumprev 2>&1 | grep -q "Usage: bumprev"