Project Izumi -- SCH-I535 (d2vzw) Android 11 bring-up

INCOMPLETE DEVELOPMENT SOURCE. No bootable Android 11 ROM has been validated.
Based on LineageOS/CyanogenMod d2vzw cm-14.1 and Project Kasumi kasumi-v1.
Original author, copyright and license notices are retained.

Product: izumi_d2vzw-userdebug
microG: requested and included in product packages; validation pending.
Bundled su: disabled. Root integration deferred to the owner.
Startup sound: existing persistent Settings toggle exposed; actual playback
and speaker routing still require integration and hardware testing.

The owner has unlocked the bootloader and booted another custom ROM.
Confirmed properties: ro.bootloader=I535VRALE6, baseband=I535VRBMF1.
The first Izumi build selects the audited MF1 radio cohort; see mf1-radio/.
MF1 IS THE HARD MAXIMUM PERMITTED FIRMWARE. Do not prescribe newer stock OTAs
or overwrite bootloader, modem, EFS/NV or provisioning partitions.
Nothing in this repository is an instruction to flash an unverified image.

This is independent of Project Kousaka. No archived WSL source disk was used.
