# CN Project Notes

- Keep custom Chinese-localization work under `cn/` when possible, so upstream `pret/pokeemerald` syncs stay simple.
- Use `cn/doc/toolchain.md` as the canonical Docker/devkitARM/agbcc setup guide.
- Prefer Docker over a host macOS devkitPro install for builds.
- Build the image with `docker build -f cn/Dockerfile -t pokeemerald-cn-devkitpro:latest .` from the repository root.
- Install `agbcc` into the mounted repo with `docker run --rm -v "$PWD:/work" -w /opt/agbcc pokeemerald-cn-devkitpro:latest ./install.sh /work` when `tools/agbcc` is missing.
- If container builds fail with `Exec format error` for `tools/*`, run `docker run --rm -v "$PWD:/work" -w /work pokeemerald-cn-devkitpro:latest make clean-tools tools`.
- Do not commit generated outputs such as `build/`, `tools/agbcc/`, `tools/*` binaries, `pokeemerald.gba`, `pokeemerald.elf`, or `pokeemerald.map`.
