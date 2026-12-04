# Setting Up and Configuring Cosmic

The setup for Cosmic is mostly automated with the help of the setup scripts in the project root. The setup script for your system **must be run before you start touching CMake.** Remember the workflow: `Setup script -> CMake -> Build`.

> [!TIP]
> Cross-compilation has not been tested or considered. If you are intent on cross-compiling, just know you are in uncharted water.

## Running the Setup Scripts

```sh
# On Linux or macOS
user@machine cosmic ~ sh ./setup.sh
```

```bat
rem Windows Command Prompt
X:\Cosmic setup.cmd
```

```ps1
# Windows Powershell
X:\Cosmic cmd /c setup.cmd
```

Once the process has completed, you should see a new file appear in the root of the repository labeled as `.cdone`. If this doesn't show up, consult the `setup.log` output to see where things went awry. If the file is there, then everything completed and you can move onto configuration.

> [!NOTE]
> This process may take multiple minutes, as it depends on having a decent, consistent internet connection.

> [!CAUTION]
> Unless instructed to, do not delete any generated or downloaded files!

## Configuration with CMake

CMake is an industry standard when it comes to building and maintaining C++ projects. This project requires a semi-modern version of CMake at the present, that being version `3.30`. If you need this CMake file backported, you are more than welcome to help in the backporting process. Below are instructions on configuring the two primary modes for Cosmic.

### All CMake Flags

### Library Mode

This builds Cosmic as a standalone library to link into other projects without using the editor. This makes Cosmic much more of a framework like [Raylib](https://github.com/raysan5/raylib). This is an exceptionally lighter build, and is recommended for developers who prefer to *write* more code than to work inside a traditional editor.

### Editor Mode

> [!CAUTION]
> This mode is highly unstable, and is not production ready at this time! Any help to improve this mode will be greatly appreciated.

This builds the full editor and all of its required tools, so this is a much heavier build overall.