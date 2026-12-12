# War and Peace

War and Peace is a desktop grand-strategy board game inspired by the Civilization series. Players expand through provinces, manage resources, and direct troops on a generated map. A rules-based computer opponent scores and selects actions.

## Stack

C++17, CMake, libnoise, and Qt 6 Widgets, Multimedia, and Test. The CMake executable target is `NationalWar`.

## Build and run

The Windows build was checked with Qt 6.8.3, MSVC, CMake, and Ninja. The current source has a circular header include that requires a forward declaration on MSVC. An external header supplies it for local builds.

Use an x64 Visual Studio developer PowerShell with CMake and Ninja on the path. Use the location of your own Qt 6 desktop kit with Multimedia installed.

```powershell
$build = Join-Path (Get-Location) 'build-local'
New-Item -ItemType Directory -Path $build -Force | Out-Null
$forward = Join-Path $build 'forward-decl.h'
Set-Content -LiteralPath $forward -Value 'class Game;' -Encoding ascii
$qt = 'C:/Qt/6.8.3/msvc2022_64'
$flags = '/utf-8 /FI"' + $forward + '"'
cmake -S . -B $build -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=$qt" "-DCMAKE_CXX_FLAGS=$flags"
cmake --build $build --parallel
```

The executable is `build-local/NationalWar.exe`. For a rendered local demo, ensure the Qt runtime is on the path and resolve the original absolute resource paths in `game.cpp`, `province.cpp`, `starter.cpp`, and `musicplayer.cpp`. A disposable source copy can use `res/` relative to its working directory.

## Outcome and contribution

The prototype includes a playable map, province and troop state, resource management, unit movement, and a computer opponent. I built the game independently, including the terrain generator, game rules, computer opponent, and Qt interface.

## Portfolio

[Project case study](https://blackduomu.com/projects/war-and-peace/)
