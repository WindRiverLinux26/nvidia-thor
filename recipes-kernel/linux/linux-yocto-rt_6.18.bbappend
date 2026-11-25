require linux-yocto-nvidia-thor.inc

KBRANCH:nvidia-thor = "v6.18/standard/preempt-rt/base"

# conf/layer.conf BBMASKs meta-tegra's linux-yocto-rt_6.18.bbappend, the only
# place that adds features/tegra/rt-compat.scc, so it is added back here.
# rt-compat.scc reverts the SAUCE patch that adds /sys/kernel/realtime, which
# the preempt-rt base branch already provides; without it the SAUCE queue
# conflicts with the -rt tree.
KERNEL_FEATURES:append:nvidia-thor = " features/tegra/rt-compat.scc"
