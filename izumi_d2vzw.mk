# Copyright 2026 Project Izumi
# SPDX-License-Identifier: Apache-2.0
# Bring-up product; hardware compatibility work remains in the common trees.
TARGET_FACE_UNLOCK_SUPPORTED := false
# Adreno 225 exposes OpenGL ES 2; requesting GLES 3 blur aborts SurfaceFlinger.
TARGET_DISABLE_BACKGROUND_BLUR := true
KASUMI_BUILD_TYPE := vanilla
KASUMI_SHIP_LAWNCHAIR := false
KASUMI_SHIP_ADAWAY := false
WITH_SU := false
IZUMI_USE_MF1_RADIO := true
# Enable inherited Lineage kernel/Soong integration for the Izumi product name.
LINEAGE_BUILD := d2vzw
TARGET_SCREEN_WIDTH := 720
TARGET_SCREEN_HEIGHT := 1280
TARGET_BOOT_ANIMATION_RES := 720

$(call inherit-product, vendor/izumi/config/common.mk)
$(call inherit-product, vendor/kasumi/config/common_full_phone.mk)
$(call inherit-product, device/samsung/d2vzw/full_d2vzw.mk)
$(call inherit-product, device/samsung/d2vzw/mf1-radio/radio.mk)

# Explicit inclusion: Kasumi's gapps/aurora switches do not bundle microG.
# Modules come from the pinned lineageos4microg vendor/partner_gms tree.
PRODUCT_PACKAGES += GmsCore GsfProxy FakeStore

PRODUCT_NAME := izumi_d2vzw
PRODUCT_DEVICE := d2vzw
PRODUCT_BRAND := samsung
PRODUCT_MANUFACTURER := samsung
PRODUCT_MODEL := SCH-I535
PRODUCT_SYSTEM_DEFAULT_PROPERTIES += \
    ro.izumi.name=ProjectIzumi \
    ro.izumi.version=0.1-bringup

# Do not spoof a stock firmware fingerprint or raise PLATFORM_SECURITY_PATCH.
# Startup audio defaults to enabled in native bootanimation; do not overwrite
# persist.sys.bootanim.play_sound at boot, so the user's preference survives.

# Bring-up USB transport is available before SystemUI on debug builds.
# Keep ro.adb.secure=1: host authentication is still required.
ifneq ($(filter userdebug eng,$(TARGET_BUILD_VARIANT)),)
PRODUCT_SYSTEM_DEFAULT_PROPERTIES += persist.sys.usb.config=adb
# Temporary authenticated ADB root for pre-SystemUI diagnosis. Not app root.
PRODUCT_COPY_FILES += \
    device/samsung/d2vzw/init.izumi-debug.rc:system/etc/init/init.izumi-debug.rc
endif

# HWC2On1 exposes unreliable HWC1 retire fences as present fences. Fix8
# showed permanent present-fence backpressure with two animation buffers queued.
# Keep acquire/release fence synchronization; avoid skipping all new frames.
PRODUCT_SYSTEM_DEFAULT_PROPERTIES += debug.sf.disable_backpressure=1

# Linux 3.4 early-suspend requires an explicit resume before framebuffer unblank.
PRODUCT_SYSTEM_DEFAULT_PROPERTIES += ro.izumi.legacy_early_suspend=true
