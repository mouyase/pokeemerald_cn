FROM devkitpro/devkitarm:latest

ENV PATH=/opt/devkitpro/devkitARM/bin:/opt/devkitpro/tools/bin:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin

RUN mv /etc/apt/sources.list.d/devkitpro.list /etc/apt/sources.list.d/devkitpro.list.disabled \
    && apt-get update \
    && apt-get install -y --no-install-recommends \
        build-essential \
        ca-certificates \
        git \
        libpng-dev \
        make \
        pkg-config \
    && git clone https://github.com/pret/agbcc /opt/agbcc \
    && cd /opt/agbcc \
    && ./build.sh \
    && rm -rf /var/lib/apt/lists/* /opt/agbcc/.git

WORKDIR /work
