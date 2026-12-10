# Copyright (C) 2009 The CyanogenMod Project
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

#
# This file sets variables that control the way modules are built
# thorughout the system. It should not be used to conditionally
# disable makefiles (the proper mechanism to control what gets
# included in a build is to use PRODUCT_PACKAGES in a product
# definition file).
#

# inherit from common D2
-include device/samsung/d2-common/BoardConfigCommon.mk

# inherit from the proprietary version
-include vendor/samsung/d2vzw/BoardConfigVendor.mk

# Assert
TARGET_OTA_ASSERT_DEVICE := d2vzw

# Recovery is installed and tested separately; never replace it from ROM boot.
BOARD_SKIP_RECOVERY_INSTALL := true

ifeq ($(IZUMI_USE_MF1_RADIO),true)
TARGET_PROVIDES_RILD_INIT_RC := true
DEVICE_MANIFEST_FILE += device/samsung/d2vzw/mf1-radio/manifest.xml
BOARD_VENDOR_SEPOLICY_DIRS += device/samsung/d2vzw/mf1-radio/sepolicy
endif

# Fit Android 11 ramdisks in the measured 10 MiB boot/recovery partitions.
# Kernel CONFIG_RD_XZ is enabled; separate TWRP uses its own LZMA configuration.
BOARD_RAMDISK_USE_XZ := true
