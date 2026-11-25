#
# Copyright (C) 2026 Wind River Systems, Inc.
#

COMPATIBLE_MACHINE:nvidia-thor = "nvidia-thor"

# Both kernel types are supported: linux-yocto_6.18.bbappend covers standard and
# linux-yocto-rt_6.18.bbappend covers preempt-rt (the latter re-adding
# features/tegra/rt-compat.scc, which our BBMASK of meta-tegra would otherwise
# drop).
TARGET_SUPPORTED_KTYPES:nvidia-thor = "standard preempt-rt"

# Resolves to bsp/nvidia-thor/nvidia-thor-standard.scc in yocto-kernel-cache.
KMACHINE:nvidia-thor-agx = "nvidia-thor"

KERNEL_DTC_FLAGS:append:nvidia-thor = " -@"

# Pull in the Tegra kmeta only when meta-tegra's machine includes are in use
# (tegra-common.inc adds "tegra" to MACHINEOVERRIDES).
require ${@'recipes-kernel/linux/tegra-kernel.inc' if 'tegra' in d.getVar('MACHINEOVERRIDES').split(':') else ''}

# All of our device trees are out-of-tree
KERNEL_DEVICETREE:forcevariable = ""
