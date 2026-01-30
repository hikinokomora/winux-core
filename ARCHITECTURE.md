Project: winux-core

Goal: implement a native set of Linux-like CLI commands for Windows 10/11 without WSL.

Requirements:

Commands must work in PowerShell, CMD and Git Bash

Each command is a separate .exe available via PATH

Native implementation using WinAPI

Full support for stdin, stdout, stderr, pipes and exit codes

Behavior should closely match GNU coreutils

Hide all Windows/Linux differences from the user

NO COMMENTS IN CODE

Languages:

C (primary, WinAPI)

C# only for installer or helper tools

Initial commands:

ls
cat
echo
touch
pwd
mkdir
rm
cp
mv


Project structure:

/winux-core
├── core/
├── cmds/
├── common/
└── installer/


Start by:

setting up the project structure

implementing a shared argument parser

writing ls with -l and -a support

Keep code minimal, fast, and production-ready.
Do not add comments.