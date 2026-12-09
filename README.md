# FragRoot

**Standalone, on-device temporary root utility for Android powered by the DirtyFrag Linux kernel exploit.**

[![Status](https://img.shields.io/badge/Status-Active%20Development-brightgreen)]()
[![Version](https://img.shields.io/badge/Version-v0.0.2%20Beta-orange)]()
[![Android](https://img.shields.io/badge/Android-14%20--%2017-blue)]()
[![CVE](https://img.shields.io/badge/CVE-2026--43284%20%7C%202026--43500-red)]()

> **Disclaimer:** Build `v0.0.2 Beta` is experimental and currently untested in production environments. Proceed at your own risk—testing on a dedicated spare device or a Virtual Machine (VM) is strongly recommended.

---

## Overview

FragRoot is a standalone Android privilege escalation utility that requires **no PC** and **no unlocked bootloader**. Currently in active development, it exploits a kernel-level memory corruption vulnerability to grant temporary `root` privileges directly on the device. Because all modifications reside strictly in volatile memory (RAM), rebooting the device cleanly reverts it to its original stock state.

---

## Key Features

- **100% On-Device Execution:** Runs natively on the Android device without ADB, Fastboot, or a host computer.
- **No Bootloader Unlock Required:** Bypasses the need to unlock the bootloader or wipe user data.
- **Tetherless & Non-Persistent:** Grants temporary root access in RAM; a standard reboot restores the system to stock.

---

## Technical Architecture

FragRoot leverages an Android-adapted implementation of the **DirtyFrag** Linux kernel exploit (**CVE-2026-43284** / **CVE-2026-43500**).

1. **Page Cache Splicing:** The exploit invokes the `splice()` syscall to attach a read-only file page from the kernel's page cache into a fragmented socket buffer (`sk_buff`).
2. **In-Place Decryption Overwrite:** When the kernel's **IPsec (XFRM ESP)** or **RxRPC** subsystem performs in-place decryption on that fragmented buffer, it writes directly to the underlying physical memory pages.
3. **Privilege Escalation:** This behavior bypasses standard write-permission checks on the read-only page cache in RAM, enabling arbitrary memory overwrite and full privilege escalation to `root`.

*(Build `v0.0.2 Beta` resolves the `splicehelper patched 0 bytes` issue during page cache injection.)*

---

## Compatibility

| Parameter | Requirement / Notes |
| :--- | :--- |
| **Expected OS Support** | Android 14 – Android 17 |
| **Security Patch Level** | Earlier than **May 2026** |
| **Device Support** | Generic AOSP-based devices *(may not work on Samsung devices due to Knox / RKP mitigations)* |

---

## Feedback & Bug Reports

If you encounter issues or wish to share execution logs and screen recordings from your testing environment, reach out via Discord (`sp1ng5192`) or open an issue in this repository.
