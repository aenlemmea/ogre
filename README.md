## OGRE 

A Intel Hyperscan based grep clone. Not for general use.

## Setup

1. Setup Intel Hyperscan from [Getting Started](https://intel.github.io/hyperscan/dev-reference/getting_started.html) in `./external/hyperscan/` or elsewhere but adjust the Makefile.
2. Setup the build directory `./build` for ogre (and Intel Hyperscan if cloned to `./external/hyperscan/')
3. Run `make -j8` from the root directory.
4. A `ogre` binary will be generated in the root directory. 

## Working

![Working](./ogre-sample.png)