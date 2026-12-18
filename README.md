# Equation

A small, themeable calculator built with Elementary/EFL in C.
Simple mode opens by default with a basic arithmetic keypad and decimal display.
Scientific and programmer modes show results in decimal, hexadecimal, and binary.
Copy the main result with one click, and choose a theme from the **☰** menu.
In Programmer mode, choose **Input base: Decimal (10), Hex (16), or Binary (2)**
to enter numbers directly, such as `42`, `FF`, or `1010`. Mix bases using
`0d`, `0x`, and `0b` prefixes. Results always show all three bases.

Keyboard input stays in the expression entry when you click calculator controls.

Expressions follow BIDMAS: brackets, indices (powers), multiplication/division,
then addition/subtraction. Multiplication and division share precedence and run
left to right, as do addition and subtraction. In Scientific mode, `^` is a
right-associative power (`2^3^2 = 512`); in Programmer mode, `^` is bitwise XOR.

## Themes

<p align="center">
  <strong>Observatory</strong><br>
  <img src="data/images/previews/equation_observatory.png" alt="Observatory: midnight blue instruments and softly pulsing cyan controls" width="520">
</p>

<p align="center">
  <strong>Atelier</strong><br>
  <img src="data/images/previews/equation_atelier.png" alt="Atelier: warm paper, cream controls, and a drafting compass" width="520">
</p>

<p align="center">
  <strong>Crazy Lab</strong><br>
  <img src="data/images/previews/equation_crazy_lab.png" alt="Crazy Lab: green laboratory instruments and glowing orange Nixie tubes" width="520">
</p>

<p align="center">
  <strong>Midnight</strong><br>
  <img src="data/images/previews/equation_midnight.png" alt="Midnight: Elaro slate blues, a rocking waveform, and amber indicator lights" width="520">
</p>

## Build and install

Requires a C compiler, Meson, Ninja, pkg-config, EFL/Elementary 1.26 or newer
(with Eet, Ecore_File, Edje tools, and SVG support), and GNU gettext tools.

```sh
meson setup build --prefix=/usr/local
meson compile -C build
meson test -C build --print-errorlogs
meson install -C build
```

Use a writable install prefix, such as `--prefix="$HOME/.local"`, for a user install.
If EFL is installed under `/usr/local`, setup may need
`PKG_CONFIG_PATH=/usr/local/lib/pkgconfig`.

[Usage and development](docs/equation_guide.md) ·
[Theme guide](docs/equation_themes.md) · [Translations](po/README.md)

GPLv2 only. See [COPYING](COPYING) and [AUTHORS](AUTHORS).

(c) 2026. Enlightenment Development Team
