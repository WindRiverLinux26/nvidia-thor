# Common settings for the nvidia-thor BSP machine conf files.

DEFAULTTUNE ?= "aarch64"
require ${@bb.utils.contains('BUILD_NVIDIA_PROPRIETARY_PACKAGE', '1', \
			     '', 'conf/machine/include/arm/arch-armv9a.inc', d)}

# Additive, not ??=, so a carrier .inc using += cannot clobber the list.
MACHINE_FEATURES += "alsa usbhost pci rtc ext2 wifi bluetooth"

KERNEL_IMAGETYPE ?= "Image"

# Tegra264 console is ttyUTC0.  Must be "?=", not "??=": the machine conf is parsed
# before bitbake.conf's SERIAL_CONSOLES ??= "" and the last "??=" wins, so a weak
# default here would be replaced by the empty string.
SERIAL_CONSOLES ?= "115200;ttyUTC0"

PREFERRED_PROVIDER_virtual/kernel ?= "linux-yocto"
PREFERRED_VERSION_linux-yocto ?= "6.18%"
PREFERRED_VERSION_linux-yocto-rt ?= "6.18%"

# P4071-0000 carrier peripherals, in-tree drivers only (RTL8852 Wi-Fi, r8169 and
# r8126 Ethernet).  The NVIDIA out-of-tree equivalents come from meta-tegra's
# p4071.inc when it is included.
MACHINE_EXTRA_RRECOMMENDS:append = " kernel-modules \
	kernel-module-r8169 kernel-module-realtek linux-firmware-rtl-nic \
	kernel-module-rtw89-8852ce linux-firmware-rtl8852 \
	kernel-module-rtk-btusb \
	kernel-module-snd-soc-rl6231 kernel-module-snd-soc-rt5640"

# Firmware for NVIDIA's rtk_btusb Bluetooth driver (/lib/firmware/rtl8852cu_fw
# and rtl8852cu_config).  linux-firmware-rtl8852 has the same firmware under a
# different name (rtl_bt/*.bin), which rtk_btusb does not load.
MACHINE_EXTRA_RRECOMMENDS:append = "${@bb.utils.contains('BUILD_NVIDIA_PROPRIETARY_PACKAGE', '1', \
	' tegra-firmware-rtl8852', '', d)}"

IMAGE_FSTYPES += "tar.bz2 ext4"
IMAGE_INSTALL:append = " kernel-image-image"

MACHINEOVERRIDES:append = ":nvidia-thor"

# agx-thor-t5000.inc declares PARTITION_LAYOUT_TEMPLATE_DEFAULT_SUPPORTS_REDUNDANT,
# so the redundant layout is available on this board.
USE_REDUNDANT_FLASH_LAYOUT_DEFAULT ?= "1"

# No bootloader is built here: meta-tegra's edk2-firmware-tegra is only provided
# through meta-tegra's machine includes.
ASSUME_PROVIDED += "${@bb.utils.contains('BUILD_NVIDIA_PROPRIETARY_PACKAGE', '1', \
	'', 'virtual/bootloader', d)}"
