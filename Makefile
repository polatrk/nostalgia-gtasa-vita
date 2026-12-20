.PHONY: all test clean
all: build/Nostalgia.suprx

build:
	mkdir -p $@

build/Nostalgia.elf: src/plugin.c src/game.h src/nostalgia.c src/nostalgia.h src/glyphs.h | build
	arm-vita-eabi-gcc -std=gnu11 -O2 -Wl,-q -fno-builtin -nostdlib $< \
		-ltaihen_stub -lSceLibKernel_stub -lSceIofilemgr_stub -lgcc -o $@

build/Nostalgia.velf: build/Nostalgia.elf Nostalgia.yml
	vita-elf-create -e Nostalgia.yml $< $@

build/Nostalgia.suprx: build/Nostalgia.velf
	vita-make-fself -c $< $@

test: | build
	$(CC) -std=c11 -O2 tests/menu.c -o build/menu-test
	./build/menu-test

clean:
	rm -rf build
