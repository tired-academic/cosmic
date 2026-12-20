## Migrate-2-Cosmic: A best-effort attempt to migrate projects from other engines to Cosmic.
## SPDX-License-Identifier: zlib

import argparse
import sys
import time
import hashlib
from pathlib import Path

class IncompatibleEngineException(Exception):
    """
    Should only be raised when for one reason or another, m2c cannot reasonably
    continue its operation due to major incompatibility issues. This could be
    from a very custom branch of another engine, or some horrific corruption
    has left the engine binaries in an unusual state.

    If this is raised during normal operations or on a stock install of a
    supported engine, please raise an issue and properly tag it with `m2c-bug`
    """

class UnableToDetermineEngineException(Exception):
    """
    There is not enough information about the project file or project directory
    to reasonably determine what engine m2c is working with.

    If this happens with an engine directly supported by m2c, please open
    an issue and properly tag it with `m2c-bug`
    """

if __name__ != "__main__":
    raise ImportError("m2c cannot run as an imported process or module.")

WORKING_DIRECTORY = Path.cwd()
START_TIMESTAMP = int(time.time())

argparser = argparse.ArgumentParser()

argparser.add_argument(
    "--project-dir",
    type=Path,
    help="Absolute path to the project to migrate."
)

argparser.add_argument(
    "--project-engine",
    type=str.lower,
    help="Tells m2c what engine to assume."
)

argparser.add_argument(
    "--skip-shaders",
    action="store_true",
    help="Skips all directories that pertain to shader source or intermediates."
)

argparser.add_argument(
    "--skip-assets",
    action="store_true",
    help="Skips all directories that pertain to assets or model files."
)

argparser.add_argument(
    "--skip-code",
    action="store_true",
    help="Skips all scripting and compiled source code files where possible."
)

argparser.add_argument(
    "--dry-run",
    action="store_true",
    help="Does not actually migrate, does all analysis and shows what would be changed."
)

print(f"************ m2c migration utility ************")
print(f"start time: {START_TIMESTAMP}")
print()