"""Verify the single-target starter's actual image without a connected device."""
import configparser
import json
from pathlib import Path

root = Path(__file__).resolve().parents[1]
config = configparser.ConfigParser(interpolation=None)
config.read(root / "platformio.ini")
target, = [key for key in config.sections() if key.startswith("env:")]
name = target[4:]
build = root / ".pio/build" / name
image = (build / "firmware.bin").read_bytes()
header = (build / "generated/abt_firmware.h").read_text()
payload = json.loads(next(line.split(" ", 2)[2] for line in header.splitlines()
                          if line.startswith("#define ABT_FIRMWARE_JSON ")))
if payload.encode() not in image:
    raise SystemExit("Built image does not contain the generated identity")
info = json.loads(payload)
expected = {
    "app": config[target]["custom_abt_app_name"],
    "app_version": (root / "VERSION").read_text().strip(),
    "environment": name,
    "platform": (root / "platform/abt/VERSION").read_text().strip(),
}
for key, value in expected.items():
    if info[key] != value:
        raise SystemExit(f"Unexpected {key}: {info[key]} instead of {value}")
print(payload)
