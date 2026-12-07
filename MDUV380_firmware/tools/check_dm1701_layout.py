"""Check the linked image and exercise the unmodified DM-1701 loader in memory."""
import argparse
from contextlib import ExitStack
import hashlib
from pathlib import Path
import re
import subprocess
from unittest.mock import patch

import opengd77_stm32_firmware_loader as loader

BASE = 0x0800C000
SLOT = 0x0807537C
CODEC_BYTES = 0x48BB0
LIMIT = 737280
GAP = 8192


def verify_sections(elf):
    listing = subprocess.check_output(["arm-none-eabi-objdump", "-h", elf], text=True)
    sections = {}
    for row in re.finditer(
        r"^\s*\d+\s+(\S+)\s+([\da-f]+)\s+([\da-f]+)\s+([\da-f]+).*\n +([^\n]+)",
        listing, re.MULTILINE
    ):
        name, size, vma, lma, flags = row.groups()
        if "LOAD" in flags.split(", ") and int(size, 16):
            sections[name] = (int(lma, 16), int(size, 16))
    slot = sections.pop(".codec_bin_section_1")
    if slot != (SLOT, CODEC_BYTES) or sections[".isr_vector"][0] != BASE:
        raise ValueError("wrong vector table or codec reservation")
    for name in (".text", ".rodata", ".data", ".ccmram"):
        if name not in sections:
            raise ValueError(f"missing load image for {name}")
    for name, (start, size) in sections.items():
        if start < BASE or start + size > SLOT - GAP:
            raise ValueError(f"{name}: invalid load range {start:#x}+{size:#x}")
    end = max(start + size for start, size in sections.values())
    print(f"Gap before AMBE: {SLOT-end} bytes")


def verify_merge(app, donor):
    if hashlib.sha256(donor.read_bytes()).hexdigest() != loader.FW2645_SHA256_Checksum:
        raise ValueError("unexpected donor SHA-256")
    raw = app.read_bytes()
    offset = SLOT - BASE
    if raw[offset:offset+CODEC_BYTES] != b"\xff" * CODEC_BYTES:
        raise ValueError("codec placeholder missing or contains data")
    wire = bytearray()
    # Run the real patch, encode and block-padding paths. Disconnect all USB operations.
    with ExitStack() as mocks:
        mocks.enter_context(patch.object(loader, "usb", None))
        for name in ("wait_for_idle", "send_custom_command", "page_erase", "set_address", "exit_dfu"):
            mocks.enter_context(patch.object(loader, name, return_value=None))
        mocks.enter_context(patch.object(loader, "write_firmware_data", side_effect=lambda n, b: wire.extend(b)))
        mocks.enter_context(patch.object(loader, "config", {"GLOBAL": {"SourceSTM32Firmware": str(donor)}}))
        loader.patch_and_download_firmware(str(app), None, loader.FWPlatformOutput.DM_1701)
    block = loader.BLOCK_WRITE_SIZE
    if len(wire) != (len(raw)+block-1)//block*block or len(wire) > LIMIT:
        raise ValueError(f"invalid padded image size: {len(wire)}")
    merged = bytes(value ^ loader.DM1701_ENCODE_CIPHER[i % 1024] for i, value in enumerate(wire[:len(raw)]))
    if merged[:offset] != raw[:offset] or merged[offset+CODEC_BYTES:] != raw[offset+CODEC_BYTES:]:
        raise ValueError("merge changed bytes outside AMBE")
    for address in (0x080754AC, 0x08075864, 0x08075954):
        if merged[address-BASE:address-BASE+2] != bytes.fromhex("2d e9"):
            raise ValueError(f"codec entry point absent at {address:#x}")
    print(f"App: {len(raw)} bytes, SHA-256 {hashlib.sha256(raw).hexdigest()}")
    print(f"Merged: {len(merged)} bytes, SHA-256 {hashlib.sha256(merged).hexdigest()}")
    print(f"Encoded and padded: {len(wire)} bytes (limit {LIMIT})")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("donor", type=Path)
    args = parser.parse_args()
    verify_sections(args.elf)
    verify_merge(args.elf.with_suffix(".bin"), args.donor)
