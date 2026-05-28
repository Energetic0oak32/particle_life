# Particle Life

Simulacao simples de particulas em C++ usando [raylib](https://github.com/raysan5/raylib) e [raygui](https://github.com/raysan5/raygui).

## Estrutura esperada

```text
particle_life/
  main.cpp
  ball.cpp
  ball.hpp
  helpers.cpp
  helpers.hpp
  config.cpp
  config.hpp
  external/
    include/
      raygui.h
```

O `raygui.h` pode ficar dentro do projeto, em `external/include/`. A raylib tambem precisa estar instalada no sistema, porque alem do `raylib.h` o projeto precisa linkar com a biblioteca compilada da raylib.

## Baixar raygui

O raygui eh uma biblioteca de header unico. Baixe o arquivo `raygui.h` para `external/include/`.

### Windows PowerShell

```powershell
mkdir external\include
Invoke-WebRequest `
  -Uri "https://raw.githubusercontent.com/raysan5/raygui/master/src/raygui.h" `
  -OutFile "external\include\raygui.h"
```

### Linux

```bash
mkdir -p external/include
curl -L https://raw.githubusercontent.com/raysan5/raygui/master/src/raygui.h \
  -o external/include/raygui.h
```

## Windows com MSYS2/UCRT64

1. Instale o MSYS2: <https://www.msys2.org/>
2. Abra o terminal **UCRT64** do MSYS2.
3. Atualize os pacotes:

```bash
pacman -Syu
```

Se o terminal pedir para fechar, feche, abra o **UCRT64** de novo e rode:

```bash
pacman -Su
```

4. Instale g++ e raylib:

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-raylib
```

5. Dentro da pasta do projeto, compile:

```bash
mkdir -p build
g++ main.cpp ball.cpp helpers.cpp config.cpp \
  -o build/particle_life.exe \
  -Iexternal/include \
  -lraylib -lopengl32 -lgdi32 -lwinmm
```

6. Rode:

```bash
./build/particle_life.exe
```

### Windows PowerShell usando o g++ do MSYS2

Se voce estiver no PowerShell e o MSYS2 estiver instalado em `C:\msys64`, compile assim:

```powershell
mkdir build
& C:\msys64\ucrt64\bin\g++.exe main.cpp ball.cpp helpers.cpp config.cpp `
  -o build\particle_life.exe `
  -Iexternal\include `
  -IC:\msys64\ucrt64\include `
  -LC:\msys64\ucrt64\lib `
  -lraylib -lopengl32 -lgdi32 -lwinmm
```

E rode:

```powershell
.\build\particle_life.exe
```

## Linux

No Linux, o caminho mais consistente e compilar/instalar a raylib a partir do codigo-fonte oficial.

### Ubuntu/Debian

1. Instale as dependencias:

```bash
sudo apt update
sudo apt install build-essential git make pkg-config \
  libasound2-dev libx11-dev libxrandr-dev libxi-dev \
  libgl1-mesa-dev libglu1-mesa-dev xorg-dev
```

2. Baixe e compile a raylib:

```bash
git clone https://github.com/raysan5/raylib.git
cd raylib/src
make PLATFORM=PLATFORM_DESKTOP
sudo make install
```

3. Volte para a pasta deste projeto e compile:

```bash
mkdir -p build
g++ main.cpp ball.cpp helpers.cpp config.cpp \
  -o build/particle_life \
  -Iexternal/include \
  -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
```

4. Rode:

```bash
./build/particle_life
```

## Observacoes

- Nao suba o executavel gerado (`.exe` ou `build/`) para o GitHub. Suba apenas codigo-fonte, `README.md` e arquivos de dependencia pequenos como `external/include/raygui.h`.
- O `RAYGUI_IMPLEMENTATION` deve aparecer em apenas um arquivo `.cpp`. Neste projeto ele ja esta em `main.cpp`.
- Se o compilador reclamar que nao encontrou `raygui.h`, confirme se o arquivo esta em `external/include/raygui.h` e se o comando de compilacao tem `-Iexternal/include`.
- Se o compilador encontrar os headers mas falhar com erros de "undefined reference", o problema provavelmente esta no link da raylib. Confira se `-lraylib` e as bibliotecas do sistema estao no comando.

## Fontes

- raylib: <https://github.com/raysan5/raylib>
- guia oficial da raylib para GNU/Linux: <https://github-wiki-see.page/m/raysan5/raylib/wiki/Working-on-GNU-Linux>
- MSYS2: <https://www.msys2.org/>
- raygui: <https://github.com/raysan5/raygui>
