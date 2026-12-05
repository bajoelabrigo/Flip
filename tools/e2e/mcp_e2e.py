"""Drive Flip Studio's headless MCP stdio bridge from a JSONL call list.

    python mcp_e2e.py --exe <flipstudio.exe> --calls calls.jsonl --out DIR [--project P.drift]

Each line of the call file is {"tool": "...", "args": {...}, "sleep": <seconds>} plus an
optional "save" naming the reply file (defaults to NN_<tool>.json), and an optional
"remember": {"name": "field"} that keeps a field of the reply (place_clip's "id", say) so a later
call can pass it as the string "$name" anywhere in its args. The app is asked to
attach its MCP bridge over stdin/stdout; replies come back as newline-delimited JSON-RPC.

Why this exists: the GUI-less run is the only way to exercise segment_clip and friends
end to end without a window, and the portable GUI build needs DRIFT_*_MODEL_DIR pointing
at the staged extras. See tools/e2e/README.md.
"""

import argparse
import json
import os
import queue
import subprocess
import sys
import threading
import time


def env_with_models(stage):
    """Point every model env var at the staged extras tree."""
    env = dict(os.environ)
    env["DRIFT_AUDIO_EFFECTS_DIR"] = os.path.join(stage, "voces.modificador", "audio-effects")
    env["DRIFT_SAM2_MODEL_DIR"] = os.path.join(stage, "recorte.sujeto", "models", "sam2")
    env["DRIFT_RVM_MODEL_DIR"] = os.path.join(stage, "recorte.personas", "models", "rvm")
    env["DRIFT_FACE_MODEL_DIR"] = os.path.join(stage, "rostro.puntos", "models", "face")
    env["DRIFT_BODY_MODEL_DIR"] = os.path.join(stage, "cuerpo.cabello", "models", "body")
    env["DRIFT_DEPTH_MODEL_DIR"] = os.path.join(stage, "profundidad", "models", "depth")
    env["DRIFT_RESTORE_MODEL_DIR"] = os.path.join(stage, "mejorar.video", "models", "restore")
    env["DRIFT_DENOISE_MODEL_DIR"] = os.path.join(stage, "ruido.voz", "models", "deepfilternet3")
    env["DRIFT_INTERP_MODEL_DIR"] = os.path.join(stage, "transiciones.ia", "models", "interp", "rife")
    env["DRIFT_TEXTEMBED_MODEL_DIR"] = os.path.join(stage, "texto.ia", "models", "textembed", "minilm")
    # Voices, speakers and offline translation (0.30): the 40 voices of «Voces con IA» and their tools.
    env["DRIFT_TTS_VOICES_DIR"] = os.path.join(stage, "voces.ia", "tts-voices")
    env["DRIFT_DIARIZE_MODEL_DIR"] = os.path.join(stage, "hablantes", "models", "diarization")
    env["DRIFT_TRANSLATE_MODEL_DIR"] = os.path.join(stage, "traduccion.local", "models", "translate")
    # Fonts staged by flip-addons (a family not yet published shows in renders before it reaches the users).
    # Both packs: an installed fonts.basic would otherwise win over the staged one (a weight added there unseen).
    roots = [os.path.join(stage, pack, "fonts") for pack in ("fonts.basic", "fonts.extra")]
    roots = [r for r in roots if os.path.isdir(r)]
    if roots:
        env.setdefault("DRIFT_FONTS_DIR", os.pathsep.join(roots))
    # Test runs must not count as installs in the statistics of api.getflipstudio.com.
    env.setdefault("FLIP_NO_STATS", "1")
    return env


