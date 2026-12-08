# Add path to link with SDL3 when compiling for windows
SOURCESDIR := src
ASSETSDIR := assets/
DIRS :=
SOURCES :=

ifeq ($(OS),Windows_NT)
    DIRS += @mkdir build\\ & mkdir build\\web\\ & mkdir build\\test\\ & mkdir build\\Linux\\ & mkdir build\\windows\\
    SOURCES := $(shell dir *.cpp /s /b)
else
    DIRS += @mkdir -p ./build/ & mkdir -p ./build/web/ & mkdir -p ./build/test/ & mkdir -p ./build/linux/ & mkdir -p ./build/windows/
    SOURCES := $(shell find $(SOURCESDIR) -name '*.cpp')
endif

build:
	$(DIRS)

test: build ; @em++ -std=c++26 src/main.cpp -o ./build/test/out.html -Wall -Wextra -sUSE_SDL=3 -sUSE_SDL_TTF=3 --embed-file $(ASSETSDIR)

web: build ; @em++ -std=c++26 src/main.cpp -o ./build/web/out.js -Wall -Wextra -sUSE_SDL=3 -sUSE_SDL_TTF=3 -O2 --embed-file $(ASSETSDIR)

linux: build ; @g++ -x c++ -std=c++26 -O2 -Wall -Wextra src/main.cpp -o ./build/linux/out

windows: build ; @clang++ -std=c++26 -O2 -Wall -Wextra src/main.cpp -o ./build/windows/out.exe
