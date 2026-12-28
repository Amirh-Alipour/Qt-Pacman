# Qt Pacman project history

The repository has no tagged release as of 28 December 2026. These dates identify commits on the main branch in UTC.

## 28 December 2026 · Distance at the boundary

The [worked example](https://github.com/Amirh-Alipour/Qt-Pacman/commit/88ee7bd958e8be05b8f8cf094454be668b611c08) explains a correction made on 26 December. A displacement of six tiles across and eight down gives a squared distance of 100. At that boundary, the strict comparison keeps the fourth opponent in pursuit. This revision added an explanation and left the game code unchanged.

## 26–27 December 2026 · Build, movement and checks

The [implementation change](https://github.com/Amirh-Alipour/Qt-Pacman/commit/502e494944289af74ad4245e60370241ca33b2c3) corrected the Qt build and the squared-distance calculation. The grid now holds a blank tile under the starting player while the scene owns the moving character. The map loader checks tile symbols, dimensions and spawn counts before constructing the scene.

The [build guide](https://github.com/Amirh-Alipour/Qt-Pacman/commit/ed729b625ff97f5ac63a45a5750a7d9534c90522) and [manual turn check](https://github.com/Amirh-Alipour/Qt-Pacman/commit/b6fa3247ee6912006eb8e120a3b7eebe84b6c09b) describe how to reproduce the behavior.

| Check | Coverage |
| --- | --- |
| [Map and resources](tests/check_assets.py) | Compares the Qt resource manifest with the files on disk and checks that every collectible is reachable. |
| [Offscreen C++ test](tests/check.cpp) | Exercises starting positions, scoring and two target choices. |
| [Manual timing check](README.md#checks) | Compares a keypress just before a corner with one just after it. |

## 6 November 2026 · First public snapshot

The [initial source](https://github.com/Amirh-Alipour/Qt-Pacman/tree/bc6f4715e0696467607f7c7df0143cdc50954ae5) includes the Qt project file, map, sprites and game logic. For a build with the later fixes, use [the documented snapshot](https://github.com/Amirh-Alipour/Qt-Pacman/tree/88ee7bd958e8be05b8f8cf094454be668b611c08) and the [Qt 5 build instructions](README.md#build-and-play).
