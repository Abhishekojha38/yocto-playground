SUMMARY = "Custom Linux kernel for Playground platform"
DESCRIPTION = "Custom Yocto kernel recipe for Playground machines (x86,ARM,etc.)"
SECTION = "kernel"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://COPYING;md5=6bc538ed5bd9a7fc9398086aedcd7e46"

FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

DEPENDS += "xz-native bc-native"
DEPENDS:append:aarch64 = " libgcc"
KERNEL_CC:append:aarch64 = " ${TOOLCHAIN_OPTIONS}"
KERNEL_LD:append:aarch64 = " ${TOOLCHAIN_OPTIONS}"

inherit kernel

# tools / dependencies will continue to be added in version specific recipes.
DEPENDS += '${@bb.utils.contains_any("ARCH", [ "x86", "arm64", "powerpc" ], "elfutils-native", "", d)}'
DEPENDS += "openssl-native util-linux-native"
DEPENDS += "gmp-native libmpc-native"

# Each version specific recipe sets PV and KERNEL_BRANCH.
SRCREV = "v${PV}"
SRC_URI = "git://git.kernel.org/pub/scm/linux/kernel/git/stable/linux.git;protocol=https;branch=${KERNEL_BRANCH}"

# Use your own defconfig
SRC_URI:append:playground-arm = " file://defconfig-arm"
SRC_URI:append:playground-arm64 = " file://defconfig-arm64"
SRC_URI:append:playground-x86 = " file://defconfig-x86"

# kernel.bbclass sets S to STAGING_KERNEL_DIR; point it at the git checkout
# so do_symlink_kernsrc moves the tree there (kernel-yocto does this itself).
S = "${UNPACKDIR}/${BB_GIT_DEFAULT_DESTSUFFIX}"

# Compatible machines: ensure your MACHINE includes this pattern
COMPATIBLE_MACHINE:playground-arm = "(playground-arm)"
COMPATIBLE_MACHINE:playground-arm64 = "(playground-arm64)"
COMPATIBLE_MACHINE:playground-x86 = "(playground-x86)"

# Ensure your recipe provides virtual/kernel
PROVIDES += "virtual/kernel"

do_compile:append() {
   if (grep -q -i -e '^CONFIG_GDB_SCRIPTS=y$' .config && grep -q -e "^PHONY +=.*scripts_gdb" "${S}/Makefile"); then
       oe_runmake ${PARALLEL_MAKE} scripts_gdb
   fi
}

do_configure:prepend() {
    bbnote "Copying ${KBUILD_DEFCONFIG} to defconfig"
    cp ${UNPACKDIR}/${KBUILD_DEFCONFIG} ${UNPACKDIR}/defconfig
}
