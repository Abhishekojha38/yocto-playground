# meta-playground Recipes & Metadata Reference

This document describes the custom Yocto metadata under
`sources/meta-playground/`. It supplements the repository-root `AGENTS.md` (and
`~/.agents/AGENTS.md`); read those first for build commands, rules, and the
testing workflow. Edit files in this layer (not the upstream submodules) when
changing the platform.

`meta-playground` is split into two layers. Both are `LAYERSERIES_COMPAT` with
`wrynose`, depend on `core`, and have `BBFILE_PRIORITY` `10`.

## `meta-playground-os` (distro, image, packagegroups)

- **`conf/distro/playground-mini.conf`** — the `playground-mini` distro. Includes
  `poky.conf`; sets `DISTRO_VERSION = "1.0"`; adds `DISTRO_FEATURES` (wifi,
  bluetooth, systemd, wayland, pam, opengl, usrmerge); selects **systemd** as the
  init manager via `INIT_MANAGER` (Wrynose `poky.conf` defaults to sysvinit); enables `dbg-pkgs ssh-server-openssh package-management`; sets
  `IMAGE_FSTYPES = "tar.bz2 ext4"`. Edit here for distro-wide features/init/image
  format changes.
- **`recipes-core/images/playground-image.bb`**:
  This is the **default** image, used for all QEMU machines.
  It is also the base for the Raspberry Pi 4 image.
  It requires `core-image-minimal.bb`.
  Adds SSH (dropbear), debug/profile tools, and packages
  via `IMAGE_INSTALL:append` (curl, ca-certificates, vim, htop, ncurses, procps,
  iproute2, iptables, iperf3, strace, lsof, wget). `ollama` is added only for
  `playground-arm64`, and only when `meta-ollama` is in `BBFILE_COLLECTIONS`. Pulls in `packagegroup-base`,
  `packagegroup-playground-base`, `packagegroup-playground-graphics`. Sets an
  empty/known **root password** via `inherit extrausers` + `EXTRA_USERS_PARAMS`
  (login `root`/`root`) and reserves ~5 GB rootfs extra space for models
  (`IMAGE_ROOTFS_EXTRA_SPACE`). Edit here to add/remove installed packages or
  change image features; keep BitBake override syntax (`:append`,
  `:append:playground-arm64`).
- **`recipes-core/images/playground-raspberrypi4-64-image.bb`**:
  This is the Raspberry Pi 4 image and requires `playground-image.bb`.
  `COMPATIBLE_MACHINE` limits it to `playground-raspberrypi4-64`.
  It adds `wic.bz2` and `wic.bmap` outputs for flashing an SD card.
  Put Pi-only image changes here.
- **`recipes-core/packagegroups/packagegroup-playground-base.bb`** — base tools
  group (`inherit packagegroup`). `RDEPENDS:${PN}` = coreutils, devmem2, ethtool,
  gdb, git, htop, lsof, net-tools, pciutils, strace, usbutils, vim. Appends
  `minimal-pcie-nic` only for `playground-arm64`. Add general runtime tools here.
- **`recipes-core/packagegroups/packagegroup-playground-graphics.bb`** — graphics
  group; `RDEPENDS` = weston, weston-init, weston-examples, wayland-utils. Add
  Wayland/graphics packages here.

## `meta-playground-bsp` (machines, kernel, custom driver)

- **`conf/machine/playground-common.conf`** — shared machine settings; currently
  `KERNEL_IMAGETYPE = "Image"`. Put settings common to all machines here.
- **`conf/machine/playground-arm64.conf`** — includes `qemuarm64.conf` +
  `playground-common.conf`; sets `PREFERRED_PROVIDER_virtual/kernel =
  "linux-playground"`, `KBUILD_DEFCONFIG = "defconfig-arm64"`, and
  `MACHINEOVERRIDES`. This is the **default** `MACHINE`.
- **`conf/machine/playground-arm.conf`** — same pattern over `qemuarm.conf`,
  `defconfig-arm`.
- **`conf/machine/playground-x86.conf`** — same pattern over `qemux86-64.conf`,
  `defconfig-x86`. When editing QEMU machine configs, mirror the include +
  `PREFERRED_PROVIDER` + `KBUILD_DEFCONFIG` + `MACHINEOVERRIDES` structure.
- **`conf/machine/playground-raspberrypi4-64.conf`**:
  This machine requires `raspberrypi4-64.conf` from `meta-raspberrypi`.
  It adds `raspberrypi4-64` to `MACHINEOVERRIDES`.
  It does not use `playground-common.conf` or select `linux-playground`.
  The default kernel provider in `meta-raspberrypi` is `linux-raspberrypi`.
  The config removes the rpidistro BCM43455 and BCM43456 Wi-Fi firmware.
  It recommends `linux-firmware-bcm43455` instead.
- **`recipes-kernel/linux/linux-playground.inc`**:
  This file holds everything both kernel versions share.
  It sets the kernel.org source, `SRCREV = "v${PV}"`, build dependencies,
  aarch64 toolchain tweaks and `COMPATIBLE_MACHINE`.
  It selects the defconfig per machine via `SRC_URI:append:<machine>`.
  `do_configure:prepend` copies `${KBUILD_DEFCONFIG}` to `defconfig`.
  `do_compile:append` builds `scripts_gdb` when `CONFIG_GDB_SCRIPTS=y`.
  It sets `S = "${UNPACKDIR}/${BB_GIT_DEFAULT_DESTSUFFIX}"`.
  On Wrynose, `kernel.bbclass` sets `S` to `STAGING_KERNEL_DIR`.
  Without this line, nothing moves the git checkout there.
- **`recipes-kernel/linux/linux-playground_6.18.bb`** and
  **`linux-playground_6.12.bb`**:
  These are the two LTS kernels, `6.18.71` (default) and `6.12.123`.
  Each file only sets `PV` and `KERNEL_BRANCH`.
  To move to a newer point release, update `PV`.
  The QEMU machine configs select the version with
  `PREFERRED_VERSION_linux-playground ?= "6.18.%"`.
  Set it to `"6.12.%"` there to build the older kernel.
- **`recipes-kernel/linux/linux-playground/defconfig-{arm,arm64,x86}`** —
  per-machine kernel configs, shared by both kernel versions. Edit these to
  enable/disable kernel options for a machine.
  Check option changes against both versions.
- **`recipes-kernel/minimal-pcie-nic/minimal-pcie-nic_1.0.bb`** — out-of-tree
  kernel module (`inherit module`, `LICENSE = "CLOSED"`). Builds from
  `minimal-pcie-nic/minimal_pcie_nic_drv.c` + `Makefile`. Auto-loaded via
  `KERNEL_MODULE_AUTOLOAD`/`MODULE_AUTOLOAD = "minimal_pcie_nic_drv"`. Debug
  build flags `-DTRACE_PCIE_NIC -DDEBUG` are injected through
  `EXTRA_CFLAGS_DEBUG` → `EXTRA_OEMAKE`; remove them once the RX/TX path is
  verified. Installed to `${base_libdir}/modules/${KERNEL_VERSION}/extra/`. Only
  pulled into the image on `playground-arm64` (via the base packagegroup). Edit
  the driver `.c`/`Makefile` under the `minimal-pcie-nic/` subdirectory; the
  recipe uses `FILESEXTRAPATHS:prepend` to locate them.