class Bridge:
    """One long-lived headless instance, with a reader thread draining stdout."""

    def __init__(self, exe, project, out_dir, stage, window=False):
        self.out_dir = out_dir
        os.makedirs(out_dir, exist_ok=True)
        self.stderr_path = os.path.join(out_dir, "stderr.log")
        self._stderr = open(self.stderr_path, "wb")
        # --window: the editor runs with its window (started by main(), the project on its command
        # line) and this bridge attaches to it, so "screenshot" calls see the real UI.
        args = [exe, "--mcp-stdio"] if window else [exe, "--headless", "--mcp-stdio"]
        if project and not window:
            args.append(project)
        self.proc = subprocess.Popen(
            args,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=self._stderr,
            env=env_with_models(stage),
            cwd=os.path.dirname(exe),
            bufsize=0,
        )
        self.lines = queue.Queue()
        self._next_id = 0
        self._reader = threading.Thread(target=self._read_stdout, daemon=True)
        self._reader.start()

    def _read_stdout(self):
        for raw in self.proc.stdout:
            self.lines.put(raw)

    def call(self, tool, args, wait=180.0):
        """Send one tools/call and return the parsed reply (or an error dict)."""
        self._next_id += 1
        msg = {
            "jsonrpc": "2.0",
            "id": self._next_id,
            "method": "tools/call",
            "params": {"name": tool, "arguments": args},
        }
        self.proc.stdin.write((json.dumps(msg) + "\n").encode())
        self.proc.stdin.flush()
        deadline = time.time() + wait
        while time.time() < deadline:
            try:
                raw = self.lines.get(timeout=min(5.0, max(0.1, deadline - time.time())))
            except queue.Empty:
                continue
            text = raw.decode("utf-8", "replace").strip()
            if not text:
                continue
            try:
                reply = json.loads(text)
            except json.JSONDecodeError:
                continue
            if reply.get("id") == self._next_id:
                return reply
        return {"error": "timeout waiting for reply", "tool": tool}

    def close(self):
        try:
            self.proc.stdin.close()
        except Exception:
            pass
        try:
            self.proc.wait(timeout=10)
        except subprocess.TimeoutExpired:
            self.proc.kill()
        self._stderr.close()


def reply_text(reply):
    """Flatten the MCP content array into the text payloads it carries."""
    out = []
    for block in reply.get("result", {}).get("content", []) or []:
        if block.get("type") == "text":
            out.append(block.get("text", ""))
    return out


def save_reply(out_dir, name, reply):
    with open(os.path.join(out_dir, name), "w", encoding="utf-8") as fh:
        json.dump(reply, fh, indent=1)
    for text in reply_text(reply):
        print(f"  -> {text[:400]}")


def substitute(value, memory):
    """Replace "$name" strings with what an earlier call remembered."""
    if isinstance(value, str) and value.startswith("$") and value[1:] in memory:
        return memory[value[1:]]
    if isinstance(value, dict):
        return {k: substitute(v, memory) for k, v in value.items()}
    if isinstance(value, list):
        return [substitute(v, memory) for v in value]
    return value


def remember(reply, wanted, memory):
    for text in reply_text(reply):
        try:
            data = json.loads(text)
        except json.JSONDecodeError:
            continue
        for name, field in wanted.items():
            # "slots.0.clipId" walks into lists and objects.
            value, found = data, True
            for part in field.split("."):
                if isinstance(value, dict) and part in value:
                    value = value[part]
                elif isinstance(value, list) and part.isdigit() and int(part) < len(value):
                    value = value[int(part)]
                else:
                    found = False
                    break
            if found:
                memory[name] = value


def screenshot(pid, path):
    """The main window of process pid, drawn by the window itself (PrintWindow), so nothing in
    front of it on the desktop can end up in the picture. Saved as a PNG."""
    import ctypes
    from ctypes import wintypes

    from PIL import Image

    user32 = ctypes.windll.user32
    gdi32 = ctypes.windll.gdi32
    try:
        ctypes.windll.shcore.SetProcessDpiAwareness(2)  # real pixels, not scaled ones
    except OSError:
        pass
    found = []

    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def each(hwnd, _):
        owner = wintypes.DWORD()
        user32.GetWindowThreadProcessId(hwnd, ctypes.byref(owner))
        if owner.value == pid and user32.IsWindowVisible(hwnd) and user32.GetWindowTextLengthW(hwnd) > 0:
            found.append(hwnd)
        return True

    user32.EnumWindows(each, 0)
    if not found:
        return "no window"
    hwnd = found[0]
    if not user32.IsZoomed(hwnd):
        # Maximized, but never pulled in front of anything. Skipped when it already is: showing it
        # again activates it, which closes an open menu before it can be pictured.
        user32.ShowWindow(hwnd, 3)
        time.sleep(1.5)
    popups = []

    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def each_popup(other, _):
        owner = wintypes.DWORD()
        user32.GetWindowThreadProcessId(other, ctypes.byref(owner))
        if owner.value == pid and other != hwnd and user32.IsWindowVisible(other):
            popups.append(other)
        return True

    # Menus and tooltips are windows of their own: pictured too, pasted where they sit over it.
    user32.EnumWindows(each_popup, 0)
    rect = wintypes.RECT()
    user32.GetWindowRect(hwnd, ctypes.byref(rect))
    picture = _grab(hwnd)
    for other in reversed(popups):
        other_rect = wintypes.RECT()
        user32.GetWindowRect(other, ctypes.byref(other_rect))
        if other_rect.right - other_rect.left <= 0 or other_rect.bottom - other_rect.top <= 0:
            continue
        picture.paste(_grab(other), (other_rect.left - rect.left, other_rect.top - rect.top))
    picture.save(path)
    return path


