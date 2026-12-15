/**
 * http://www.frisnit.com/pac-man-machine-emulator/
 * https://github.com/frisnit/pacman-emulator
 */
#include <stdarg.h>
#include <r65emu.h>
#include <z80.h>
#include <keys.h>
#include <serial_checkpoint.h>

#include "config.h"
#include "screen.h"
#include "io.h"

Memory memory;
z80 cpu(memory);
Arduino machine(cpu);
ram<> pages[2];

#include "roms/rom6e.h"
#include "roms/rom6f.h"
#include "roms/rom6h.h"
#include "roms/rom6j.h"

prom e6(rom6e, sizeof(rom6e));
prom f6(rom6f, sizeof(rom6f));
prom h6(rom6h, sizeof(rom6h));
prom j6(rom6j, sizeof(rom6j));

#if defined(USE_SNES)
#include <snes.h>
#include "snes_switches.h"
SNES snes_controller;
SnesSwitches switches(snes_controller);
#else
#include "kbd_switches.h"
KbdSwitches switches;
ps2_raw_kbd kbd(switches);
#endif
Screen screen(memory);
IO io(screen, switches);

void setup(void) {

	cpu.set_port_out_handler([](uint16_t p, uint8_t b) {
		if ((p & 0xff) == 0x0000)
			io.vec(b);
	});

	machine.begin();

	machine.interval_timer(1000000 / 60, []() { cpu.irq(io.vec()); });

	memory.put(e6, 0x0000);
	memory.put(f6, 0x1000);
	memory.put(h6, 0x2000);
	memory.put(j6, 0x3000);

	memory.put(screen, 0x4000);
	memory.put(pages[0], 0x4800);
	memory.put(pages[1], 0x4c00);
	memory.put(io, 0x5000);

#if defined(USE_SNES)
	snes_controller.begin();
	machine.register_pollable(switches);
#else
	kbd.begin();
	kbd.register_fnkey_handler([](uint16_t fn) {
		switch (fn) {
		case F1:
			machine.reset();
			break;
		case F6:
			serial_checkpoint(Serial);
			break;
		case F7:
			serial_restore(Serial);
			switches.pause();
			screen.redraw();
			break;
		}
	});

	machine.register_pollable(kbd);
#endif

	machine.register_reset_handler([](bool) {
#if !defined(USE_SNES)
		kbd.reset();
#endif
		switches.reset();
		screen.begin();
	});
	machine.reset();
}

void loop(void) {

	machine.run(switches.is_paused()? CLK_STOPPED: CLK_SPEED_HZ);
}
