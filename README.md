# APL TSF IME

A TSF (Text Services Framework) keyboard input processor for APL, built to replace the legacy IMM32-based [Dyalog Unicode IME](https://github.com/Dyalog/IME).

## Why

The Dyalog APL IME is built on IMM32, which Windows Terminal does not support -- it only speaks TSF. The IME appears greyed out in Terminal's input method list. This project implements the same key mappings as a proper TSF Text Input Processor (TIP), so it works in Windows Terminal and appears in the Win+Space switcher.

## What It Does

- Intercepts Ctrl+key and Ctrl+Shift+key combinations when active
- Maps them to APL Unicode characters (same mappings as Dyalog's `en-US.din`)
- Inserts the character directly -- no composition window, no candidate list
- Toggles on/off via Win+Space like any other input method

## Key Mappings

All mappings match the [Dyalog en-US keyboard layout](https://github.com/Dyalog/IME/blob/master/aplkeys/en-US.din).

**Ctrl + key:**

| Key | Char | Name | Key | Char | Name |
|-----|------|------|-----|------|------|
| `` ` `` | `diamond` | Diamond | `1` | `diaeresis` | Each |
| `2` | `macron` | Overbar | `3` | `<` | Less |
| `4` | `<=` | Leq | `5` | `=` | Equal |
| `6` | `>=` | Geq | `7` | `>` | Greater |
| `8` | `!=` | Neq | `9` | `lor` | Or |
| `0` | `land` | And | `-` | `times` | Multiply |
| `=` | `div` | Divide | `Q` | `?` | Query |
| `W` | `omega` | Omega | `E` | `epsilon` | Epsilon |
| `R` | `rho` | Rho | `T` | `~` | Tilde |
| `Y` | `uparrow` | Take | `U` | `downarrow` | Drop |
| `I` | `iota` | Iota | `O` | `circle` | Circle |
| `P` | `*` | Star | `[` | `leftarrow` | Assign |
| `]` | `rightarrow` | Branch | `\` | `righttack` | Right Tack |
| `A` | `alpha` | Alpha | `S` | `ceiling` | Ceiling |
| `D` | `floor` | Floor | `F` | `_` | Underscore |
| `G` | `del` | Del | `H` | `delta` | Delta |
| `J` | `jot` | Jot | `K` | `'` | Quote |
| `L` | `quad` | Quad | `;` | `execute` | Execute |
| `'` | `format` | Format | `Z` | `leftshoe` | Enclose |
| `X` | `rightshoe` | Disclose | `C` | `upshoe` | Intersect |
| `V` | `downshoe` | Union | `B` | `downtack` | Decode |
| `N` | `uptack` | Encode | `M` | `\|` | Stile |
| `,` | `lamp` | Comment | `.` | `bslashbar` | Backslash Bar |
| `/` | `slashbar` | Slash Bar | | | |

Ctrl+Shift adds another ~30 glyphs (grade up/down, rotate, transpose, operators, etc.). See `src/keymap.cpp` for the full table.

## Building

**Requirements:** MinGW-w64 cross-compiler on WSL (or native Linux).

```bash
sudo apt install g++-mingw-w64-x86-64   # if not installed
make
```

Produces `apl-ime.dll` (x86-64 PE DLL, ~400KB, no runtime dependencies).

## Installing

From an elevated (Administrator) command prompt or PowerShell on Windows:

```
regsvr32 C:\path\to\apl-ime.dll
```

Then: **Settings > Time & Language > Language & region > English > Keyboard > Add a keyboard** and select "APL Keyboard".

Toggle with **Win+Space**.

## Uninstalling

```
regsvr32 /u C:\path\to\apl-ime.dll
```

## How It Works

The DLL is a COM in-process server that implements:

- `ITfTextInputProcessorEx` -- activates/deactivates, hooks into the keystroke manager
- `ITfKeyEventSink` -- intercepts keystrokes, looks up the APL mapping
- `ITfEditSession` -- inserts the mapped Unicode character at the cursor

On `DllRegisterServer`, it registers:
- The COM class (CLSID in `HKCR\CLSID`)
- A TSF language profile for en-US via `ITfInputProcessorProfiles`
- Keyboard and capability categories via `ITfCategoryMgr` (including SECUREMODE, IMMERSIVESUPPORT, COMLESS for Windows 10/11 compatibility)

## License

MIT