def _grab(hwnd):
    import ctypes
    from ctypes import wintypes
    from PIL import Image

    user32 = ctypes.windll.user32
    gdi32 = ctypes.windll.gdi32
    rect = wintypes.RECT()
    user32.GetWindowRect(hwnd, ctypes.byref(rect))
    w, h = rect.right - rect.left, rect.bottom - rect.top
    window_dc = user32.GetWindowDC(hwnd)
    mem_dc = gdi32.CreateCompatibleDC(window_dc)
    bitmap = gdi32.CreateCompatibleBitmap(window_dc, w, h)
    gdi32.SelectObject(mem_dc, bitmap)
    user32.PrintWindow(hwnd, mem_dc, 2)  # PW_RENDERFULLCONTENT: GPU-drawn content too

    class BITMAPINFOHEADER(ctypes.Structure):
        _fields_ = [("biSize", wintypes.DWORD), ("biWidth", wintypes.LONG), ("biHeight", wintypes.LONG),
                    ("biPlanes", wintypes.WORD), ("biBitCount", wintypes.WORD), ("biCompression", wintypes.DWORD),
                    ("biSizeImage", wintypes.DWORD), ("biXPelsPerMeter", wintypes.LONG),
                    ("biYPelsPerMeter", wintypes.LONG), ("biClrUsed", wintypes.DWORD), ("biClrImportant", wintypes.DWORD)]

    info = BITMAPINFOHEADER()
    info.biSize = ctypes.sizeof(BITMAPINFOHEADER)
    info.biWidth, info.biHeight, info.biPlanes, info.biBitCount = w, -h, 1, 32
    buffer = ctypes.create_string_buffer(w * h * 4)
    gdi32.GetDIBits(mem_dc, bitmap, 0, h, buffer, ctypes.byref(info), 0)
    image = Image.frombuffer("RGBA", (w, h), buffer, "raw", "BGRA", 0, 1).convert("RGB")
    gdi32.DeleteObject(bitmap)
    gdi32.DeleteDC(mem_dc)
    user32.ReleaseDC(hwnd, window_dc)
    return image


class held_modifiers:
    """Ctrl / Shift / Alt held for the app's window only, while posted messages are read (0.30): the input of
    this thread is attached to the window's and the shared key state gets those keys down, so Qt's
    GetKeyState sees them. The real keyboard is never touched; the state is put back afterwards."""

    VK = {"ctrl": (0x11, 0xA2), "shift": (0x10, 0xA0), "alt": (0x12, 0xA4)}

    def __init__(self, pid, mods):
        self.pid = pid
        self.mods = [m.strip().lower() for m in (mods or "").replace("+", ",").split(",") if m.strip()]

    def wparam(self):
        return (0x08 if "ctrl" in self.mods else 0) | (0x04 if "shift" in self.mods else 0)

    def __enter__(self):
        import ctypes
        from ctypes import wintypes

        if not self.mods:
            return self
        user32 = ctypes.windll.user32
        hwnd, _ = _window_lparam(self.pid, 0, 0)
        self.attached = False
        if not hwnd:
            return self
        target = user32.GetWindowThreadProcessId(hwnd, None)
        self.me = ctypes.windll.kernel32.GetCurrentThreadId()
        self.target = target
        self.attached = bool(user32.AttachThreadInput(self.me, target, True))
        self.saved = (ctypes.c_ubyte * 256)()
        user32.GetKeyboardState(self.saved)
        state = (ctypes.c_ubyte * 256)()
        ctypes.memmove(state, self.saved, 256)
        for m in self.mods:
            for vk in self.VK.get(m, ()):
                state[vk] = 0x80
        user32.SetKeyboardState(state)
        return self

    def __exit__(self, *exc):
        import ctypes

        if not self.mods or not getattr(self, "attached", False):
            return False
        time.sleep(0.4)  # the posted messages are read first
        user32 = ctypes.windll.user32
        user32.SetKeyboardState(self.saved)
        user32.AttachThreadInput(self.me, self.target, False)
        return False


