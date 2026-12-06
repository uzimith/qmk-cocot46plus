# No VIA/Remap: its EEPROM keymap has no room for 8 layers on the ATmega32U4,
# and leaving it out frees flash. The keymap lives in keymap.c only.
VIA_ENABLE = no
COMBO_ENABLE = yes

# The ATmega32U4 has 28672 bytes for firmware; drop features the keymap
# does not use. Mouse buttons are handled by the pointing device driver and
# keep working without mouse keys.
MOUSEKEY_ENABLE = no
GRAVE_ESC_ENABLE = no
