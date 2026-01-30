# winux-core

Native Linux-like CLI commands for Windows 10/11 without WSL.

## Features

- Works in PowerShell, CMD and Git Bash
- Each command is a separate .exe
- Native implementation using WinAPI
- Full support for stdin, stdout, stderr, pipes and exit codes
- Behavior closely matches GNU coreutils

## Implemented Commands

- `ls` - list directory contents (-l, -a, -h, --help)

## Planned Commands

- `cat`
- `touch`
- `pwd`
- `rm`
- `cp`
- `mv`

## Building

### Requirements

One of the following C compilers:
- MinGW-w64 (gcc)
- Visual Studio Build Tools (cl)

### Build

```batch
build.bat
```

### Clean

```batch
build.bat clean
```

### Using CMake

```batch
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## Installation

Add the `bin` directory to your PATH environment variable.

## Usage

```batch
ls
ls -la
ls -lh /path/to/directory
ls --help
```

## License

MIT
