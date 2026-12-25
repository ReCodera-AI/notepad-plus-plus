<p align="center">
  <img src="docs/assets/covers/cover-neon-chameleon.png" alt="Notepad++ ReCodera-AI Community Edition" width="100%" style="border-radius: 12px; box-shadow: 0 12px 36px rgba(0,0,0,0.18); max-width: 960px;">
</p>

<div align="center">

# Notepad++ ReCodera-AI Community Edition
### Developer Studio · Windows · Arabic and bidirectional editing

[![Release v2026.12.25.03](docs/assets/badges/release.svg)](https://github.com/ReCodera-AI/notepad-plus-plus/releases/tag/v2026.12.25.03)
[![Independent version identifier R-E-I](docs/assets/badges/version.svg)](docs/releases/v2026.12.25.03.md)
[![English](docs/assets/badges/language.svg)](README.md)
[![GPL v3 or later license](docs/assets/badges/license.svg)](LICENSE)

</div>

> **Independent Community Project:** This ReCodera-AI edition is developed and released independently. It is not affiliated with, sponsored by, or endorsed by the original Notepad++ project or its maintainers.

## New in v2026.12.25.03

- Start in light mode on a fresh profile. Switch themes or choose from 96 accent shades in the title bar.
- Set word wrap per document and use redesigned tab controls. The circled exclamation mark opens Help.
- Read the [English notes](docs/releases/v2026.12.25.03.md) or [ملاحظات الإصدار بالعربية](docs/releases/v2026.12.25.03.ar.md) for the full list of fixes.

## Bidirectional Editing

- Improved mixed Arabic and English layout, measurement, caret placement, selections, and backgrounds in left-to-right documents.
- Added a GDI and Uniscribe rendering path for mirrored right-to-left views, keeping English text in natural reading order.
- Added full-line DirectWrite drawing for cohesive bidirectional shaping and wrapping.
- Fixed trailing line background gaps and dark strips.
- Persisted text direction per document and improved caret, hit-testing, selection, and indicator alignment.
- Switched rendering technology automatically when changing document direction and restored the configured renderer when returning to left-to-right mode.

## Downloads And Platforms

- **x64** · [Installer](https://github.com/ReCodera-AI/notepad-plus-plus/releases/download/v2026.12.25.03/Notepad%2B%2B_v2026.12.25.03_Installer_x64.exe) · [Portable EXE](https://github.com/ReCodera-AI/notepad-plus-plus/releases/download/v2026.12.25.03/Notepad%2B%2B_v2026.12.25.03_Portable_x64.exe) · [Standalone](https://github.com/ReCodera-AI/notepad-plus-plus/releases/download/v2026.12.25.03/Notepad%2B%2B_v2026.12.25.03_x64.exe)
- **x86 (32-bit)** · [Installer](https://github.com/ReCodera-AI/notepad-plus-plus/releases/download/v2026.12.25.03/Notepad%2B%2B_v2026.12.25.03_Installer_x86.exe) · [Portable EXE](https://github.com/ReCodera-AI/notepad-plus-plus/releases/download/v2026.12.25.03/Notepad%2B%2B_v2026.12.25.03_Portable_x86.exe) · [Standalone](https://github.com/ReCodera-AI/notepad-plus-plus/releases/download/v2026.12.25.03/Notepad%2B%2B_v2026.12.25.03_x86.exe)
- **ARM64** · [Installer](https://github.com/ReCodera-AI/notepad-plus-plus/releases/download/v2026.12.25.03/Notepad%2B%2B_v2026.12.25.03_Installer_ARM64.exe) · [Portable ZIP](https://github.com/ReCodera-AI/notepad-plus-plus/releases/download/v2026.12.25.03/Notepad%2B%2B_v2026.12.25.03_Portable_ARM64.zip) · [Standalone](https://github.com/ReCodera-AI/notepad-plus-plus/releases/download/v2026.12.25.03/Notepad%2B%2B_v2026.12.25.03_ARM64.exe)

The x64 and x86 single-file apps use temporary settings. Save documents outside the temporary folder. Extract the entire ARM64 archive before launching. Standalone binaries need supporting files.

[Project website](https://recodera-ai.github.io/notepad-plus-plus/) · [All releases](https://github.com/ReCodera-AI/notepad-plus-plus/releases)

The Windows application and file properties display the same independent release identifier as the tag. The Notepad++ plug-in API version remains at its upstream-compatible value. See the [release notes](docs/releases/v2026.12.25.03.md), [build instructions](BUILD.md), and the [Help & FAQ Portal](docs/faq/README.md).

## Help, FAQ & Troubleshooting

For solutions to common issues (such as Markdown syntax highlighting recovery, clean installation guidance, and language configuration), consult the [ReCodera-AI Knowledge Base & FAQ](docs/faq/README.md).

## Attribution And License

Notepad++ remains the work of Don Ho and its original contributors. This community edition is distributed under the [GNU General Public License v3 or later](LICENSE).
