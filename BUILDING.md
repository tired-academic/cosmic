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

### All CMake Flags

### Library Mode

### Editor Mode
