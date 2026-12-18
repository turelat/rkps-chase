PYTHON ?= python
FLAGS = -Wall -Wextra -std=c11 -Os -ffp-contract=off
ifeq ($(OS),Windows_NT)
BIN = game.exe
else
BIN = game
endif

.PHONY: all web linux test
all: $(BIN) web

$(BIN): game.c vm.h program.h
	$(CC) $(FLAGS) $< -o $@ -lm
linux: game.c vm.h program.h
	zig cc -target x86_64-linux-gnu $(FLAGS) $< -o game-linux -lm
game.wasm: game.c vm.h program.h
	zig cc -target wasm32-freestanding -nostdlib -fno-builtin $(FLAGS) -Wl,--no-entry -Wl,--export=init -Wl,--export=setup -Wl,--export=cell -Wl,--export=active -Wl,--export=step $< -o $@
web: game.wasm
	$(PYTHON) build.py
test: all
	$(PYTHON) test.py

program.h: rules.logic translate.py
	$(PYTHON) translate.py

game32.exe: game.c vm.h program.h
	zig cc -target x86-windows-gnu $(FLAGS) $< -o $@ -lm

.PHONY: properties check
properties: web
	node properties.js

check: test properties
