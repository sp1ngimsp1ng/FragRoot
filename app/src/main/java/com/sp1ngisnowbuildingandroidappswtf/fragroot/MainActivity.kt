package com.sp1ngisnowbuildingandroidappswtf.fragroot

import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableLongStateOf
import androidx.compose.runtime.mutableStateListOf
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.setValue
import com.sp1ngisnowbuildingandroidappswtf.fragroot.ui.ConsoleLogEntry
import com.sp1ngisnowbuildingandroidappswtf.fragroot.ui.FragRootScreen
import com.sp1ngisnowbuildingandroidappswtf.fragroot.ui.FragRootTheme
import com.sp1ngisnowbuildingandroidappswtf.fragroot.ui.LogKind

class MainActivity : ComponentActivity() {

    private var nextLogId by mutableLongStateOf(1L)
    private val logs = mutableStateListOf<ConsoleLogEntry>()
    private var isRunning by mutableStateOf(false)
    private lateinit var compatibility: DeviceCompatibility

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        compatibility = CompatibilityChecker.evaluate()
        populateInitialLogs(compatibility)

        setContent {
            FragRootTheme {
                FragRootScreen(
                    compatibility = compatibility,
                    logs = logs,
                    isRunning = isRunning,
                    onRootClick = { triggerRootExploit() },
                    onClearLogs = { logs.clear() }
                )
            }
        }
    }

    private fun populateInitialLogs(compat: DeviceCompatibility) {
        logs.clear()
        if (compat.isCompatible) {
            appendLog(
                "Made by Sp1ng, DirtyFrag discovered by V4bel. Click on root to start rooting your device! Make sure to have a root manager installed (like kernelsu)",
                LogKind.CREDIT
            )
            appendLog("Target KMI detected: ${compat.matchedKmi}", LogKind.SUCCESS)
        } else {
            appendLog("Sorry, your device cannot be rooted.", LogKind.ERROR)
            appendLog("Reason: ${compat.reason}", LogKind.WARN)
        }
    }

    private fun triggerRootExploit() {
        if (!compatibility.isCompatible || isRunning) return
        isRunning = true

        if (!NativeExploitBridge.isAvailable()) {
            appendLog("Native library fragroot_native not loaded.", LogKind.ERROR)
            isRunning = false
            return
        }

        appendLog("=== launching FragRoot payload ===", LogKind.CREDIT)
        val defaultEncapPort = 4500
        val defaultSenderPort = 4501
        val defaultSpi = 0x12345678L
        val defaultAesKeyHex = "000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f"

        NativeExploitBridge.startExploit(
            encapPort = defaultEncapPort,
            senderPort = defaultSenderPort,
            spi = defaultSpi,
            aesKeyHex = defaultAesKeyHex,
            callback = object : NativeExploitBridge.LogCallback {
                override fun onLogLine(line: String) {
                    runOnUiThread {
                        val kind = classifyLine(line)
                        appendLog(line, kind)
                    }
                }

                override fun onComplete(exitCode: Int) {
                    runOnUiThread {
                        isRunning = false
                        if (exitCode == 0) {
                            appendLog("FragRoot completed with code 0.", LogKind.SUCCESS)
                        } else {
                            appendLog("FragRoot exited with code $exitCode.", LogKind.WARN)
                        }
                    }
                }
            }
        )
    }

    private fun classifyLine(line: String): LogKind {
        val lower = line.lowercase()
        return when {
            lower.contains("error") || lower.contains("failed") || lower.contains("cannot") -> LogKind.ERROR
            lower.contains("warning") || lower.contains("timeout") -> LogKind.WARN
            lower.contains("success") || lower.contains("patched") -> LogKind.SUCCESS
            lower.contains("sp1ng") || lower.contains("v4bel") -> LogKind.CREDIT
            else -> LogKind.INFO
        }
    }

    private fun appendLog(message: String, kind: LogKind) {
        logs.add(
            ConsoleLogEntry(
                id = nextLogId++,
                message = message,
                kind = kind
            )
        )
    }
}
