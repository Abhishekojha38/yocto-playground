# Yocto Playground

A sandbox environment for learning, experimenting, and performing R&D with the
Yocto Project.
This build is using the **Wrynose** (6.0) Yocto release. Here is the detail about the
yocto release https://wiki.yoctoproject.org/wiki/Releases

---

## 🧩 Overview

This repository is designed to:
- Clone and manage Yocto layers using Git submodules.
- Build custom embedded Linux images for experimentation.
- Serve as a foundation for learning, prototyping, and feature development.

---

## 📁 Repository Structure

```
yocto-playground/
.
├── build
├── build.conf
├── build.sh
├── layers.conf
├── README.md
└── sources
```

---

## 📋 Prerequisites

Before proceeding, ensure you have the following installed on your system:

- **Git** (for managing submodules)
- **Docker** (for isolated builds)
- **CQFD** — a container-based build tool for Yocto

To install CQFD:

```bash
curl -LO https://github.com/savoirfairelinux/cqfd/releases/download/v5.7.2/cqfd_5.7.2_all.deb
sudo dpkg -i ./cqfd_5.7.2_all.deb

```

---

## ⚙️ Setup Instructions

### 1️⃣ Clone this repository

```bash
git clone https://github.com/<your-username>/yocto-playground.git
cd yocto-playground
```

### 2️⃣ Initialize and update all submodules

```bash
git submodule update --init --recursive
```

---

## 🧰 Build Setup

### 1️⃣ Source the build environment

There are two way to build the image:

#### Use build script to generate the image

```bash
cqfd init
cqfd run
```

> Use `build.conf` to set the `MACHINE` and `DISTRO` and use `layer.conf` to add the list of layers required for the build.


#### Manually generate the image

We are going to use `cqfd` to build the yocto in docker.

Now prepare and build the yocto `qemu` image.

```bash
cqfd run ./build.sh -- bitbake playground-image 
```

> Set `export CQFD_SHELL=/bin/bash` on the terminal if using `cqfd shell`. 

Disable QA Errors

```bash
cat << EOF > conf/local.conf
ERROR_QA:remove = "buildpaths"
WARN_QA:append = " buildpaths"
ERROR_QA:remove = "patch-status"
WARN_QA:append = " patch-status"
EOF
```

Build the SDK Installer

```bash
cqfd run ./build.sh -- bitbake playground-image -c populate_sdk
```


Run the Installer

```bash
cd tmp/deploy/sdk/
 ./poky-glibc-x86_64-playground-image-core2-64-playground-x86-toolchain-1.0.sh
```

By default, Installer will be installed in /opt directory

```bash
playground-mini SDK installer version 1.0
=========================================
Enter target directory for SDK (default: /opt/poky/1.0):
You are about to install the SDK to "/opt/poky/1.0". Proceed [Y/n]?
Extracting SDK.....................................................................................................................................done
Setting it up...done
SDK has been successfully set up and is ready to be used.
Each time you wish to use the SDK in a new shell session, you need to source the environment setup script e.g.
 $ . /opt/poky/1.0/environment-setup-core2-64-poky-linux
```
> User: `root`
> Password: `root`

![image](QEMU-Logs.png)

---

## 🖥️ Using the Quick EMUlator (QEMU)

After building the image, you can boot and test it using QEMU, the Yocto
Project’s emulator.

Setting Up the Environment.

```bash
source sources/openembedded-core/oe-init-build-env
```

Launch QEMU x86 in nographic mode.

```bash
runqemu playground-x86 nographic slirp
```

 OR

Launch QEMU arm64 in nographic mode.

```bash
runqemu playground-arm64 nographic slirp
```

---

## 🍓 Raspberry Pi 4

The `playground-raspberrypi4-64` machine runs on a Raspberry Pi 4, not in QEMU.
It uses the 64-bit Raspberry Pi 4 support from the `meta-raspberrypi` layer.

### 1️⃣ Configure the build

`build.conf` selects QEMU arm64 by default.
To build for Raspberry Pi 4, set these values in `build.conf`:

```bash
MACHINE=playground-raspberrypi4-64
DISTRO=playground-mini
IMAGE=playground-raspberrypi4-64-image
```

> To go back to QEMU on arm64, restore these values in `build.conf`:
> `MACHINE=playground-arm64` and `IMAGE=playground-image`.

### 2️⃣ Build the image

Complete the setup instructions above, then run:

```bash
cqfd init
cqfd run
```

Run `cqfd init` once per host, and again if `.cqfd/docker/` changes.

### 3️⃣ Flash the SD card

Install `bmaptool` on the host and insert the SD card.
Run `lsblk` to find the SD card device.
Replace `/dev/sdX` below with the whole device, not a partition.
Unmount any mounted SD card partitions before flashing.

> ⚠️ This erases the selected device, so check its name carefully.

```bash
cd build-playground-raspberrypi4-64/tmp/deploy/images/playground-raspberrypi4-64
IMG=playground-raspberrypi4-64-image-playground-raspberrypi4-64
sudo bmaptool copy "${IMG}.rootfs.wic.bz2" /dev/sdX
```

`bmaptool` automatically uses the matching `.wic.bmap` file in this directory.

### 4️⃣ Boot the Raspberry Pi

Insert the SD card into the Raspberry Pi 4 and power it on.
Log in with user `root` and password `root`.

> These credentials are for development only.

---

## 🧩 Test custom QEMU PCI Device

A custom PCI device named **minimal-pcie-nic** has been added for experimenting
with QEMU device modeling.

You can find the detailed documentation, build steps, and QEMU usage examples
in the dedicated README:

👉 [Minimal PCI Device README](https://github.com/Abhishekojha38/qemu-pcie/blob/main/README.md)

---

## 💡 Tips
- Keep each layer on the same Yocto release branch (e.g., *kirkstone*, *mickledore*, *nanbield*).
- Use `conf/local.conf` for customizing build options.
---

## 🧑‍💻 Author
**Abhishek Ojha**
Abhishekojha38@gmail.com

---

