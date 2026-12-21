import ctypes
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time

PROJECT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MAC_FILES = os.path.abspath(os.path.join(PROJECT, "..", "..", "mac-native-data"))
ROBLOX = "/Applications/Roblox.app/Contents/MacOS/RobloxPlayer"
WINDOW_TITLE = "RobloxTest"
SHARED_FOLDERS = ["Applications", "Library", "System", "etc", "tmp", "usr", "var"]
WM_SETFOCUS, WM_MOUSEMOVE, WM_LBUTTONDOWN, WM_LBUTTONUP = (7, 512, 513, 514)
user32 = ctypes.windll.user32
user32.FindWindowW.restype = ctypes.c_void_p


def make_empty_profile(folder):
    root = os.path.join(folder, "root")
    os.makedirs(os.path.join(root, "Users", "player"))
    for name in SHARED_FOLDERS:
        subprocess.run(
            ["cmd", "/c", "mklink", "/J", os.path.join(root, name), os.path.join(MAC_FILES, "root", name)],
            check=True,
            capture_output=True,
        )
    shutil.copy(os.path.join(MAC_FILES, "root", ".links.tsv"), root)
    return root


def remove_profile(folder):
    for name in SHARED_FOLDERS:
        link = os.path.join(folder, "root", name)
        if os.path.exists(link):
            os.rmdir(link)
    shutil.rmtree(folder)


def start_app(root, log_path):
    environment = dict(os.environ, ROBLOX_BACKGROUND_TEST="1", ROBLOX_WINDOW_TITLE=WINDOW_TITLE)
    command = [
        os.path.join(PROJECT, "build", "RobloxTest.exe"),
        "--root",
        root,
        "--cache",
        os.path.join(MAC_FILES, "dyld-mini", "dyld_shared_cache_x86_64h"),
        "--data",
        os.path.join(PROJECT, "data"),
        ROBLOX,
    ]
    with open(log_path, "wb") as log:
        return subprocess.Popen(command, stdout=log, stderr=log, env=environment, creationflags=134217728)


def read_log(log_path):
    with open(log_path, encoding="utf8", errors="replace") as log:
        return log.read()


def wait_for(condition, seconds):
    end = time.time() + seconds
    while time.time() < end:
        if condition():
            return True
        time.sleep(0.2)
    return False


def click(window, x, y):
    position = y << 16 | x
    for message, button in ((WM_MOUSEMOVE, 0), (WM_LBUTTONDOWN, 1), (WM_LBUTTONUP, 0)):
        user32.PostMessageW(ctypes.c_void_p(window), message, button, position)
        time.sleep(0.1)


def check(name, passed):
    print("ok    " if passed else "FAILED", name, flush=True)
    return passed


def run_checks(app, log_path):
    results = [check("first frame", wait_for(lambda: "first frame" in read_log(log_path), 40))]
    if not results[0]:
        return results
    time.sleep(3)
    window = user32.FindWindowW("macload", WINDOW_TITLE)
    size = (ctypes.c_long * 4)()
    user32.GetClientRect(ctypes.c_void_p(window), size)
    right, bottom = (size[2] - 1, size[3] - 1)
    user32.PostMessageW(ctypes.c_void_p(window), WM_SETFOCUS, 0, 0)
    for x, y in (
        (right, bottom // 2),
        (0, bottom // 2),
        (right // 2, bottom),
        (right, bottom),
        (right // 2, 0),
    ):
        click(window, x, y)
        released = f"input: type 2 at {x},{y} "
        results.append(
            check(f"click at the edge {x},{y}", wait_for(lambda: released in read_log(log_path), 3))
        )
    count_reports = lambda: len(re.findall("speed: \\d+ fps", read_log(log_path)))
    before = count_reports()
    results.append(check("still drawing", wait_for(lambda: count_reports() > before, 8)))
    results.append(check("no crash", app.poll() is None and "process crashed" not in read_log(log_path)))
    return results


def main():
    folder = tempfile.mkdtemp(prefix="mac-roblox-test-")
    log_path = os.path.join(folder, "test.log")
    app = None
    try:
        app = start_app(make_empty_profile(folder), log_path)
        results = run_checks(app, log_path)
    finally:
        if app:
            app.kill()
            app.wait()
            shutil.copy(log_path, os.path.join(PROJECT, "build", "test.log"))
        remove_profile(folder)
    sys.exit(0 if all(results) else 1)


if __name__ == "__main__":
    main()
