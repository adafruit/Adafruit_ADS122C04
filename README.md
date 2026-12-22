# Adafruit ADS122C04 [![Build Status](https://github.com/adafruit/Adafruit_ADS122C04/workflows/Arduino%20Library%20CI/badge.svg)](https://github.com/adafruit/Adafruit_ADS122C04/actions)

Arduino library for the ADS122C04 24-bit ADC

This is a library for the Adafruit ADS122C04 Breakout

  * https://www.adafruit.com/product/6432

These displays use I2C to communicate, 2 pins are required to interface.

Adafruit invests time and resources providing this open source code,
please support Adafruit and open-source hardware by purchasing
products from Adafruit!

## Dependencies
 * [Adafruit BusIO](https://github.com/adafruit/Adafruit_BusIO)

## Contributing

Contributions are welcome! Please read our [Code of Conduct](https://github.com/adafruit/Adafruit_ADS122C04/blob/master/CODE_OF_CONDUCT.md)
before contributing to help this project stay welcoming.

## Documentation and doxygen
Documentation is produced by doxygen. Contributions should include documentation for any new features.

Some examples of how to use the library should be added to the examples/ folder and referenced in the README.md.

## Formatting and clang-format
This library uses [`clang-format`](https://releases.llvm.org/download.html) to standardize the formatting of `.c` and `.h` files. 
Contributions should be formatted using `clang-format`:

The `-i` flag will make the changes to the file.
```bash
clang-format -i *.c *.h
```
If you prefer to make the changes yourself, running `clang-format` without the `-i` flag will print out a formatted version of the file. You can save this to a file and diff it against the original to see the changes.

Note that the formatting output by `clang-format` is what the automated formatting checker will expect. Any diffs from this formatting will result in a failed build until they are addressed. Using the `-i` flag is highly recommended.

### Clang-format resources
  * Documentation: https://clang.llvm.org/docs/ClangFormat.html
  * Interactive format style options: https://clangformat.com/

## About this Driver

Written by Limor Fried/ladyada for Adafruit Industries.
MIT License, check license.txt for more information.
All text above must be included in any redistribution.

To install, use the Arduino Library Manager and search for "Adafruit ADS122C04" and install the library.
