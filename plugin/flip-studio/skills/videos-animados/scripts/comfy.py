"""Runs a ComfyUI workflow saved with "Export (API)" on this computer and saves what it makes.

python comfy.py workflow.json out/shot1 [--set NODE.INPUT=VALUE] [--upload NODE.INPUT=picture.png] [--port 8188]

VALUE is read as JSON when it is a number or true/false, as text otherwise; @file.txt takes the text of a file.
"""
import argparse
import json
import mimetypes
import pathlib
import sys
import time
import urllib.error
import urllib.parse
import urllib.request
import uuid


def call(base, path, body=None, kind="application/json"):
    try:
        with urllib.request.urlopen(urllib.request.Request(base + path, body, {"Content-Type": kind} if body else {}), timeout=120) as r:
            return r.read()
    except urllib.error.HTTPError as e:
        sys.exit(f"ComfyUI refused {path}: {e.read().decode(errors='replace')[:1500]}")
    except urllib.error.URLError as e:
        sys.exit(f"ComfyUI does not answer at {base}: {e.reason}. Is it open?")


def upload(base, file):
    file = pathlib.Path(file)
    mark, kind = uuid.uuid4().hex, mimetypes.guess_type(file.name)[0] or "application/octet-stream"
    name = f"flip-{mark[:8]}{file.suffix}"
    head = f'--{mark}\r\nContent-Disposition: form-data; name="image"; filename="{name}"\r\nContent-Type: {kind}\r\n\r\n'
    body = head.encode() + file.read_bytes() + f"\r\n--{mark}--\r\n".encode()
    return json.loads(call(base, "/upload/image", body, f"multipart/form-data; boundary={mark}"))["name"]


def value(text):
    if text.startswith("@"):
        return pathlib.Path(text[1:]).read_text(encoding="utf-8-sig").strip()
    try:
        parsed = json.loads(text)
        return parsed if isinstance(parsed, (int, float, bool)) else text
    except ValueError:
        return text


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("workflow")
    p.add_argument("out")
    p.add_argument("--set", action="append", default=[], metavar="NODE.INPUT=VALUE")
    p.add_argument("--upload", action="append", default=[], metavar="NODE.INPUT=FILE")
    p.add_argument("--port", type=int, default=8188)
    p.add_argument("--minutes", type=float, default=30)
    a = p.parse_args()
    base = f"http://127.0.0.1:{a.port}"
    graph = json.loads(pathlib.Path(a.workflow).read_text(encoding="utf-8-sig"))
    if "nodes" in graph:
        sys.exit('This workflow was saved for the editor. Save it again with "Export (API)".')
    for item, sent in [(i, False) for i in a.set] + [(i, True) for i in a.upload]:
        where, _, text = item.partition("=")
        node, _, field = where.partition(".")
        if node not in graph or field not in graph[node]["inputs"]:
            sys.exit(f"{where}: the workflow has no such input")
        graph[node]["inputs"][field] = upload(base, text) if sent else value(text)
    job = json.loads(call(base, "/prompt", json.dumps({"prompt": graph}).encode()))["prompt_id"]
    start = time.time()
    while True:
        done = json.loads(call(base, f"/history/{job}")).get(job)
        if done:
            break
        if time.time() - start > a.minutes * 60:
            sys.exit(f"Still running after {a.minutes:g} minutes; look at ComfyUI (job {job})")
        time.sleep(2)
    if done.get("status", {}).get("status_str") == "error":
        sys.exit("ComfyUI failed: " + json.dumps(done["status"].get("messages"))[-1500:])
    out = pathlib.Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    files = [f for node in done["outputs"].values() for kind in node.values() if isinstance(kind, list) for f in kind
             if isinstance(f, dict) and f.get("filename") and f.get("type") == "output"]
    if not files:
        sys.exit("The workflow saved nothing: it needs a node that saves the picture or the video")
    for i, f in enumerate(files):
        target = out.with_name(out.name + (f"_{i + 1}" if len(files) > 1 else "") + pathlib.Path(f["filename"]).suffix)
        target.write_bytes(call(base, "/view?" + urllib.parse.urlencode({k: f.get(k, "") for k in ("filename", "subfolder", "type")})))
        print(target, f"{time.time() - start:.0f} s")


if __name__ == "__main__":
    main()
