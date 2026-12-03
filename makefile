# Add path to link with SDL3 when compiling for windows

SOURCESDOR := src
DIRS :=
SOURCES :=

ifeq ($(OS),Windows_NT)
    DIRS += @New-Item -ItemType "Directory" -path . -Name "build" -Force ; New-Item -ItemType "Directory" -path "./build" -Name "web" -Force ; New-Item -ItemType "Directory" -path "./build" -Name "test" -Force ; New-Item -ItemType "Directory" -path "./build" -Name "linux" -Force ; New-Item -ItemType "Directory" -path "./build" -Name "windows" -Force
    SOURCES := $(shell Get-ChildItem -Path $(SOURCEDIR) -Filter '*.cpp' -Recurse -Name)
else
    DIRS += @mkdir -p ./build/ & mkdir -p ./build/web/ & mkdir -p ./build/test/ & mkdir -p ./build/linux/ & mkdir -p ./build/windows/
    SOURCES := $(shell find $(SOURCEDIR) -name '*.cpp')
endif

build: ; $(DIRS)

test: build ; @em++ -std=c++26 src/main.cpp -o ./build/dev/out.html -Wall -Wextra -sUSE_SDL=3

web: build ; @em++ -std=c++26 src/main.cpp -o ./build/web/out.js -Wall -Wextra -sUSE_SDL=3 -O2

linux: build ; @g++ -x c++ -std=c++26 -O2 -Wall -Wextra src/main.cpp -o ./build/linux/out

windows: build ; @clang++ -std=c++26 -O2 -Wall -Wextra src/main.cpp -o ./build/windows/out.exe
