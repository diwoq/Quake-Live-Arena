# Compilar Quake Zero

[English](#english)

Clona el repositorio con sus submódulos (SDL3, curl, libogg, libvorbis, opus, opusfile y FFmpeg):

```sh
git clone --recursive https://github.com/foressssst/quakezero.git
cd quakezero
```

Si ya lo tienes clonado:

```sh
git submodule update --init --recursive
```

Para ejecutar una compilación local, utiliza el `pak00.pk3` de tu instalación de Quake Live. Si el juego no lo encuentra automáticamente, cópialo a `baseqz` junto al ejecutable.

## Windows

Instala Visual Studio 2026 o Build Tools con la carga de trabajo de desarrollo para escritorio con C++. NASM es opcional y optimiza la carga de imágenes JPEG si se instala en su ubicación predeterminada.

Para los videos del Training Center, instala MSYS2 con `make` y `diffutils`, y compila FFmpeg (añade `-Platform ARM64` si corresponde). Es opcional: sin este paso el juego funciona, pero los videos no están disponibles.

```powershell
powershell -ExecutionPolicy Bypass -File code\tools\Build-FFmpeg.ps1
```

Desde Developer PowerShell de Visual Studio, compila para x64:

```powershell
msbuild misc\msvc\quakezero.sln /p:Configuration=Release /p:Platform=x64 /m
```

Para ARM64, instala el componente MSVC ARM64 y compila primero SDL3:

```powershell
powershell -ExecutionPolicy Bypass -File code\tools\Build-SDL3.ps1
msbuild misc\msvc\quakezero.sln /p:Configuration=Release /p:Platform=ARM64 /m
```

Salida: `build\Release\x64\` o `build\Release\arm64\`.

Las versiones oficiales para Windows se compilan con el siguiente script. En x64, el script aplica el perfil de compilación guardado en `misc\msvc\pgo`.

```powershell
powershell -ExecutionPolicy Bypass -File code\tools\Build-Windows.ps1
```

Para usar el perfil, necesitas la misma versión del compilador con la que se generó y la letra de unidad `Q:` disponible. Si falta alguno de estos requisitos, el script muestra una advertencia y continúa la compilación sin el perfil.

## Linux

Dependencias del entorno de compilación Ubuntu 22.04:

```sh
sudo apt-get install -y build-essential git zip pkg-config cmake ninja-build nasm \
  libogg-dev libvorbis-dev \
  libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev libxi-dev \
  libxss-dev libxtst-dev libxkbcommon-dev libwayland-dev libdecor-0-dev \
  libegl1-mesa-dev libgl1-mesa-dev libgles2-mesa-dev libdrm-dev libgbm-dev \
  libasound2-dev libpulse-dev libpipewire-0.3-dev libdbus-1-dev libudev-dev libibus-1.0-dev
```

Compila FFmpeg para los videos del Training Center:

```sh
sh code/tools/build-ffmpeg.sh code/libs/ffmpeg/linux-x86_64 --enable-pic
```

Compila SDL3 y el juego:

```sh
cmake -S code/SDL3 -B build/SDL3 -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX="$PWD/sdl3-local" -DCMAKE_INSTALL_LIBDIR=lib \
  -DSDL_SHARED=ON -DSDL_STATIC=OFF -DSDL_TEST_LIBRARY=OFF
cmake --build build/SDL3
cmake --install build/SDL3

PKG_CONFIG_PATH="$PWD/sdl3-local/lib/pkgconfig" make release -j"$(nproc)"
cp -L sdl3-local/lib/libSDL3.so.0 build/release-linux-x86_64/
```

Para ARM64, sustituye `linux-x86_64` por `linux-arm64` en la ruta de FFmpeg y en la ruta de salida del comando `cp`.

Salida: `build/release-linux-x86_64/` o `build/release-linux-arm64/`.

## macOS

Instala las herramientas de línea de comandos de Xcode y [Homebrew](https://brew.sh/). Compila FFmpeg para los videos del Training Center:

```sh
sh code/tools/build-ffmpeg.sh code/libs/ffmpeg/darwin-arm64 --extra-cflags=-mmacosx-version-min=11.0 --extra-ldflags=-mmacosx-version-min=11.0
```

Para Apple Silicon:

```sh
brew install cmake pkgconf libogg libvorbis

cmake -S code/SDL3 -B build/SDL3 -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0 \
  -DCMAKE_INSTALL_PREFIX="$PWD/sdl3-local" \
  -DSDL_SHARED=ON -DSDL_STATIC=OFF -DSDL_TEST_LIBRARY=OFF
cmake --build build/SDL3 -j"$(sysctl -n hw.logicalcpu)"
cmake --install build/SDL3

PKG_CONFIG_PATH="$PWD/sdl3-local/lib/pkgconfig" make release USE_LOCAL_HEADERS=0 ARCH=arm64 -j"$(sysctl -n hw.logicalcpu)"
```

Para Mac Intel, sustituye `arm64` por `x86_64` en los comandos y añade `MACOSX_VERSION_MIN=11.0` a `make`.

Salida: `build/release-darwin-arm64/` o `build/release-darwin-x86_64/`.

Los workflows [build.yml](.github/workflows/build.yml) y [macos-intel.yml](.github/workflows/macos-intel.yml) incluyen el empaquetado por plataforma y de la aplicación de macOS con MoltenVK.

## Estructura del repositorio

| Ruta | Contenido |
| --- | --- |
| `code/client`, `code/server`, `code/qcommon` | Motor |
| `code/cgame`, `code/game`, `code/ui` | Módulos del juego |
| `code/ragdoll`, `code/box3d` | Física de los cuerpos |
| `code/renderergl1`, `code/renderergl2`, `code/renderervk` | Renderers |
| `content/pak01` | Recursos de Quake Zero incluidos en `pak01.pk3` |
| `misc/msvc` | Solución de Visual Studio |
| `.github/workflows` | Compilación y publicación de versiones |

El launcher se mantiene en [quakezero-launcher](https://github.com/foressssst/quakezero-launcher) y se distribuye con las versiones oficiales de Quake Zero.

## English

<details>
<summary>Building guide in English</summary>

Clone the repository with its submodules (SDL3, curl, libogg, libvorbis, opus, opusfile and FFmpeg):

```sh
git clone --recursive https://github.com/foressssst/quakezero.git
cd quakezero
```

For an existing checkout:

```sh
git submodule update --init --recursive
```

To run a local build, use `pak00.pk3` from your own Quake Live installation. If it is not found automatically, copy it to `baseqz` next to the executable.

### Windows

Install Visual Studio 2026 or Build Tools with the Desktop development with C++ workload. NASM is optional and optimizes JPEG loading when installed in its default location.

For Training Center videos, install MSYS2 with `make` and `diffutils`, then build FFmpeg (add `-Platform ARM64` for ARM64 builds). This step is optional; without it, the game runs but Training Center videos are unavailable.

```powershell
powershell -ExecutionPolicy Bypass -File code\tools\Build-FFmpeg.ps1
```

From Visual Studio Developer PowerShell, build for x64:

```powershell
msbuild misc\msvc\quakezero.sln /p:Configuration=Release /p:Platform=x64 /m
```

For ARM64, install the MSVC ARM64 component and build SDL3 first:

```powershell
powershell -ExecutionPolicy Bypass -File code\tools\Build-SDL3.ps1
msbuild misc\msvc\quakezero.sln /p:Configuration=Release /p:Platform=ARM64 /m
```

Output: `build\Release\x64\` or `build\Release\arm64\`.

We use the following script for official Windows builds. On x64, it applies the compiler profile stored in `misc\msvc\pgo`.

```powershell
powershell -ExecutionPolicy Bypass -File code\tools\Build-Windows.ps1
```

The profile requires the same compiler version used to generate it and an available `Q:` drive letter. If either requirement is missing, the script prints a warning and continues the build without the profile.

### Linux

Dependencies used by the Ubuntu 22.04 build environment:

```sh
sudo apt-get install -y build-essential git zip pkg-config cmake ninja-build nasm \
  libogg-dev libvorbis-dev \
  libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev libxi-dev \
  libxss-dev libxtst-dev libxkbcommon-dev libwayland-dev libdecor-0-dev \
  libegl1-mesa-dev libgl1-mesa-dev libgles2-mesa-dev libdrm-dev libgbm-dev \
  libasound2-dev libpulse-dev libpipewire-0.3-dev libdbus-1-dev libudev-dev libibus-1.0-dev
```

Build FFmpeg for Training Center playback:

```sh
sh code/tools/build-ffmpeg.sh code/libs/ffmpeg/linux-x86_64 --enable-pic
```

Build SDL3 and the game:

```sh
cmake -S code/SDL3 -B build/SDL3 -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX="$PWD/sdl3-local" -DCMAKE_INSTALL_LIBDIR=lib \
  -DSDL_SHARED=ON -DSDL_STATIC=OFF -DSDL_TEST_LIBRARY=OFF
cmake --build build/SDL3
cmake --install build/SDL3

PKG_CONFIG_PATH="$PWD/sdl3-local/lib/pkgconfig" make release -j"$(nproc)"
cp -L sdl3-local/lib/libSDL3.so.0 build/release-linux-x86_64/
```

For ARM64, replace `linux-x86_64` with `linux-arm64` in the FFmpeg path and the output path used by `cp`.

Output: `build/release-linux-x86_64/` or `build/release-linux-arm64/`.

### macOS

Install the Xcode command line tools and [Homebrew](https://brew.sh/). Build FFmpeg for Training Center playback:

```sh
sh code/tools/build-ffmpeg.sh code/libs/ffmpeg/darwin-arm64 --extra-cflags=-mmacosx-version-min=11.0 --extra-ldflags=-mmacosx-version-min=11.0
```

For Apple Silicon:

```sh
brew install cmake pkgconf libogg libvorbis

cmake -S code/SDL3 -B build/SDL3 -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0 \
  -DCMAKE_INSTALL_PREFIX="$PWD/sdl3-local" \
  -DSDL_SHARED=ON -DSDL_STATIC=OFF -DSDL_TEST_LIBRARY=OFF
cmake --build build/SDL3 -j"$(sysctl -n hw.logicalcpu)"
cmake --install build/SDL3

PKG_CONFIG_PATH="$PWD/sdl3-local/lib/pkgconfig" make release USE_LOCAL_HEADERS=0 ARCH=arm64 -j"$(sysctl -n hw.logicalcpu)"
```

For Intel Macs, replace `arm64` with `x86_64` in the commands and add `MACOSX_VERSION_MIN=11.0` to `make`.

Output: `build/release-darwin-arm64/` or `build/release-darwin-x86_64/`.

The [build workflow](.github/workflows/build.yml) and [Intel macOS workflow](.github/workflows/macos-intel.yml) include platform packaging and the macOS app bundle with MoltenVK.

### Repository layout

| Path | Contents |
| --- | --- |
| `code/client`, `code/server`, `code/qcommon` | Engine |
| `code/cgame`, `code/game`, `code/ui` | Game modules |
| `code/ragdoll`, `code/box3d` | Ragdoll physics |
| `code/renderergl1`, `code/renderergl2`, `code/renderervk` | Renderers |
| `content/pak01` | Quake Zero assets, packed into `pak01.pk3` |
| `misc/msvc` | Visual Studio solution |
| `.github/workflows` | Build and release workflows |

The launcher is maintained in [quakezero-launcher](https://github.com/foressssst/quakezero-launcher) and ships with official releases of Quake Zero.

</details>
