# Cosmic
> *Cosmic is a reasonable, open-source game engine for reasonable developers.*

This is the primary development repository for Cosmic, **an experimental, work-in-progress** generalist game engine, for reasonable developers.

## Technology

This engine is implemented mostly in C++, relying also upon a lot of dependencies, all of which are handled by CMake. Well, to the best of our ability. A lot of pre-project setup is done automagically with the setup shell script (or batch script on Windows machines).

```sh
# On Linux or macOS
user@machine cosmic ~ sh ./setup.sh
```

```bat
rem On Windows machines (Command Prompt)
X:\Cosmic setup.cmd
```
```ps1
# Windows Powershell
X:\Cosmic cmd /c setup.cmd
```