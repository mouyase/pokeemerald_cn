# Docker Toolchain

This project uses Docker as the canonical build environment. Use it for normal builds instead of relying on a host macOS devkitPro install.

## Layout

Docker-related files live under `cn/`:

```text
cn/Dockerfile
cn/Dockerfile.dockerignore
```

Keep the build context at the repository root when building the image:

```sh
docker build -f cn/Dockerfile -t pokeemerald-cn-devkitpro:latest .
```

The final `.` is intentional. It lets Docker see the full repository while `cn/Dockerfile.dockerignore` keeps generated artifacts and local caches out of the context.

## Why Docker

- The macOS devkitPro installer can fail when `pkg.devkitpro.org` or `apt.devkitpro.org` returns HTTP 403 from the current network.
- `devkitpro/devkitarm:latest` already contains devkitARM and avoids depending on a host `/opt/devkitpro` install.
- The matching build needs `pret/agbcc`; this image builds it once into `/opt/agbcc`.
- Repository tools are Linux binaries when built inside the container, avoiding macOS Mach-O executables failing in Docker with `Exec format error`.

## One-time setup

Build the image:

```sh
docker build -f cn/Dockerfile -t pokeemerald-cn-devkitpro:latest .
```

Install `agbcc` into the mounted repository:

```sh
docker run --rm -v "$PWD:/work" -w /opt/agbcc pokeemerald-cn-devkitpro:latest ./install.sh /work
```

This creates `tools/agbcc`, the compiler path expected by the upstream `Makefile`. The directory is ignored by Git.

If any repository tool was built on macOS before, rebuild tools inside Docker:

```sh
docker run --rm -v "$PWD:/work" -w /work pokeemerald-cn-devkitpro:latest make clean-tools tools
```

This matters for tools such as `tools/gbafix/gbafix`, which run during final ELF and GBA fixup.

## Daily build

Build the ROM:

```sh
docker run --rm -v "$PWD:/work" -w /work pokeemerald-cn-devkitpro:latest make -j10
```

Outputs are written under `dist/`:

```text
dist/pokeemerald.gba
dist/pokeemerald.elf
dist/pokeemerald.map
```

The repository root should not receive `pokeemerald.gba`, `pokeemerald.elf`, or `pokeemerald.map`.

Check the built ROM hash when needed:

```sh
shasum -a 1 dist/pokeemerald.gba
```

The unmodified upstream ROM hash is:

```text
f3ae088181bf583e55daf962a92bb46f4f1d07b7
```

## Compare note

Upstream `make compare` uses `rom.sha1`, which still names `pokeemerald.gba` at the repository root. Because this branch writes the ROM to `dist/pokeemerald.gba`, use the direct SHA1 command above for now.

If exact upstream compare support is needed later, update the compare workflow deliberately instead of mixing generated ROMs back into the repository root.

## Troubleshooting

If Docker build fails while updating apt sources, confirm the image is using `cn/Dockerfile`. The Dockerfile disables the base image's devkitPro apt source before `apt-get update` and installs only Debian packages needed by repository tools.

If a tool fails with `Exec format error`, rebuild repository tools inside Docker:

```sh
docker run --rm -v "$PWD:/work" -w /work pokeemerald-cn-devkitpro:latest make clean-tools tools
```

Use `sh -c` for simple toolchain checks inside the image. Avoid `sh -lc` because it can reset `PATH` and make devkitARM tools look missing.

Do not commit generated outputs such as `build/`, `tools/agbcc/`, `tools/*` binaries, or files under `dist/`.
