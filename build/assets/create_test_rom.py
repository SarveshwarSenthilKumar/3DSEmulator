#!/usr/bin/env python3

# Create a simple test ROM for the 3DS emulator
rom_data = bytearray()

# 3DS ROM header (simplified)
rom_data.extend([0x3C, 0x3D, 0x53, 0x00])  # 3DS magic number

# Padding to 0x100 (where code starts)
rom_data.extend([0x00] * 252)

# ARM assembly code in binary form:
# MOV R0, #42: 0xE3A0002A
# MOV R1, #24: 0xE3A01018  
# ADD R2, R0, R1: 0xE0812000
# B loop: 0xEAFFFFFC (will be patched to correct offset)
# SUB R0, R0, #1: 0xE2400001
# CMP R0, #0: 0xE3500000
# BNE loop: 0x1AFFFFFB (will be patched to correct offset)

# ARM instructions (little-endian)
arm_code = [
    0x2A, 0x00, 0xA0, 0xE3,  # MOV R0, #42
    0x18, 0x10, 0xA0, 0xE3,  # MOV R1, #24  
    0x00, 0x20, 0x81, 0xE0,  # ADD R2, R0, R1
    0xFC, 0xFF, 0xFF, 0xEA,  # B loop (offset will be calculated)
    0x01, 0x00, 0x40, 0xE2,  # SUB R0, R0, #1
    0x00, 0x00, 0x50, 0xE3,  # CMP R0, #0
    0xFB, 0xFF, 0xFF, 0x1A,  # BNE loop (offset will be calculated)
]

rom_data.extend(arm_code)

# Calculate branch offsets
# B loop is at index 0x104 (4th instruction), loop starts at index 0x108 (5th instruction)
# Offset = (target - source - 8) / 4
branch_offset = (0x108 - 0x104 - 8) // 4
rom_data[0x104] = (branch_offset & 0xFF)
rom_data[0x105] = ((branch_offset >> 8) & 0xFF) 
rom_data[0x106] = ((branch_offset >> 16) & 0xFF)
rom_data[0x107] = ((branch_offset >> 24) & 0x0F) | 0xEA

# BNE loop is at index 0x118 (7th instruction), loop target is at 0x108 (5th instruction)
branch_offset = (0x108 - 0x118 - 8) // 4
rom_data[0x118] = (branch_offset & 0xFF)
rom_data[0x119] = ((branch_offset >> 8) & 0xFF)
rom_data[0x11A] = ((branch_offset >> 16) & 0xFF)
rom_data[0x11B] = ((branch_offset >> 24) & 0x0F) | 0x1A

# Add more padding to make it look like a real ROM
rom_data.extend([0x00] * 1000)

# Write the ROM file
with open('test_game.3ds', 'wb') as f:
    f.write(rom_data)

print("Test ROM created successfully!")
print(f"ROM size: {len(rom_data)} bytes")