def click(pid, x, y, button="left", mods=""):
    """A left (or right) click at (x, y) of the window's own picture (as a screenshot shows it), posted to the
    window as messages: the real mouse never moves and nothing else on the desktop is touched."""
    import ctypes
    from ctypes import wintypes

    user32 = ctypes.windll.user32
    try:
        ctypes.windll.shcore.SetProcessDpiAwareness(2)
    except OSError:
        pass
    found = []

    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def each(hwnd, _):
        owner = wintypes.DWORD()
        user32.GetWindowThreadProcessId(hwnd, ctypes.byref(owner))
        if owner.value == pid and user32.IsWindowVisible(hwnd) and user32.GetWindowTextLengthW(hwnd) > 0:
            found.append(hwnd)
        return True

    user32.EnumWindows(each, 0)
    if not found:
        return "no window"
    hwnd = found[0]
    rect = wintypes.RECT()
    user32.GetWindowRect(hwnd, ctypes.byref(rect))
    point = wintypes.POINT(rect.left + int(x), rect.top + int(y))
    user32.ScreenToClient(hwnd, ctypes.byref(point))
    lparam = (point.y << 16) | (point.x & 0xFFFF)
    WM_MOUSEMOVE = 0x200
    down, up, held = (0x204, 0x205, 2) if button == "right" else (0x201, 0x202, 1)
    with held_modifiers(pid, mods) as m:
        k = m.wparam()
        user32.PostMessageW(hwnd, WM_MOUSEMOVE, k, lparam)
        time.sleep(0.05)
        user32.PostMessageW(hwnd, down, held | k, lparam)
        time.sleep(0.08)
        user32.PostMessageW(hwnd, up, k, lparam)
    return f"{button}-clicked {x},{y} {mods}"


def _window_lparam(pid, x, y):
    """The app's window and the client-coordinate lparam for (x, y) of its picture."""
    import ctypes
    from ctypes import wintypes

    user32 = ctypes.windll.user32
    found = []

    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def each(hwnd, _):
        owner = wintypes.DWORD()
        user32.GetWindowThreadProcessId(hwnd, ctypes.byref(owner))
        if owner.value == pid and user32.IsWindowVisible(hwnd) and user32.GetWindowTextLengthW(hwnd) > 0:
            found.append(hwnd)
        return True

    user32.EnumWindows(each, 0)
    if not found:
        return None, None
    hwnd = found[0]
    rect = wintypes.RECT()
    user32.GetWindowRect(hwnd, ctypes.byref(rect))

    def lparam(px, py):
        point = wintypes.POINT(rect.left + int(px), rect.top + int(py))
        user32.ScreenToClient(hwnd, ctypes.byref(point))
        return (point.y << 16) | (point.x & 0xFFFF)

    return hwnd, lparam


def type_text(pid, text):
    """Types `text` into whatever has focus in the app's window, as WM_CHAR messages (click the field
    first). No real keyboard, like click()."""
    import ctypes

    user32 = ctypes.windll.user32
    hwnd, _ = _window_lparam(pid, 0, 0)
    if not hwnd:
        return "no window"
    for ch in text:
        user32.PostMessageW(hwnd, 0x0102, ord(ch), 1)  # WM_CHAR
        time.sleep(0.02)
    return f"typed {len(text)} characters"


