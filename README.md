# Mac Roblox on Windows, without a VM

Runs the Mac version of Roblox as a normal Windows program. Apple's own libraries run unchanged. This project takes the
place of the macOS kernel below them, and passes graphics, sound, input and web pages on to Windows.

It is a compatibility layer, like Wine. The Roblox client is not modified, and nothing is hidden from it.

## Build

You need MinGW-w64 GCC, Python 3 and the Mac files (see below).

```sh
sh build.sh
```

That makes `build/RobloxTest.exe` (a console version for tests) and `build/Roblox.exe`. To put the Mac files inside:

```sh
python tools/replace_program.py build/Roblox.exe "dist/Roblox Mac.exe" dist/new.exe
python tools/pack_exe.py build/Roblox.exe ../../mac-native-data dist/new.exe
```

The first one takes seconds and is enough when only the code changed. The second one takes about 4 minutes and is needed
when the Mac files changed.

## Files that are not in this repository

They belong to Apple and Roblox. Keep them on your own PCs and do not publish them.

| Where | What |
| --- | --- |
| `../../mac-native-data/dyld-mini` | Apple's system libraries, trimmed by `tools/trim_libraries.py` |
| `../../mac-native-data/root` | Mac system files, Roblox, and the player's folder (`Users/player` holds the sign-in) |
| `../../mac-native-data/commpage.bin` | a page of kernel data, captured from a Mac |

`mac-native-data` cannot be downloaded again, so **back it up**.

## Where things are

| Folder | What it does |
| --- | --- |
| `src/app` | Start-up: `main.c` is the way in, `launcher.c` starts and watches the app, `packed_files.c` unpacks the .exe, `roblox_update.c` keeps Roblox up to date |
| `src/loader` | Brings the Mac code into memory: `shared_cache.c` (Apple's libraries), `macho_loader.c` (Roblox), `mac_hooks.c` (replaced Apple functions) |
| `src/kernel` | The macOS kernel's part: files, memory, threads, messages, network, window server |
| `src/graphics` | The game window, input, and OpenGL on the Windows driver |
| `src/sound` | Mac sound on the Windows sound device |
| `src/web` | Web pages inside the app and question boxes |
| `src/include` | Declarations shared by all folders |
| `data` | Lists and tables the program needs |
| `tools` | Python tools for trimming, packing and disassembly |
| `tests` | Tests in a background window, with an empty profile |

Good places to start reading: `main()` in `src/app/main.c`, then `run_roblox()` in `src/app/launcher.c`.

## Mac thread data and Windows waits

Mac code finds per-thread data through the FS base. Windows clears a user-set FS base when a thread blocks in a
Windows wait (a plain user-mode exception does not). The kernel therefore puts the Mac thread pointer back after every
handled exception (`handle_exception` in `src/kernel/syscalls.c`) and after the direct `pthread_rwlock` wait
(`wait_for_lock` in `src/kernel/read_write_lock.c`). Without those two restores, the first TLS access after a wake
turned into an access violation and a "tsd repair". In the background test the repair rate fell from about 24,400/s to
2,160/s and the speed report went from 46 fps (1,091 ms slowest frame) to 53 fps (565 ms); the test's first frame,
five edge clicks, continued drawing and no-crash checks all pass.

How names work:

| Start of the name | Meaning |
| --- | --- |
| `g_` | a global variable |
| `hook_` | takes the place of an Apple function |
| `wrap_`, `real_` | our version of a Windows OpenGL function, and the original |
| `mac_` | a macOS system call or something on the Mac side |

## Graphics cards without OpenGL 4.1

At every start the launcher checks whether the graphics card offers what Roblox needs. When it does not, as in most
virtual machines, the program loads [Mesa](https://www.mesa3d.org) and the processor draws the picture instead. Menus
work well that way, games are slow. The code is in `src/graphics/software_graphics.c`.

`build.sh` downloads Mesa once with `tools/get_software_graphics.py` and checks that it is the expected file.

## Roblox updates

At every start the launcher asks Roblox for the newest Mac version and installs it when it is another one. The old
version stays until the new one has opened its window. When that does not happen, the old one comes back and the new one
is skipped.

No address inside Roblox is used anywhere, so an update normally needs no change here. What can still break:

- Roblox starts to use a part of Apple's libraries that was trimmed away. The app says which one. Put it back with
  `tools/trim_libraries.py` from a full copy of the libraries.
- Roblox starts to need a system call or an OpenGL function that is not there yet. The log shows it:
  `%LOCALAPPDATA%\MacRoblox\macload.log`. It can contain account details, so do not post it.

## Test

```sh
python tests/run_tests.py
python tests/memory_map.py <process id>
```

## PROOFS

![mac](macexample.png)

Switches for tests are environment variables:

| Switch | What it does |
| --- | --- |
| `ROBLOX_BACKGROUND_TEST=1` | the window ignores the real mouse and keyboard |
| `ROBLOX_NO_UPDATE=1` | never look for a new Roblox |
| `ROBLOX_UPDATE_IN_TESTS=1` | also update during a background test |
| `ROBLOX_REPORT_STALLS=1` | log what every thread does when a frame is late |
| `ROBLOX_DUMP_THREADS_AFTER=<seconds>` | log what every thread does, once |
| `ROBLOX_TRACE_LIBRARIES=<names>` | log the first call of every function in these Apple libraries |
| `ROBLOX_GRAPHICS_CARD=<name>` | use another graphics card of this PC |
| `ROBLOX_SOFTWARE_GRAPHICS=1` | let the processor draw, whatever the graphics card is |
| `ROBLOX_TEST_NO_GRAPHICS=1` | act as if the graphics card cannot run Roblox |
| `ROBLOX_GL_DEBUG=1` | log complaints of the graphics driver |
| `ROBLOX_NO_SHARP_PICTURES=1` | show Roblox's pictures at the size it uploads them |
| `ROBLOX_TEST_PAGE=<address>` | open a page in the app's own web view |

# DISCLAIMER

> [!CAUTION]
> This is my "fun" side project, so it might have bugs or weird issues.
> 
> What is provided in this repository is purely for **educational purposes**, the author **does not support any types of client modification**.
>
> **The author takes no liability or responsibility** for how information provided in this repository is used. As stated before, the author is completely against client modifications.
>
> **Using this with malicious intent directly violates Roblox™ Terms of Service (ToS), which may result in account termination.** Any information about use of this data with malicious intent will be reported by the author.

Roblox™ employees and engineers are directly allowed to use this repository to patch whatever they need. Furthermore, **if requested the repository will be taken down as soon as the author sees the notice. The author will fully cooperate under any circumstances.**

> [!IMPORTANT]
>For any issues or information you can directly contact me using information below:
>
>**DISCORD:** `credential_`
>
>**EMAIL:** [zzzzhubofficial@gmail.com](mailto:zzzzhubofficial@gmail.com)
>
> 
>**Do not be scared to contact me if you have questions or issues related to the GITHUB!**

If you appreciate my work a star would would be nice and also shows your support <3

_This repository is licensed under the terms of the **Public License (PNPL-NC-1.0)**._

This means that you are legally **not allowed** to sell, paywall or monetize content in this repository. The author reserves full right to issue legal take-down notices for any violations.

Proper credit must be present to the author(s) of this repository if any original work is present.

