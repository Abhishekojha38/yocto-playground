require playground-image.bb

DESCRIPTION = "Playground development image for the 64-bit Raspberry Pi 4"
COMPATIBLE_MACHINE = "^playground-raspberrypi4-64$"

IMAGE_FSTYPES:append = " wic.bz2 wic.bmap"
