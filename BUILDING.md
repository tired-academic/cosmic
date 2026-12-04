# Setting Up and Configuring Cosmic

> [!TIP]
> Cross-compilation has not been tested or considered. If you are intent on cross-compiling, just know you are in uncharted water.

## Configuration with CMake

CMake is an industry standard when it comes to building and maintaining C++ projects. This project requires a semi-modern version of CMake at the present, that being version `3.30`. If you need this CMake file backported, you are more than welcome to help in the backporting process. Below are instructions on configuring the two primary modes for Cosmic.

### All CMake Flags

### Library Mode

This builds Cosmic as a standalone library to link into other projects without using the editor. This makes Cosmic much more of a framework like [Raylib](https://github.com/raysan5/raylib). This is an exceptionally lighter build, and is recommended for developers who prefer to *write* more code than to work inside a traditional editor.

### Editor Mode

> [!CAUTION]
> This mode is highly unstable, and is not production ready at this time! Any help to improve this mode will be greatly appreciated.

This builds the full editor and all of its required tools, so this is a much heavier build overall.