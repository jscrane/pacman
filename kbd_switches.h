#pragma once

#include <ps2_raw_kbd.h>
#include "switches.h"

class KbdSwitches: public Switches, public matrix_keyboard {
public:
	void down(uint16_t key) override;

	void up(uint16_t key) override;

	void reset() override { release_all(); }
};
