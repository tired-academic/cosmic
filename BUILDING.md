# Setting Up and Configuring Cosmic

> [!TIP]
> Cross-compilation has not been tested or considered. If you are intent on cross-compiling, just know you are in uncharted water.

> [!IMPORTANT]
> As this project is still in its infancy and highly experimental, documentation and build processes are subject to sudden and dramatic change. Check back frequently to stay updated.

## Setting up CMake

CMake is a standard when it comes to building and maintaining C++ projects. This project requires a semi-modern version of CMake at the present, that being version `3.30`. If you need this CMake file backported, you are more than welcome to help in the backporting process. Below are instructions on configuring the two primary modes for Cosmic.

You will also need a C++23 compliant compiler, we recommend [`clang/clang++` from the LLVM project.](https://llvm.org/)

### Library Mode

This builds Cosmic as a standalone library to link into other projects without using the editor. This makes Cosmic much more of a framework like [Raylib](https://github.com/raysan5/raylib).

This build is overall much smaller, since it's only the core features of Cosmic, with none of the editor heft. It's recommended to use this if you prefer a code-first approach to games development, no editor, no scene graphs, just you and an editor. The creator of Raylib calls this "A spartan approach to game development" ... how fitting.

### Editor Mode

This builds the full editor and all of its required tools, so this is generally a much heavier build. This build will require more storage space as well as more CMake setup. This will take longer to configure and to build, doing so is recommended if you have a sufficiently strong PC with numerous CPU cores to take advantage of multithreaded compiling.

> [!NOTE]
> The machine this has been tested on is an M2 Macbook Air with only 8 cores.