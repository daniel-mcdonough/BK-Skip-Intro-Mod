# Skip Intro

A mod for Banjo-Kazooie Recompiled that skips intro cutscenes and starts new games directly in Grunty's Lair.

## Features

- Skips all new game intro cutscenes
- Starts new games in Grunty's Lair (MM lobby) instead of Spiral Mountain
- Automatically unlocks all Spiral Mountain abilities
- Pre-collects all 6 Spiral Mountain honeycombs (+1 health bar)
- Skips the first lair entrance cutscene
- Skips first-time jigsaw puzzle dialogues

## Acknowledgments

Thanks to KurkoMods for their mods which served as a reference and sped up development.

## Building

Requires `clang`, `ld.lld`, `zip`, and `RecompModTool` in the project root.

```
git submodule update --init --recursive
make
```

The built mod will be at `build/bk_skip_intro.nrm`.
