
# Error Detection and Correction Techniques in Computer Networks

## Project Overview

This project implements three fundamental error detection and correction techniques used in computer networks using the C programming language.

The main objective is to demonstrate how data integrity is maintained during transmission and how transmission errors can be detected and corrected.

## Implemented Algorithms

### 1. Checksum

Checksum is an error detection technique based on 16-bit One's Complement Addition.

Features:
- 16-bit data processing
- End-around carry operation
- One's complement calculation
- Error detection at the receiver
- Simulation of transmission errors

### 2. Cyclic Redundancy Check (CRC)

CRC is an error detection technique based on Modulo-2 polynomial division.

Features:
- Binary data processing
- XOR-based division
- Generator polynomial
- CRC remainder calculation
- Error detection through remainder verification
- Simulation of transmission errors

### 3. Hamming Code (7,4)

Hamming Code is an error correction technique that uses parity bits to detect and correct single-bit errors.

Features:
- 4-bit data input
- 3 parity bits
- Even parity mechanism
- Syndrome calculation
- Single-bit error detection and correction

## Project Structure

```text
Error-Detection-Correction/
│
├── Checksum/
│   └── checksum.c
│
├── CRC/
│   └── crc.c
│
├── Hamming-Code/
│   └── hamming.c
│
└── README.md
```

## Requirements

- C Compiler (GCC or MinGW)
- Windows, Linux, or macOS

## How to Compile and Run

### Checksum

```bash
gcc Checksum/checksum.c -o checksum
./checksum
```

### CRC

```bash
gcc CRC/crc.c -o crc
./crc
```

### Hamming Code

```bash
gcc Hamming-Code/hamming.c -o hamming
./hamming
```

On Windows, run the generated executable files using:

```bash
checksum.exe
crc.exe
hamming.exe
```

## Comparison of Algorithms

| Algorithm | Error Detection | Error Correction |
|---|---|---|
| Checksum | Yes | No |
| CRC | Yes | No |
| Hamming Code (7,4) | Yes | Single-bit correction |

## Experimental Tests

The project supports the following experiments:

1. Normal data transmission.
2. Single-bit error injection.
3. Error detection at the receiver.
4. Single-bit error correction using Hamming Code.

## Conclusion

This project demonstrates three important techniques for maintaining data integrity in computer networks.

Checksum and CRC are used for error detection, while Hamming Code provides single-bit error correction.

These techniques illustrate the importance of reliable data transmission in communication systems.

## Programming Language

C

## Author

Computer Networks Advanced Course Project
