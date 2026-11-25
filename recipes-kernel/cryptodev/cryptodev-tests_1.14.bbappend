FILESEXTRAPATHS:prepend:nvidia-thor := "${THISDIR}/${PN}:"

SRC_URI:append:nvidia-thor = " file://0001-cyptodev-tests-make-sure-address-of-data-structure-a.patch \
"
