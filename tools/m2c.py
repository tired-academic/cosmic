## Migrate-2-Cosmic: A best-effort attempt to migrate projects from other engines to Cosmic.
## SPDX-License-Identifier: zlib

import argparse
import sys
import time
import hashlib
import pathlib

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

def main():
    parser = argparse.ArgumentParser(
        prog="m2c",
        description="Migrate game engine projects to Cosmic. Open-Source under the zlib license."
    )

if __name__ == "__main__": main()