MF1 radio bring-up for Project Izumi d2vzw

Hardware baseline reported by the owner:
  ro.bootloader=I535VRALE6 (unlocked; another custom ROM booted successfully)
  gsm.version.baseband=I535VRBMF1
No bootloader, modem, EFS, NV or provisioning image is installed by this code.

The MF1 QCRIL plugin advertises RIL version 7. The source-built LineageOS 18.1
libril accepts versions >= 6 and exposes its Android radio HIDL 1.1 service.
Use that bridge and its rild, not MF1's pre-HIDL stock libril/rild executables.
Preserve d2vzw's existing NV/RUIM subscription options; do not reset provisioning.
The owner reports the stock ICS/4.1.x SVLTE arrangement as SIM-backed LTE data
with CDMA femtocell voice/SMS, using the femtocell when available. This is an
explicit compatibility requirement, not yet verified on Izumi. The current
product retains ro.ril.svdo=true, lteOnCdmaDevice=1,
ril.subscription.types=NV,RUIM, default RUIM subscription selection, and SIM
IMSI use. Do not collapse this configuration to a single subscription or
rewrite modem NV while diagnosing it.

Twenty-two MF1 radio files are archived; 21 are selected for installation.
The stock rmt_storage is replaced by the established d2/deb-mob30x UIO daemon
(upstream commit 5e518461e894dfe2444f112ad8321c0f2c473f4d), avoiding /dev/mem.
It uses the common d2 QMI libraries and has no MF1 LD_LIBRARY_PATH override.
The selected MF1 QMI libraries live under /vendor/lib/mf1. Android 11's
vendor linker namespace does not search subdirectories through LD_LIBRARY_PATH
alone, so Project-Izumi/android_system_linkerconfig adds this directory to the
vendor namespace only when ro.izumi.radio.mf1=true. The product sets that
property; the namespace's existing /vendor permitted path still bounds access.
This avoids replacing the libraries used by the existing audio/GNSS stack.
Shared QMUX behavior still requires device testing.
The exact vendor archive and per-file hashes are in
vendor/samsung/d2vzw/mf1/provenance.json. Twenty-one files are byte-identical to
MF1. Only libril-qc-qmi-1.so is adapted, using patchelf:
  - Rename 12 undefined android::Parcel imports to mf1shim::Parcel.
  - Replace its libbinder.so dependency with libmf1par.so.
  - Verify .text, .rodata and .data bytes are unchanged.
The symbol mapping is parcel-symbol-map.txt. Never alias the replacement
functions back into the android namespace: that could intercept the current
Binder library's own calls.

Why the adapter is needed: Android 4.1.2's 32-bit Parcel occupies 48 bytes;
Android 11 adds members. Constructing the modern object directly inside a
legacy allocation can overwrite the caller's storage. mf1shim::Parcel stores
only one pointer there and allocates the modern object separately. It forwards
serialization and bounds checks to the maintained Android 11 implementation.
No Binder driver transport is reimplemented, and Android 11's library stays in
place for all other processes.

LegacyUtf.c restores the imported strdup8to16 ABI using the original AOSP
modified-UTF-8 conversion, with null/allocation/empty-input handling hardened.
Source: platform/system/core android-4.1.2_r1 libcutils/strdup8to16.c and
include/cutils/jstring.h. The original Apache license notice is retained.
Parcel layout reference: platform/frameworks/native android-4.1.2_r1
include/binder/Parcel.h.

STLport is built from LineageOS/android_external_stlport cm-11.0 revision
745eb024d324bb8df199303024f161d4683dad85, with compiler/header/opaque-FILE fixes.
Later available Lineage branches contain device-specific prebuilts, not newer
maintained source. This legacy ABI dependency is not a claim of modern security
coverage. Current Bionic, SQLite, crypto and Binder remain source-built; the
old Android core runtime libraries are not copied from MF1.

Validation so far:
  ARM adapter, current radio bridge and STLport compile successfully.
  Host tests using actual Android Parcel pass (wire format, independent object
  state, read bounds, legacy allocation canaries and UTF ownership/length).
  Legacy UTF conversion passed 100000 randomized inputs under ASan/UBSan.
  No unresolved strong imports remain in the 22-file static export audit.
  The audit is not proof of dynamic linker namespace or C++ ABI correctness.

The MF1 service definitions pass Android 11 host_init_verifier.

Pending: final product/image integration, SELinux/init/linker validation on the
device, radio registration, SIM/RUIM/NV selection, LTE data, CDMA voice/SMS,
suspend/resume and coexistence with audio/GNSS. No radio functionality is claimed.
Do not relax SELinux globally or upgrade the bootloader to mask failures.
