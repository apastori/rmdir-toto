# rmdir-toto

`rmdir-toto` is a faithful CLI replica of the GNU Core Utilities `rmdir` command.
It removes one or more empty directories named on the command line via the
`rmdir(2)` syscall.

With `-p` / `--parents`, it removes the named directory and then walks up
removing now-empty ancestors, stopping silently at the first non-empty (or
otherwise unremovable-as-empty) parent. Every operand is processed independently
left to right; a failure on one does not stop the rest.

## Build

```sh
make          # release → build/rmdir-toto
make debug    # sanitizers → build/rmdir-toto-debug
make test     # build + run build/tests/test_core
make clean    # remove objects/binaries under build/ (keeps .gitkeep)
make install  # optional: install to /usr/local/bin (needs sudo)
```

Artefacts live under `build/` (`build/rmdir-toto`, `build/rmdir-toto-debug`,
`build/tests/test_core`).

### Linux

```sh
make clean && make
```

### Windows (MSYS2 UCRT64)

Open an **MSYS2 UCRT64** shell:

```sh
pacman -S make mingw-w64-ucrt-x86_64-gcc   # once
cd /path/to/rmdir-toto
make clean && make && make test
```

Produces a native Windows executable (`build/rmdir-toto` or
`build/rmdir-toto.exe`). It runs in UCRT64, Git Bash, cmd, and PowerShell.

Git Bash can build if `/c/msys64/ucrt64/bin` is early on `PATH`:

```sh
PATH="/c/msys64/ucrt64/bin:$PATH" make
```

## Usage

```sh
./build/rmdir-toto [OPTION]... DIRECTORY...
```

Options:

- `-p`, `--parents` — remove `DIRECTORY` and its empty ancestors
- `-v`, `--verbose` — print a message for each directory actually removed
- `--ignore-fail-on-non-empty` — suppress the error (and exit-status
  contribution) when a **named** operand is non-empty; does not change the
  `-p` ancestor walk (which already stops silently on ancestor `ENOTEMPTY`)
- `--help` — usage on stdout, exit 0 (exact form only; no `-h`)
- `--version` — print `rmdir-toto <version>`, exit 0 (exact form only; no `-V`)

`--help` and `--version` may appear anywhere in `argv`; if both appear, help
wins. Multiple `DIRECTORY` operands are attempted independently; failures do
not stop later operands.

Examples:

```sh
./build/rmdir-toto empty_dir
./build/rmdir-toto -p a/b/c
./build/rmdir-toto -v empty_dir
./build/rmdir-toto --ignore-fail-on-non-empty nonempty_dir
./build/rmdir-toto --version
```

## Exit codes

| Code | Meaning |
|------|---------|
| `0` | `--help`, `--version`, or every operand removed successfully |
| `1` | Any operand failed (non-empty, missing, permission, etc.), or missing operand |

Diagnostics go to stderr as `rmdir-toto: <context>: <reason>`.

## Layout

```
rmdir-toto/
├── LICENSE.txt
├── c_version.txt
├── Makefile
├── README.md
├── include/
│   ├── rmdir_toto.h
│   ├── rmdir_toto_emit.h
│   ├── rmdir_toto_remove.h
│   └── rmdir_toto_cli.h
├── src/
│   ├── main.c
│   ├── rmdir_toto_emit.c
│   ├── rmdir_toto_remove.c
│   └── rmdir_toto_cli.c
├── tests/
│   ├── test_runner.c
│   └── test_strip_*.c / .h
└── build/          # objects/binaries; dirs via .gitkeep
    └── tests/
```
