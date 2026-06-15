#!/usr/bin/env python3
from __future__ import annotations

from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[2]
BASE_CHARMAP = ROOT / "charmap.txt"
REFERENCE_CHARMAP = ROOT / "cn/reference/Pokemon_GBA_Font_Patch/pokeE/PMRSEFRLG_charmap.txt"
OUTPUT_CHARMAP = ROOT / "cn/charmap.txt"

CHAR_LITERAL_RE = re.compile(r"^'(?:\\.|[^'])+'")

def is_base_protocol_line(line: str) -> bool:
    # 中文版只复用文本协议/控制码；可显示字符由中文参考码表优先决定。
    stripped = line.strip()
    if not stripped or stripped.startswith("@"):
        return True
    if stripped.startswith((r"'\l'", r"'\p'", r"'\n'")):
        return True
    return not stripped.startswith("'")


def parse_base_char_line(line: str) -> tuple[str, str] | None:
    stripped = line.strip()
    if not stripped.startswith("'") or "=" not in stripped:
        return None

    match = CHAR_LITERAL_RE.match(stripped)
    if match is None:
        return None

    literal = match.group(0)
    if literal in {r"'\l'", r"'\p'", r"'\n'"}:
        return None
    return literal, stripped


def parse_reference_line(line: str) -> tuple[str, str] | None:
    line = line.strip()
    if not line or line.startswith("#") or "=" not in line:
        return None

    encoded, char = line.split("=", 1)
    encoded = encoded.strip()
    char = char.strip()
    if not encoded or not char:
        return None

    if len(encoded) % 2 != 0:
        raise ValueError(f"Odd-length encoded value: {line}")

    return encoded, char


def charmap_literal(char: str) -> str | None:
    if char == r"\'":
        return r"'\''"
    if len(char) != 1:
        return None
    if char == "'":
        return r"'\''"
    return f"'{char}'"


def read_reference_lines(text: str) -> tuple[list[str], set[str]]:
    # 参考表中同一个可显示字符只输出一次，避免 preproc 报重复定义。
    lines = []
    literals = set()
    for line in text.splitlines():
        parsed = parse_reference_line(line)
        if parsed is None:
            continue

        _, char = parsed
        literal = charmap_literal(char)
        if literal is None or literal in literals:
            continue

        converted = convert_reference_line(line)
        if converted is not None:
            lines.append(converted)
            literals.add(literal)

    return lines, literals


def read_base_fallback_lines(text: str, reference_literals: set[str]) -> list[str]:
    # 未翻译的上游日文/英文字符串仍需要兜底码表，否则 PoC 阶段会编译失败。
    lines = []
    for line in text.splitlines():
        parsed = parse_base_char_line(line)
        if parsed is None:
            continue

        literal, stripped = parsed
        if literal not in reference_literals:
            lines.append(stripped)
    return lines


def convert_reference_line(line: str) -> str | None:
    parsed = parse_reference_line(line)
    if parsed is None:
        return None

    encoded, char = parsed
    literal = charmap_literal(char)
    if literal is None:
        return None

    bytes_text = " ".join(encoded[i : i + 2] for i in range(0, len(encoded), 2))
    return f"{literal} = {bytes_text}"


def read_base_protocol_lines(text: str) -> list[str]:
    return [line for line in text.splitlines() if is_base_protocol_line(line)]


def main() -> None:
    base_text = BASE_CHARMAP.read_text(encoding="utf-8").rstrip()
    reference_text = REFERENCE_CHARMAP.read_text(encoding="utf-8")
    reference_lines, reference_literals = read_reference_lines(reference_text)

    lines = read_base_protocol_lines(base_text)
    lines.extend(["", "@ Base display fallback for untranslated source strings."])
    lines.extend(read_base_fallback_lines(base_text, reference_literals))
    lines.extend(["", "@ Chinese glyphs from Pokemon_GBA_Font_Patch."])
    lines.extend(reference_lines)

    OUTPUT_CHARMAP.write_text("\n".join(lines) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
