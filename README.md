# Skip Intro

A mod for Banjo-Kazooie Recompiled that skips intro cutscenes and starts new games directly in Grunty's Lair.

Compatible with ProxyBK's SkipIt mod.

## Features

- Starts new games directly in Grunty's Lair (MM lobby)
- Pre-collects all 6 Spiral Mountain honeycombs (+1 health bar)
- Skips first-time jigsaw puzzle dialogues
- Skips Bottles' note door tutorial
- Skips the first lair entrance cutscene

## Acknowledgments

Thanks to KurkoMods for their mods which served as a reference and sped up development.

## Building

Requires `clang`, `ld.lld`, `zip`, and `RecompModTool` in the project root.

```
git submodule update --init --recursive
make
```

The built mod will be at `build/bk_skip_intro.nrm`.
