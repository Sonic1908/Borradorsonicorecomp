# Borradorsonicorecomp - Sonic Eraser Native Recompilation

**Status: beta.** Unofficial fan project, not affiliated with or endorsed by Sega.
This repository contains no ROM and no generated game code. Non-commercial use only.

## Requirements

- Windows, Visual Studio (C++), CMake and vcpkg
- Your own ROM: 262144 bytes
  SHA256: `4091D4ADC4AA16BC74E06C10C41DFD0CC91D531FF325E49AAE2A1FBD982C052E`
- [segagenesisrecomp](https://github.com/mstan/segagenesisrecomp), unmodified, at commit `7646160a4348d280d91019330500c10818e42cb5`

## Folder layout

    workspace/
      sonic-eraser/        (this repository)
      segagenesisrecomp/   (engine)
      sonic-eraser.bin     (your ROM)

## Building

1. Inside `workspace`, clone this repository:
   `git clone [<this repository URL>](https://github.com/Sonic1908/Borradorsonicorecomp) sonic-eraser`
2. Clone the engine:
   `git clone https://github.com/mstan/segagenesisrecomp`
3. In the engine folder:
   `git checkout 7646160a4348d280d91019330500c10818e42cb5`
   `git submodule update --init --recursive`
4. Place your ROM at `workspace/sonic-eraser.bin`.
5. In `workspace/sonic-eraser`:
   `cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=<vcpkg>/scripts/buildsystems/vcpkg.cmake`
   `cmake --build build --config Release`

## Running

    SonicEraserRecomp.exe <path to sonic-eraser.bin>

## Game-specific fixes

- `irq_vector_entries.toml`: registers the V-INT handler at `$021D88`, reached only through a RAM trampoline.
- `game.toml`: sets `vbla_stack` and `intr_stack` to `0x00FFFF70`, so the runner no longer reverts the handler's writes to `$FFFF00-$FFFFFF`.

## Credits

Built on segagenesisrecomp by mstan and contributors (PolyForm Noncommercial 1.0.0).

Thanks Metal Overlord of  the boxart.

## Optional start menu (v1.1.0)
Clone https://github.com/RetroPortingToolKit/recomp-ui next to this repository
(folder name `recomp-ui`) at commit `41db92da418e48eebd8d6ff7bcbd83c87a219738` (MIT license).
If it is present, the build includes a start menu (ROM picker, controls). If not, it builds without it.
The release ZIP includes a cover image at assets/img/boxart.tga; replace it with your own if you prefer. The source repository does not include it.
