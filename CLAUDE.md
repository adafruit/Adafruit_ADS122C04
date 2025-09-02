# Claude Code Development Notes - ADS122C04 Library

## Quick Reference Commands

### Arduino CLI Compilation & Upload
```bash
# Compile library
arduino-cli compile --library . --fqbn arduino:avr:uno examples/test_ads122c04/test_ads122c04.ino

# Upload to board (use correct COM port)
arduino-cli upload -p COM11 --fqbn arduino:avr:uno examples/test_ads122c04/test_ads122c04.ino

# Find connected boards
arduino-cli board list

# Find library examples
arduino-cli lib examples "Adafruit TestBed"
```

### Serial Monitoring
```bash
# Use custom Python serial capture (NOT arduino-cli monitor)
python3 "C:\Users\ladyada\Dropbox\Clauduino\serial_capture.py" -t 5 -o output.txt
```

### I2C Scanning
```bash
# Compile and upload I2C scanner
arduino-cli compile --fqbn arduino:avr:uno "C:\Users\ladyada\Dropbox\Clauduino\libraries\Adafruit_TestBed\examples\I2C_Scan"
arduino-cli upload -p COM11 --fqbn arduino:avr:uno "C:\Users\ladyada\Dropbox\Clauduino\libraries\Adafruit_TestBed\examples\I2C_Scan"
```

### Code Formatting & Git
```bash
# Format C++ files before commit
clang-format -i *.cpp *.h

# Git workflow
git status
git add [files]
git commit -m "message"
git push origin main
```

## Library Development Guidelines

### File Structure
- `Adafruit_ADS122C04.h` - Header with class, #defines, doxygen for classes/defines
- `Adafruit_ADS122C04.cpp` - Implementation with doxygen for functions  
- `examples/test_ads122c04/test_ads122c04.ino` - Test sketch
- `.gitignore` - Exclude PDFs, TXT files, .claude/ configs

### Coding Standards
- Use Adafruit_BusIO for I2C communication
- Register access: `Adafruit_BusIO_Register(i2c_dev, reg_addr, width, byteorder, address_width)`
- Bit fields: `Adafruit_BusIO_RegisterBits(reg, bits, shift)`
- Author: "Limor 'ladyada' Fried with assistance from Claude Code"
- License: MIT
- Format with clang-format before commits
- NO comments in code unless asked

### ADS122C04 Specifics
- Default I2C address: 0x40 (A0=DGND, A1=DGND)
- Configuration registers: 0x00, 0x01, 0x02, 0x03
- No chip ID register - verify by I2C communication only
- 24-bit ADC with 4 config registers
- Board: Adafruit Metro Mini (Uno compatible) on COM11

### Datasheet Context
- PDF converted to text: `pdftotext ads122c04.pdf ads122c04.txt`
- Register map section extracted to: `ads122c04_registers.txt`
- All registers default to 0x00 after reset
- Four 8-bit configuration registers accessible via I2C

## Testing Workflow
1. Write/modify code
2. `clang-format -i *.cpp *.h`
3. Compile with arduino-cli
4. Upload to Metro Mini
5. Check serial output with Python script
6. Commit and push if working

## Current Status
- ✅ Basic library structure complete
- ✅ I2C communication verified at 0x40
- ✅ Constructor/destructor/begin() implemented
- ⏳ Register bit manipulation functions needed
- ⏳ ADC reading functions needed
- ⏳ Configuration setter/getter functions needed