def press_key(pid, vk, mods=""):
    """A key press (Windows virtual-key code: 0x0D Enter, 0x1B Escape, 0x2E Delete, 0x08 Backspace,
    0x25-0x28 arrows) posted to the window like click(). Modifiers cannot be posted: Qt reads them
    from the real keyboard."""
    import ctypes

    user32 = ctypes.windll.user32
    hwnd, _ = _window_lparam(pid, 0, 0)
    if not hwnd:
        return "no window"
    scan = user32.MapVirtualKeyW(vk, 0)
    extended = 1 << 24 if vk in (0x2E, 0x25, 0x26, 0x27, 0x28, 0x21, 0x22) else 0
    alt = "alt" in (mods or "").lower()
    # With Alt held Windows sends WM_SYSKEYDOWN; Qt reads Alt from the key state either way.
    down, up = (0x0104, 0x0105) if alt else (0x0100, 0x0101)
    with held_modifiers(pid, mods):
        user32.PostMessageW(hwnd, down, vk, 1 | (scan << 16) | extended | ((1 << 29) if alt else 0))
        time.sleep(0.05)
        user32.PostMessageW(hwnd, up, vk, 1 | (scan << 16) | extended | (3 << 30) | ((1 << 29) if alt else 0))
    return f"pressed key 0x{vk:02X} {mods}"


def drag(pid, x, y, x2, y2, steps=12, mods=""):
    """A left-button drag from (x, y) to (x2, y2), posted like click()."""
    import ctypes

    user32 = ctypes.windll.user32
    hwnd, lparam = _window_lparam(pid, x, y)
    if not hwnd:
        return "no window"
    with held_modifiers(pid, mods) as m:
        k = m.wparam()
        user32.PostMessageW(hwnd, 0x200, k, lparam(x, y))
        time.sleep(0.05)
        user32.PostMessageW(hwnd, 0x201, 1 | k, lparam(x, y))
        time.sleep(0.08)
        for i in range(1, steps + 1):
            px = x + (x2 - x) * i / steps
            py = y + (y2 - y) * i / steps
            user32.PostMessageW(hwnd, 0x200, 1 | k, lparam(px, py))
            time.sleep(0.04)
        user32.PostMessageW(hwnd, 0x202, k, lparam(x2, y2))
    return f"dragged {x},{y} -> {x2},{y2} {mods}"


def double_click(pid, x, y, mods=""):
    """A left double-click at (x, y), posted like click()."""
    import ctypes

    user32 = ctypes.windll.user32
    hwnd, lparam = _window_lparam(pid, x, y)
    if not hwnd:
        return "no window"
    at = lparam(x, y)
    with held_modifiers(pid, mods) as m:
        k = m.wparam()
        user32.PostMessageW(hwnd, 0x200, k, at)
        time.sleep(0.05)
        for message, held in ((0x201, 1), (0x202, 0), (0x203, 1), (0x202, 0)):
            user32.PostMessageW(hwnd, message, held | k, at)
            time.sleep(0.04)
    return f"double-clicked {x},{y} {mods}"


