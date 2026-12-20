# Presses keys in a running Flip Studio window (WM_KEYDOWN/WM_KEYUP), without touching the real keyboard:
# for the field that has focus, e.g. after click.ps1 on it. -Keys is a comma list of names or hex codes:
#   key.ps1 -TargetPid 123 -Keys "End,Back,Back,Back,Back"      key.ps1 -TargetPid 123 -Keys "Return"
# Letters are typed with type.ps1 (WM_CHAR); this one is for keys that are not characters.
[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)][ValidateRange(1, [int]::MaxValue)][int]$TargetPid,
    [Parameter(Mandatory = $true)][string]$Keys,
    [int]$DelayMs = 60
)
$vk = @{ Back = 0x08; Tab = 0x09; Return = 0x0D; Enter = 0x0D; Escape = 0x1B; Esc = 0x1B; Space = 0x20;
         End = 0x23; Home = 0x24; Left = 0x25; Up = 0x26; Right = 0x27; Down = 0x28; Delete = 0x2E }
if (-not ("FlipKeys" -as [type])) {
Add-Type @"
using System; using System.Runtime.InteropServices;
public class FlipKeys {
  [DllImport("user32.dll")] public static extern bool PostMessageW(IntPtr h, uint msg, IntPtr w, IntPtr l);
  [DllImport("user32.dll")] public static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
  [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr h);
  [DllImport("user32.dll")] public static extern int GetWindowTextLengthW(IntPtr h);
  [DllImport("user32.dll", CharSet = CharSet.Unicode)] public static extern int GetWindowTextW(IntPtr h, System.Text.StringBuilder s, int n);
  public delegate bool EnumProc(IntPtr h, IntPtr p);
  [DllImport("user32.dll")] public static extern bool EnumWindows(EnumProc cb, IntPtr p);
  public static IntPtr Find(uint want) {
    IntPtr found = IntPtr.Zero;
    EnumWindows((h, p) => {
      uint pid; GetWindowThreadProcessId(h, out pid);
      if (pid == want && IsWindowVisible(h) && GetWindowTextLengthW(h) > 0) {
        var t = new System.Text.StringBuilder(512); GetWindowTextW(h, t, 512);
        if (found == IntPtr.Zero && t.ToString().StartsWith("Flip Studio")) found = h;
      }
      return true;
    }, IntPtr.Zero);
    return found;
  }
}
"@
}
$h = [FlipKeys]::Find([uint32]$TargetPid)
if ($h -eq [IntPtr]::Zero) { Write-Output "no window for pid $TargetPid"; exit 1 }
foreach ($k in $Keys.Split(',')) {
    $k = $k.Trim()
    $code = if ($vk.ContainsKey($k)) { $vk[$k] } else { [Convert]::ToInt32($k, 16) }
    [void][FlipKeys]::PostMessageW($h, 0x0100, [IntPtr]$code, [IntPtr]1)            # WM_KEYDOWN
    Start-Sleep -Milliseconds 30
    [void][FlipKeys]::PostMessageW($h, 0x0101, [IntPtr]$code, [IntPtr]0xC0000001)   # WM_KEYUP
    Start-Sleep -Milliseconds $DelayMs
}
Write-Output "pressed $Keys"
