VIA_ENABLE = yes
ENCODER_MAP_ENABLE = yes
COMBO_ENABLE = yes

# The ATmega32U4 has 28672 bytes for firmware; drop features the keymap
# does not use. Mouse buttons are handled by the pointing device driver and
# keep working without mouse keys.
MOUSEKEY_ENABLE = no
GRAVE_ESC_ENABLE = no
