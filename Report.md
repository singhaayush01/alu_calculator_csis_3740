# 16-bit ALU Project Report

Author: Aayush Kumar Singh 
Date:Sep 24, 2025 
Course:Computer Organization

## Overview

This project implements a 16-bit Arithmetic Logic Unit (ALU) with comprehensive number conversion capabilities. The ALU supports arithmetic, logical, and shift operations while correctly maintaining status flags for processor simulation.

## Two's Complement Representation

### What is Two's Complement?

Two's complement is the standard method for representing signed integers in binary. For an n-bit number:
- Positive numbers: Standard binary representation (0 to 2^(n-1) - 1)
- Negative numbers: Invert all bits and add 1 (-2^(n-1) to -1)

### 16-bit Two's Complement Range

- Unsigned range: 0 to 65,535 (0x0000 to 0xFFFF)
- Signed range: -32,768 to 32,767 (0x8000 to 0x7FFF)

### Examples

| Decimal | 16-bit Binary | Hexadecimal | Notes |
|---------|---------------|-------------|-------|
| 32767   | 0111111111111111 | 0x7FFF | Maximum positive |
| 1       | 0000000000000001 | 0x0001 | Simple positive |
| 0       | 0000000000000000 | 0x0000 | Zero