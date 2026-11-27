package com.sp1ngisnowbuildingandroidappswtf.fragroot

import android.os.Build
import java.io.File

data class DeviceCompatibility(
    val isCompatible: Boolean,
    val androidRelease: Int,
    val kernelMajor: Int,
    val kernelMinor: Int,
    val kernelReleaseString: String,
    val matchedKmi: String?,
    val reason: String
)

object CompatibilityChecker {

    private data class SupportedTarget(
        val androidRelease: Int,
        val major: Int,
        val minor: Int
    ) {
        val kmiLabel: String get() = "android$androidRelease-$major.$minor"
    }

    private val supportedTargets = listOf(
        SupportedTarget(12, 5, 10),
        SupportedTarget(13, 5, 10),
        SupportedTarget(13, 5, 15),
        SupportedTarget(14, 5, 15),
        SupportedTarget(14, 6, 1),
        SupportedTarget(15, 6, 6),
        SupportedTarget(16, 6, 12),
        SupportedTarget(17, 6, 18)
    )

    fun evaluate(): DeviceCompatibility {
        val unameRelease = System.getProperty("os.version").orEmpty().ifBlank { readProcVersion() }
        val versionRegex = Regex("""(\d+)\.(\d+)""")
        val match = versionRegex.find(unameRelease)

        val major = match?.groupValues?.getOrNull(1)?.toIntOrNull() ?: -1
        val minor = match?.groupValues?.getOrNull(2)?.toIntOrNull() ?: -1
        val androidRelease = parseAndroidRelease(unameRelease)

        if (major < 0 || minor < 0 || androidRelease <= 0 || !unameRelease.contains("android", ignoreCase = true)) {
            return DeviceCompatibility(
                isCompatible = false,
                androidRelease = androidRelease,
                kernelMajor = major,
                kernelMinor = minor,
                kernelReleaseString = unameRelease.ifBlank { "unknown" },
                matchedKmi = null,
                reason = "Non-GKI or unrecognized kernel release ($unameRelease)"
            )
        }

        val target = supportedTargets.firstOrNull {
            it.major == major && it.minor == minor && it.androidRelease == androidRelease
        }

        return if (target != null) {
            DeviceCompatibility(
                isCompatible = true,
                androidRelease = androidRelease,
                kernelMajor = major,
                kernelMinor = minor,
                kernelReleaseString = unameRelease,
                matchedKmi = target.kmiLabel,
                reason = "Matched GKI KMI target ${target.kmiLabel}"
            )
        } else {
            DeviceCompatibility(
                isCompatible = false,
                androidRelease = androidRelease,
                kernelMajor = major,
                kernelMinor = minor,
                kernelReleaseString = unameRelease,
                matchedKmi = null,
                reason = "No FragRoot KO payload for Android $androidRelease with kernel $major.$minor"
            )
        }
    }

    private fun parseAndroidRelease(releaseStr: String): Int {
        val idx = releaseStr.indexOf("android", ignoreCase = true)
        if (idx >= 0) {
            val tail = releaseStr.substring(idx + "android".length)
            val digits = tail.takeWhile { it.isDigit() }
            digits.toIntOrNull()?.let { if (it > 0) return it }
        }
        return Build.VERSION.RELEASE.substringBefore(".").toIntOrNull() ?: -1
    }

    private fun readProcVersion(): String {
        return try {
            val file = File("/proc/version")
            if (file.exists()) file.readText().trim() else ""
        } catch (_: Exception) {
            ""
        }
    }
}
