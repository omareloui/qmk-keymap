COMBO_ENABLE = yes
REPEAT_KEY_ENABLE = yes

UNICODE_ENABLE = no
UCIS_ENABLE = no
UNICODEMAP_ENABLE = no
UNICODE_COMMON = yes

EXTRAKEY_ENABLE = yes

DYNAMIC_MACRO_ENABLE = yes

AUTOCORRECT_ENABLE = yes
LAYER_LOCK_ENABLE = yes

MOUSE_ENABLE = yes
DEFERRED_EXEC_ENABLE = yes

# Takt telemetry over Raw HID (takt_telemetry.h). Off at runtime unless Takt
# enables it; set to no to compile it out entirely.
TAKT_TELEMETRY_ENABLE = yes

ifeq ($(strip $(TAKT_TELEMETRY_ENABLE)), yes)
    RAW_ENABLE = yes
    SRC += takt_telemetry.c
    OPT_DEFS += -DTAKT_TELEMETRY_ENABLE
endif