def wheel(pid, x, y, notches, mods=""):
    """Wheel notches (negative: down) at (x, y) of the window, posted like click()."""
    import ctypes
    from ctypes import wintypes

    user32 = ctypes.windll.user32
    found = []

    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def each(hwnd, _):
        owner = wintypes.DWORD()
        user32.GetWindowThreadProcessId(hwnd, ctypes.byref(owner))
        if owner.value == pid and user32.IsWindowVisible(hwnd) and user32.GetWindowTextLengthW(hwnd) > 0:
            found.append(hwnd)
        return True

    user32.EnumWindows(each, 0)
    if not found:
        return "no window"
    hwnd = found[0]
    rect = wintypes.RECT()
    user32.GetWindowRect(hwnd, ctypes.byref(rect))
    sx, sy = rect.left + int(x), rect.top + int(y)  # WM_MOUSEWHEEL takes screen coordinates
    lparam = ((sy & 0xFFFF) << 16) | (sx & 0xFFFF)
    with held_modifiers(pid, mods) as m:
        k = m.wparam()
        for _ in range(abs(int(notches))):
            delta = 120 if notches > 0 else -120
            user32.PostMessageW(hwnd, 0x020A, ((delta & 0xFFFF) << 16) | k, lparam)
            time.sleep(0.08)
    return f"wheel {notches} at {x},{y} {mods}"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", required=True)
    ap.add_argument("--calls", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--project", default="")
    ap.add_argument("--stage", default=r"C:\Users\bajoe\Downloads\FlipStudio\codigo\flip-addons\build\stage")
    ap.add_argument("--wait", type=float, default=180.0)
    ap.add_argument("--window", action="store_true", help="show the window; enables screenshot calls")
    ap.add_argument("--keep", action="store_true", help="leave the window open when the calls are done")
    ap.add_argument("--attach", type=int, default=0,
                    help="pid of an editor already open (launched with --keep): drive it instead of a new one")
    opts = ap.parse_args()

    with open(opts.calls, encoding="utf-8") as fh:
        calls = [json.loads(line) for line in fh if line.strip()]

    gui = None
    if opts.attach:
        opts.window = True
        gui = type("Attached", (), {"pid": opts.attach, "kill": lambda self: None})()
    elif opts.window:
        gui = subprocess.Popen([opts.exe] + ([opts.project] if opts.project else []),
                               env=env_with_models(opts.stage), cwd=os.path.dirname(opts.exe))
        time.sleep(15)
    bridge = Bridge(opts.exe, opts.project, opts.out, opts.stage, window=opts.window)
    memory = {}
    try:
        for index, call in enumerate(calls, start=1):
            tool = call["tool"]
            args = substitute(call.get("args", {}), memory)
            if tool == "click":
                print(f"[{index}] {click(gui.pid if gui else bridge.proc.pid, args['x'], args['y'], args.get('button', 'left'), args.get('mods', ''))}")
                time.sleep(float(call.get("sleep", 1.0)))
                continue
            if tool == "type":
                print(f"[{index}] {type_text(gui.pid if gui else bridge.proc.pid, args['text'])}")
                time.sleep(float(call.get("sleep", 0.5)))
                continue
            if tool == "key":
                print(f"[{index}] {press_key(gui.pid if gui else bridge.proc.pid, int(args['vk']), args.get('mods', ''))}")
                time.sleep(float(call.get("sleep", 0.5)))
                continue
            if tool == "drag":
                print(f"[{index}] {drag(gui.pid if gui else bridge.proc.pid, args['x'], args['y'], args['x2'], args['y2'], mods=args.get('mods', ''))}")
                time.sleep(float(call.get("sleep", 1.0)))
                continue
            if tool == "dblclick":
                print(f"[{index}] {double_click(gui.pid if gui else bridge.proc.pid, args['x'], args['y'], args.get('mods', ''))}")
                time.sleep(float(call.get("sleep", 1.0)))
                continue
            if tool == "wheel":
                print(f"[{index}] {wheel(gui.pid if gui else bridge.proc.pid, args['x'], args['y'], args['notches'], args.get('mods', ''))}")
                time.sleep(float(call.get("sleep", 1.0)))
                continue
            if tool == "screenshot":
                # Not an MCP tool: a picture of the app's window (needs --window).
                path = os.path.join(opts.out, call.get("save") or f"{index:02d}_screenshot.png")
                print(f"[{index}] screenshot -> {screenshot(gui.pid if gui else bridge.proc.pid, path)}")
                if call.get("sleep"):
                    time.sleep(float(call["sleep"]))
                continue
            wait = float(call.get("wait", opts.wait))
            print(f"[{index}] {tool} {json.dumps(args)[:160]}")
            reply = bridge.call(tool, args, wait=wait)
            name = call.get("save") or f"{index:02d}_{tool}.json"
            save_reply(opts.out, name, reply)
            if call.get("remember"):
                remember(reply, call["remember"], memory)
            sleep = call.get("sleep")
            if sleep:
                # Give an async job started by this op time to land before the next call.
                print(f"    sleeping {sleep}s for the async job")
                time.sleep(float(sleep))
    finally:
        bridge.close()
        if gui and not opts.keep:
            gui.kill()
        elif gui:
            print(f"window left open: pid {gui.pid}")
    print(f"done; stderr in {bridge.stderr_path}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
