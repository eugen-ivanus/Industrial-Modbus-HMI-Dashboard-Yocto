# meta-hmidev

## 1. Overview

`meta-hmidev` is a custom Yocto Project layer developed for the HMI device platform based on Raspberry Pi 4.

The layer provides the required recipes and configuration files to integrate the HMI application and its industrial communication interfaces into a custom Linux image.

The main purpose of this layer is to provide:
- HMI application integration.
- Modbus TCP and Modbus RTU communication configuration.
- Static Ethernet network configuration using systemd-networkd.
- USB-to-Serial device identification using udev rules.
- Industrial communication slot configuration through a JSON file.

The target hardware is Raspberry Pi 4 (64-bit).

## 2. Supported Platform

| Component | Configuration |
|---|---|
| Hardware | Raspberry Pi 4 |
| Architecture | ARM64 |
| Yocto Project | Scarthgap |
| Poky branch | scarthgap |
| meta-raspberrypi branch | scarthgap |
| meta-qt6 branch | 6.7 |
| meta-openembedded branch | scarthgap |
| Machine | raspberrypi4-64 |
| Distribution | poky |
| Image | core-image-weston |

## 3. Layer Dependencies

This layer depends on the following Yocto layers:

- `meta`
- `meta-poky`
- `meta-raspberrypi`
- `meta-qt6`
- `meta-openembedded`

The custom layer is located at:

`/home/walter/poky/meta-hmidev`

## 4. Layer Structure

The layer has the following structure:

```text
meta-hmidev/
├── conf/
│   └── layer.conf
├── COPYING.MIT
├── README
├── recipes-connectivity/
│   └── hmidev-slots/
│       ├── files/
│       │   ├── 10-eth0.network
│       │   ├── 99-modbus-rtu.rules
│       │   └── slots.json
│       └── hmidev-slots_0.1.bb
├── recipes-example/
│   └── example/
│       └── example_0.1.bb
└── recipes-hmidev/
    └── hmidev/
        └── hmidev_0.1.bb
```

## 5. Recipes

### 5.1 hmidev

The `hmidev` recipe integrates the HMI application into the target Linux image.

### 5.2 hmidev-slots

The `hmidev-slots` recipe installs the industrial communication configuration files.

It provides three main configuration files:

- `10-eth0.network`
- `99-modbus-rtu.rules`
- `slots.json`

### 5.3 example

The `example` recipe is included as an example recipe for the custom layer.

## 6. Network Configuration

The Ethernet interface is configured through systemd-networkd.

Configuration file:

`/etc/systemd/network/10-eth0.network`

Current configuration:

```ini
[Match]
Name=eth0

[Network]
Address=192.168.1.50/24
Gateway=192.168.1.1
```

This configuration assigns a static IPv4 address to the `eth0` interface.

| Parameter | Value |
|---|---|
| Interface | eth0 |
| IP address | 192.168.1.50 |
| Netmask | 255.255.255.0 |
| Gateway | 192.168.1.1 |

The IP address and gateway should be adapted to the target network when necessary.

## 7. Modbus RTU Configuration

USB-to-Serial devices are identified using udev rules.

Configuration file:

`/etc/udev/rules.d/99-modbus-rtu.rules`

The rules create persistent symbolic links for the two Modbus RTU interfaces:

| USB device path | Symbolic link | Permissions |
|---|---|---|
| 1-1.3 | /dev/modbus-rtu-1 | 0660 |
| 1-1.4 | /dev/modbus-rtu-2 | 0660 |

Both devices are assigned to the `dialout` group.

This configuration allows the application to access the serial interfaces through stable device names instead of relying on dynamically assigned `/dev/ttyUSB*` names.

## 8. Modbus Communication Slots

The communication slots are configured through:

`/etc/hmidev/slots.json`

The JSON configuration defines three communication slots.

### 8.1 Modbus TCP

The TCP slot uses the following parameters:

| Parameter | Value |
|---|---|
| Slot ID | tcp-1 |
| Type | TCP |
| Enabled | true |
| Host | 192.168.1.10 |
| Port | 502 |
| Unit ID | 1 |
| Poll interval | 200 ms |

### 8.2 Modbus RTU 1

| Parameter | Value |
|---|---|
| Slot ID | rtu-1 |
| Device | /dev/modbus-rtu-1 |
| Baud rate | 9600 |
| Parity | None |
| Data bits | 8 |
| Stop bits | 1 |
| Slave ID | 2 |

### 8.3 Modbus RTU 2

| Parameter | Value |
|---|---|
| Slot ID | rtu-2 |
| Device | /dev/modbus-rtu-2 |
| Baud rate | 115200 |
| Parity | Even |
| Data bits | 8 |
| Stop bits | 1 |
| Slave ID | 3 |

The JSON file provides a centralized configuration for the industrial communication interfaces used by the HMI application.

## 9. Build Configuration

The build environment is configured for Raspberry Pi 4 (64-bit).

Relevant settings in `conf/local.conf`:

```bitbake
MACHINE = "raspberrypi4-64"
DISTRO ?= "poky"

IMAGE_INSTALL:append = " hmidev libmodbus hmidev-slots"

LICENSE_FLAGS_ACCEPTED:append = " synaptics-killswitch"

INHERIT += "rm_work"
```

The following packages are included in the image:

- `hmidev`
- `libmodbus`
- `hmidev-slots`

## 10. Building the Image

Initialize the Yocto build environment:

```bash
cd /home/walter/poky
source oe-init-build-env build-rpi4
```

Add the custom layer if it is not already enabled:

```bash
bitbake-layers add-layer ../meta-hmidev
```

Verify the active layers:

```bash
bitbake-layers show-layers
```

Build the target image:

```bash
bitbake core-image-weston
```

The generated image is intended for Raspberry Pi 4 (64-bit).

## 11. Build Output

The generated image files are located in:

```text
tmp/deploy/images/raspberrypi4-64/
```

Main deployment artifacts:

```text
core-image-weston-raspberrypi4-64.rootfs.wic.bz2
core-image-weston-raspberrypi4-64.rootfs.wic.bmap
```

The `.wic.bz2` file contains the compressed disk image.

The `.wic.bmap` file contains block mapping information that can be used by compatible image-writing tools to optimize the flashing process.

## 12. Flashing the Image

The compressed WIC image can be transferred to an SD card after decompression.

Example:

bunzip2 -k core-image-weston-raspberrypi4-64.rootfs.wic.bz2

The resulting .wic image can be written to an SD card using a suitable disk imaging tool.

