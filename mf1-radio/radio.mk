# Copyright 2026 Project Izumi
# SPDX-License-Identifier: Apache-2.0
PRODUCT_PACKAGES += rild libril libmf1par libstlport libstdc++ libsqlite libnetutils
PRODUCT_COPY_FILES += \
    device/samsung/d2vzw/mf1-radio/izumi-mf1-radio.rc:$(TARGET_COPY_OUT_VENDOR)/etc/init/izumi-mf1-radio.rc
PRODUCT_PROPERTY_OVERRIDES += ro.use_data_netmgrd=true
PRODUCT_VENDOR_PROPERTIES += ro.vendor.radio.mf1=true
