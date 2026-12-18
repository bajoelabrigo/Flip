# Posts Escape to a running Flip Studio window, without touching the real keyboard. A simulated drag
# from a Medios card to the timeline starts a Qt drag loop that swallows every later posted click
# until Escape ends it (2026-12-18, reel 2): drag the card for the picture, then place_clip by MCP
# and run this. -TargetPid is required, as in click.ps1.
param([Parameter(Mandatory = $true)][int]$TargetPid)
Add-Type 'using System; using System.Runtime.InteropServices; public class K { [DllImport("user32.dll")] public static extern bool PostMessageW(IntPtr h, uint m, IntPtr w, IntPtr l); }'
$h = (Get-Process -Id $TargetPid).MainWindowHandle
[void][K]::PostMessageW($h, 0x0100, [IntPtr]0x1B, [IntPtr]1); Start-Sleep -Milliseconds 80
[void][K]::PostMessageW($h, 0x0101, [IntPtr]0x1B, [IntPtr]0xC0000001)
