package com.sp1ngisnowbuildingandroidappswtf.fragroot.ui

import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.darkColorScheme
import androidx.compose.runtime.Composable
import androidx.compose.ui.graphics.Color

val ObsidianVoid = Color(0xFF09070F)
val SurfaceCard = Color(0xFF130F1F)
val SurfaceElevated = Color(0xFF1C162E)
val NeonViolet = Color(0xFF8B5CF6)
val ElectricPurple = Color(0xFFA855F7)
val CyberCyan = Color(0xFF22D3EE)
val UnsupportedGray = Color(0xFF3F3F46)
val UnsupportedText = Color(0xFFA1A1AA)
val TextPrimary = Color(0xFFF4F4F5)
val TextMuted = Color(0xFFA1A1AA)
val LogGreen = Color(0xFF4ADE80)
val LogAmber = Color(0xFFFBBF24)
val LogRed = Color(0xFFF87171)

private val FragRootDarkColors = darkColorScheme(
    primary = NeonViolet,
    onPrimary = Color.White,
    secondary = CyberCyan,
    onSecondary = ObsidianVoid,
    background = ObsidianVoid,
    onBackground = TextPrimary,
    surface = SurfaceCard,
    onSurface = TextPrimary,
    surfaceVariant = SurfaceElevated,
    onSurfaceVariant = TextMuted
)

@Composable
fun FragRootTheme(content: @Composable () -> Unit) {
    MaterialTheme(
        colorScheme = FragRootDarkColors,
        content = content
    )
}
