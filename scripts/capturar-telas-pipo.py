#!/usr/bin/env python3
"""Captura menu, partida e pausa do Pipo em Chromium com entrada local simulada."""
import base64
import json
import pathlib
import shutil
import subprocess
import time
import urllib.error
import urllib.request

ROOT = pathlib.Path(__file__).resolve().parents[1]
OUT = ROOT / "docs/evidencias/2026-11-19-pipo"
OUT.mkdir(parents=True, exist_ok=True)
driver_bin = shutil.which("chromedriver")
if not driver_bin:
    raise SystemExit("Instale/aponte chromedriver para capturar as telas.")

driver = subprocess.Popen(
    [driver_bin, "--port=9515", "--allowed-ips=127.0.0.1"],
    stdout=subprocess.DEVNULL,
    stderr=subprocess.DEVNULL,
)
base = "http://127.0.0.1:9515"

def request(method, path, payload=None):
    data = None if payload is None else json.dumps(payload).encode()
    req = urllib.request.Request(
        base + path, data=data, method=method,
        headers={"Content-Type": "application/json"} if data else {},
    )
    with urllib.request.urlopen(req, timeout=10) as response:
        return json.loads(response.read())

def capture(session, filename):
    result = request("GET", f"/session/{session}/screenshot")
    (OUT / filename).write_bytes(base64.b64decode(result["value"]))

session = None
try:
    for _ in range(50):
        try:
            request("GET", "/status")
            break
        except (OSError, urllib.error.URLError):
            time.sleep(.1)
    created = request("POST", "/session", {
        "capabilities": {"alwaysMatch": {
            "browserName": "chrome",
            "goog:chromeOptions": {"args": [
                "--headless=new", "--no-sandbox", "--disable-gpu",
                "--disable-dev-shm-usage", "--hide-scrollbars",
                "--window-size=1280,1500",
            ]},
        }},
    })
    session = created["value"]["sessionId"]
    request("POST", f"/session/{session}/url", {"url": (ROOT / "pipo-entrega-gelada-final.html").as_uri()})
    time.sleep(.8)
    capture(session, "pipo-menu-local.png")

    request("POST", f"/session/{session}/execute/sync", {
        "script": "document.querySelector('[data-mode=calm]').click(); return true;",
        "args": [],
    })
    time.sleep(4)
    capture(session, "pipo-gameplay-local.png")

    request("POST", f"/session/{session}/execute/sync", {
        "script": "document.getElementById('menuBtn').click(); return true;",
        "args": [],
    })
    time.sleep(.4)
    capture(session, "pipo-pausa-local.png")
    print("Capturas geradas em docs/evidencias/2026-11-19-pipo/ (entrada simulada local).")
finally:
    if session:
        try:
            request("DELETE", f"/session/{session}")
        except Exception:
            pass
    driver.terminate()
    try:
        driver.wait(timeout=3)
    except subprocess.TimeoutExpired:
        driver.kill()
