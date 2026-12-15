# Pac Man

Pacman emulation with help from...

Frisnit's [Pac Man Emulator](http://www.frisnit.com/pac-man-machine-emulator/)
was a useful reference, as was Chris Lomont's [Pac Man emulation 
guide](http://www.lomont.org/Software/Games/PacMan/PacmanEmulation.pdf).
(Reproduced [here](docs/PacmanEmulation.pdf).)

There is a commented disassembly [here](http://cubeman.org/arcade-source/pacman.asm).

If the build defines `USE_SNES`, a SNES controller may be used, otherwise a PS/2
keyboard is required.

## PS/2 Keyboard

- `1`: One-player start
- `2`: Two-player start
- `3`: Coin
- Arrow keys: Up, down, left, right
- `Space`: Pause
- `F1`: Reset
- `F6`: Checkpoint (to Serial Port)
- `F7`: Restore (from Serial Port)

## SNES

- `START`: One-player start
- `Y`: Two-player start
- `X`: Coin
- `Up`, `Down`, `Left`, `Right`
- `SELECT`: Pause
