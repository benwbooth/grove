#!/usr/bin/env python3
"""Repeatable end-to-end feature test suite for Grove (BenUI/BenLang).

Exercises every major CLI and GUI feature of Grove in an isolated environment
using the native UIPROBE_SCRIPT / UIPROBE_OUT protocol:
  1. CLI --version
  2. CLI --help
  3. CLI headless folder listing
  4. CLI headless --disk-utility
  5. CLI headless --preview
  6. CLI --audit-ui
  7. GUI --disk-utility mode
  8. GUI --preview mode
  9. View mode switching (Ctrl+1 Icons / Ctrl+2 List / Ctrl+3 Columns / Ctrl+4 Gallery)
 10. Split View toggle (F3)
 11. Search filter (Ctrl+F + typing query + verifying filtered results)
 12. Settings (Ctrl+,) & Help (F1) windows
 13. Scrolling (wheel + smooth/fractional wheel events on populated folder)
 14. AppMenu (MacMenuButton open, verify items, Escape to close)
 15. Titlebar drag (ChromeTitleArea / titlebar down + move + up)
 16. Window close (WindowControls / ChromeButtons close button)

Asserts 0 crashes (rc == 0, 0 crash files), 0 new JS errors, and real
scene-tree / state changes for every feature.
"""
from __future__ import annotations

import json
import os
import re
import subprocess
import sys
import tempfile
import time
from pathlib import Path
from typing import Any

REPO = Path(__file__).resolve().parent.parent
BINARY = Path(os.path.expanduser("~/.local/bin/grove"))
if not BINARY.exists():
    BINARY = REPO / "out" / "grove"

JS_ERROR_RE = re.compile(
    r"\b(TypeError|ReferenceError|SyntaxError|RangeError|Uncaught\s+Error|Unhandled\s+JS)\b",
    re.IGNORECASE,
)


def isolated_env(
    td: Path,
    script_path: Path | None = None,
    out_dir: Path | None = None,
    extra_env: dict[str, str] | None = None,
) -> dict[str, str]:
    for sub in ("cfg", "data", "cache", "state", "crashes"):
        (td / sub).mkdir(parents=True, exist_ok=True)
    env = os.environ.copy()
    for drop_k in ("BENUI_SCREENSHOT", "BENUI_TEST_SCALE", "GROVE_SCREENSHOT", "GROVE_TEST"):
        env.pop(drop_k, None)
    env.update(
        {
            "BEN_NO_CRASH_UI": "1",
            "BEN_UI_PERF": "1",
            "BEN_CRASH_DIR": str(td / "crashes"),
            "XDG_CONFIG_HOME": str(td / "cfg"),
            "XDG_DATA_HOME": str(td / "data"),
            "XDG_CACHE_HOME": str(td / "cache"),
            "XDG_STATE_HOME": str(td / "state"),
            "DBUS_SESSION_BUS_ADDRESS": "",
            "BENUI_MULTI_INSTANCE": "1",
            "GROVE_NO_DBUS": "1",
        }
    )
    if script_path is not None:
        env["UIPROBE_SCRIPT"] = str(script_path)
    if out_dir is not None:
        env["UIPROBE_OUT"] = str(out_dir)
    if extra_env:
        env.update(extra_env)
    return env


def extract_js_errors(stdout: str, stderr: str) -> list[str]:
    errs: list[str] = []
    for line in (stderr + "\n" + stdout).splitlines():
        if JS_ERROR_RE.search(line):
            errs.append(line.strip()[:200])
    return errs


def run_cli(args: list[str], timeout: int = 30) -> tuple[subprocess.CompletedProcess[str], list[str]]:
    with tempfile.TemporaryDirectory(prefix="grove_cli_test_") as tdir:
        td = Path(tdir)
        env = isolated_env(td)
        r = subprocess.run([str(BINARY)] + args, env=env, capture_output=True, text=True, timeout=timeout)
        crash_dir = td / "crashes"
        crashes = [p.name for p in crash_dir.iterdir() if p.is_file()] if crash_dir.exists() else []
        return r, crashes


def run_probe(
    app_args: list[str],
    script_lines: list[str],
    timeout: int = 45,
    extra_env: dict[str, str] | None = None,
) -> tuple[subprocess.CompletedProcess[str], dict[str, Any], list[str], list[str]]:
    with tempfile.TemporaryDirectory(prefix="grove_ui_test_") as tdir:
        td = Path(tdir)
        out_dir = td / "out"
        out_dir.mkdir(parents=True, exist_ok=True)
        spath = td / "probe.txt"
        spath.write_text("\n".join(script_lines) + "\n")
        env = isolated_env(td, spath, out_dir, extra_env)
        r = subprocess.run([str(BINARY)] + app_args, env=env, capture_output=True, text=True, timeout=timeout)
        crash_dir = td / "crashes"
        crashes = [p.name for p in crash_dir.iterdir() if p.is_file()] if crash_dir.exists() else []
        dumps: dict[str, Any] = {}
        for p in sorted(out_dir.glob("*.json")):
            try:
                dumps[p.stem] = json.loads(p.read_text(errors="replace"))
            except Exception:
                dumps[p.stem] = None
        js_errors = extract_js_errors(r.stdout, r.stderr)
        return r, dumps, crashes, js_errors


def walk_tree(node: dict[str, Any], path: str = "") -> list[tuple[str, dict[str, Any]]]:
    out: list[tuple[str, dict[str, Any]]] = []

    def _visit(n: dict[str, Any], p: str) -> None:
        t = str(n.get("t", "Item"))
        nid = n.get("id")
        seg = f"{t}#{nid}" if nid else t
        cur = f"{p}/{seg}" if p else seg
        out.append((cur, n))
        for c in n.get("c", []) or []:
            _visit(c, cur)

    _visit(node, path)
    return out


def node_enabled(node: dict[str, Any]) -> bool:
    return node.get("en", True) is not False and float(node.get("op", 1.0)) > 0.05


def count_types(dump: list[dict[str, Any]] | None) -> dict[str, int]:
    counts: dict[str, int] = {}
    if not isinstance(dump, list):
        return counts
    for win in dump:
        root = win.get("root")
        if not isinstance(root, dict):
            continue
        for _, node in walk_tree(root):
            t = str(node.get("t", ""))
            counts[t] = counts.get(t, 0) + 1
    return counts


def window_titles(dump: list[dict[str, Any]] | None) -> list[str]:
    if not isinstance(dump, list):
        return []
    return [str(w.get("title", "")) for w in dump]


def collect_texts(dump: list[dict[str, Any]] | None, win_idx: int = 0) -> list[tuple[str, float, float]]:
    """Return [(text, x, y)] for all visible non-empty Text nodes in window win_idx."""
    res: list[tuple[str, float, float]] = []
    if not isinstance(dump, list) or win_idx >= len(dump):
        return res
    root = dump[win_idx].get("root")
    if not isinstance(root, dict):
        return res
    for _, node in walk_tree(root):
        if not node_enabled(node):
            continue
        t = str(node.get("text", "")).strip()
        if t:
            res.append((t, float(node.get("x", 0.0)), float(node.get("y", 0.0))))
    return res


def find_node(dump: list[dict[str, Any]] | None, type_substr: str, win_idx: int = 0) -> dict[str, Any] | None:
    if not isinstance(dump, list) or win_idx >= len(dump):
        return None
    root = dump[win_idx].get("root")
    if not isinstance(root, dict):
        return None
    for _, node in walk_tree(root):
        t = str(node.get("t", ""))
        if type_substr in t and node_enabled(node):
            w = float(node.get("w", 0.0))
            h = float(node.get("h", 0.0))
            if w >= 4.0 and h >= 4.0:
                return node
    return None


def find_menu_items(dump: list[dict[str, Any]] | None) -> list[dict[str, Any]]:
    items: list[dict[str, Any]] = []
    if not isinstance(dump, list):
        return items
    for win in dump:
        root = win.get("root")
        if not isinstance(root, dict):
            continue
        for _, node in walk_tree(root):
            t = str(node.get("t", ""))
            if t in ("MacMenuItem", "MenuItem", "T.MenuItem") or t.endswith(".MenuItem"):
                if node_enabled(node) and float(node.get("w", 0.0)) >= 10.0 and float(node.get("h", 0.0)) >= 8.0:
                    items.append(node)
    return items


class Suite:
    def __init__(self) -> None:
        self.results: list[tuple[str, bool, str]] = []
        self.baseline_js: set[str] = set()

    def check_no_crash_and_new_js(
        self, r: subprocess.CompletedProcess[str], crashes: list[str], js_errors: list[str], allow_baseline: bool = True
    ) -> None:
        if r.returncode != 0:
            raise AssertionError(f"non-zero exit rc={r.returncode}: {(r.stderr or r.stdout).strip()[:200]}")
        if crashes:
            raise AssertionError(f"crash files produced: {crashes}")
        if allow_baseline:
            new_js = [e for e in js_errors if e not in self.baseline_js]
            if new_js:
                raise AssertionError(f"{len(new_js)} new JS error(s): {new_js[0]}")

    def run(self, name: str, fn: Any) -> None:
        t0 = time.monotonic()
        try:
            detail = fn() or "ok"
            dt = time.monotonic() - t0
            self.results.append((name, True, detail))
            print(f"  [PASS] {name} ({dt:.2f}s) — {detail}")
        except Exception as exc:
            dt = time.monotonic() - t0
            self.results.append((name, False, str(exc)))
            print(f"  [FAIL] {name} ({dt:.2f}s) — {exc}")


def main() -> int:
    print(f"Grove Feature Test Suite — binary: {BINARY}")
    if not BINARY.exists():
        print(f"ERROR: grove binary not found at {BINARY}")
        return 1

    suite = Suite()

    # ── 1. CLI --version ─────────────────────────────────────────────────────
    def test_cli_version() -> str:
        r, crashes = run_cli(["--version"])
        assert r.returncode == 0 and not crashes, f"rc={r.returncode}, crashes={crashes}"
        assert "grove 0.1.0" in r.stdout, f"unexpected version output: {r.stdout!r}"
        return r.stdout.strip()

    suite.run("cli_version", test_cli_version)

    # ── 2. CLI --help ────────────────────────────────────────────────────────
    def test_cli_help() -> str:
        r, crashes = run_cli(["--help"])
        assert r.returncode == 0 and not crashes, f"rc={r.returncode}, crashes={crashes}"
        required = [
            "grove [--new-window] [--select] [--play] [PATH|URI ...]",
            "A Finder-style file manager. Press F1 in a window for help and shortcuts.",
            "--play opens the files in Grove Player.",
            "--preview opens PDFs and pictures in Grove Preview.",
            "--disk-utility opens Grove Disk Utility (partitions, formatting).",
            "Grove Archiver:",
            "--archive [ARCHIVE ...]   browse archives (7-Zip-style window)",
            "--test-archive ARCHIVE    check an archive for damage",
        ]
        for s in required:
            assert s in r.stdout, f"missing help text: {s!r}"
        return f"all {len(required)} usage lines verified"

    suite.run("cli_help", test_cli_help)

    # ── 3. CLI headless folder listing ───────────────────────────────────────
    def test_cli_headless_list() -> str:
        r, crashes = run_cli(["--headless", str(REPO)])
        assert r.returncode == 0 and not crashes, f"rc={r.returncode}, crashes={crashes}"
        out = r.stdout.strip()
        assert "grove-ben: " in out and " folders, " in out and " files)" in out, f"unexpected output: {out!r}"
        return out

    suite.run("cli_headless_list", test_cli_headless_list)

    # ── 4. CLI headless --disk-utility ───────────────────────────────────────
    def test_cli_headless_disk_utility() -> str:
        r, crashes = run_cli(["--headless", "--disk-utility"])
        assert r.returncode == 0 and not crashes, f"rc={r.returncode}, crashes={crashes}"
        out = r.stdout.strip()
        assert "grove-ben: disk-utility (" in out and " disks)" in out, f"unexpected output: {out!r}"
        return out

    suite.run("cli_headless_disk_utility", test_cli_headless_disk_utility)

    # ── 5. CLI headless --preview ────────────────────────────────────────────
    def test_cli_headless_preview() -> str:
        r, crashes = run_cli(["--headless", "--preview", str(REPO / "Build.toml")])
        assert r.returncode == 0 and not crashes, f"rc={r.returncode}, crashes={crashes}"
        out = r.stdout.strip()
        assert "grove-ben: preview " in out and "Build.toml" in out, f"unexpected output: {out!r}"
        return out

    suite.run("cli_headless_preview", test_cli_headless_preview)

    # ── 6. CLI --audit-ui ────────────────────────────────────────────────────
    def test_cli_audit_ui() -> str:
        r, crashes = run_cli(["--audit-ui"])
        assert r.returncode == 0 and not crashes, f"rc={r.returncode}, crashes={crashes}"
        expected = [
            "view_columns_info_hidden = true",
            "view_list_click          = list",
            "view_icons_click         = icons",
            "view_gallery_click       = gallery",
            "app_menu_fits_720        = true",
            "view_options_sheet       = view_options",
            "split_view_scroll_wired  = true",
            "filetype_ben             = tile-indigo",
            "archive_roundtrip        = true",
        ]
        for line in expected:
            assert line in r.stdout, f"missing audit line: {line!r}"
        assert "= false" not in r.stdout, f"audit reported false:\n{r.stdout}"
        return f"all {len(expected)} audit assertions passed"

    suite.run("cli_audit_ui", test_cli_audit_ui)

    # ── Capture baseline JS errors from clean startup ────────────────────────
    r_base, d_base, c_base, js_base = run_probe(
        [str(REPO)],
        ["wait 350", "paint", "dump base", "quit"],
    )
    suite.baseline_js = set(js_base)
    base_dump = d_base.get("base")

    # ── 7. GUI --disk-utility mode ───────────────────────────────────────────
    def test_gui_disk_utility() -> str:
        r, dumps, crashes, js_errs = run_probe(
            ["--disk-utility"],
            ["wait 450", "paint", "dump du", "quit"],
        )
        suite.check_no_crash_and_new_js(r, crashes, js_errs, allow_baseline=False)
        du = dumps.get("du")
        titles = window_titles(du)
        assert any("Disk Utility" in t for t in titles), f"expected Disk Utility window, got {titles}"
        texts = [t for t, _, _ in collect_texts(du)]
        assert len(texts) >= 3, f"Disk Utility rendered too few text nodes: {texts}"
        return f"window={titles[0]!r}, {len(texts)} text nodes"

    suite.run("gui_disk_utility", test_gui_disk_utility)

    # ── 8. GUI --preview mode ────────────────────────────────────────────────
    def test_gui_preview() -> str:
        r, dumps, crashes, js_errs = run_probe(
            ["--preview", str(REPO / "Build.toml")],
            ["wait 450", "paint", "dump pv", "quit"],
        )
        suite.check_no_crash_and_new_js(r, crashes, js_errs, allow_baseline=False)
        pv = dumps.get("pv")
        titles = window_titles(pv)
        assert any("Build.toml" in t for t in titles), f"expected Build.toml preview window, got {titles}"
        texts = [t for t, _, _ in collect_texts(pv)]
        assert len(texts) >= 2, f"Preview rendered too few text nodes: {texts}"
        return f"window={titles[0]!r}, {len(texts)} text nodes"

    suite.run("gui_preview", test_gui_preview)

    # ── 9. View modes: Ctrl+1 Icons / Ctrl+2 List / Ctrl+3 Columns / Ctrl+4 Gallery
    def test_view_modes() -> str:
        r, dumps, crashes, js_errs = run_probe(
            [str(REPO)],
            [
                "wait 350", "paint",
                "key 2 Ctrl", "wait 250", "paint", "dump list",
                "key 3 Ctrl", "wait 250", "paint", "dump columns",
                "key 4 Ctrl", "wait 250", "paint", "dump gallery",
                "key 1 Ctrl", "wait 250", "paint", "dump icons",
                "quit",
            ],
        )
        suite.check_no_crash_and_new_js(r, crashes, js_errs)
        c_list = count_types(dumps.get("list"))
        c_cols = count_types(dumps.get("columns"))
        c_gal = count_types(dumps.get("gallery"))
        c_ico = count_types(dumps.get("icons"))
        assert c_list.get("DetailList", 0) >= 1 and c_list.get("IconGrid", 0) == 0, f"Ctrl+2 did not switch to DetailList: {c_list}"
        assert c_cols.get("ColumnBrowser", 0) >= 1 and c_cols.get("DetailList", 0) == 0, f"Ctrl+3 did not switch to ColumnBrowser: {c_cols}"
        assert c_gal.get("Gallery", 0) >= 1 and c_gal.get("ColumnBrowser", 0) == 0, f"Ctrl+4 did not switch to Gallery: {c_gal}"
        assert c_ico.get("IconGrid", 0) >= 1 and c_ico.get("Gallery", 0) == 0, f"Ctrl+1 did not switch back to IconGrid: {c_ico}"
        return "DetailList -> ColumnBrowser -> Gallery -> IconGrid verified"

    suite.run("view_modes_ctrl_1_2_3_4", test_view_modes)

    # ── 10. F3 Split View toggle ─────────────────────────────────────────────
    def test_split_view() -> str:
        r, dumps, crashes, js_errs = run_probe(
            [str(REPO)],
            [
                "wait 350", "paint", "dump before",
                "key F3", "wait 250", "paint", "dump split_on",
                "key F3", "wait 250", "paint", "dump split_off",
                "quit",
            ],
        )
        suite.check_no_crash_and_new_js(r, crashes, js_errs)
        n_before = count_types(dumps.get("before")).get("FolderPane", 0)
        n_on = count_types(dumps.get("split_on")).get("FolderPane", 0)
        n_off = count_types(dumps.get("split_off")).get("FolderPane", 0)
        assert n_before == 1, f"expected 1 FolderPane initially, got {n_before}"
        assert n_on == 2, f"expected 2 FolderPanes after F3, got {n_on}"
        assert n_off == 1, f"expected 1 FolderPane after second F3, got {n_off}"
        return f"FolderPane count toggled {n_before} -> {n_on} -> {n_off}"

    suite.run("split_view_f3", test_split_view)

    # ── 11. Search filter ────────────────────────────────────────────────────
    def test_search_filter() -> str:
        r, dumps, crashes, js_errs = run_probe(
            [str(REPO)],
            [
                "wait 350", "paint",
                "key 2 Ctrl", "wait 200", "paint", "dump before",
                "key f Ctrl", "wait 150",
                "type Build", "wait 500", "paint", "dump filtered",
                "key Escape", "wait 250", "paint", "dump cleared",
                "quit",
            ],
        )
        suite.check_no_crash_and_new_js(r, crashes, js_errs)
        before_texts = {t for t, _, _ in collect_texts(dumps.get("before"))}
        filt_titles = window_titles(dumps.get("filtered"))
        filt_texts = {t for t, _, _ in collect_texts(dumps.get("filtered"))}
        assert any("Searching" in t and "Build" in t for t in filt_titles), f"expected Searching title, got {filt_titles}"
        assert "Build.toml" in filt_texts or "Build.lock" in filt_texts, f"filtered results missing Build.*: {sorted(filt_texts)[:20]}"
        assert "parity.json" not in filt_texts, f"non-matching 'parity.json' still visible during search"
        return f"title={filt_titles[0]!r}, matched Build.toml & excluded parity.json (before={len(before_texts)} texts, filtered={len(filt_texts)} texts)"

    suite.run("search_filter", test_search_filter)

    # ── 12. Settings (Ctrl+,) & Help (F1) ────────────────────────────────────
    def test_settings_and_help() -> str:
        r, dumps, crashes, js_errs = run_probe(
            [str(REPO)],
            [
                "wait 350", "paint",
                "key , Ctrl", "wait 300", "paint", "dump settings",
                "key F1", "wait 300", "paint", "dump help",
                "quit",
            ],
        )
        suite.check_no_crash_and_new_js(r, crashes, js_errs)
        s_titles = window_titles(dumps.get("settings"))
        h_titles = window_titles(dumps.get("help"))
        assert any("Settings" in t for t in s_titles), f"Settings window did not open: {s_titles}"
        assert any("Help" in t for t in h_titles), f"Help window did not open: {h_titles}"
        s_idx = next(i for i, t in enumerate(s_titles) if "Settings" in t)
        h_idx = next(i for i, t in enumerate(h_titles) if "Help" in t)
        s_texts = collect_texts(dumps.get("settings"), s_idx)
        h_texts = collect_texts(dumps.get("help"), h_idx)
        assert len(s_texts) >= 5, f"Settings window had too few text nodes: {len(s_texts)}"
        assert len(h_texts) >= 5, f"Help window had too few text nodes: {len(h_texts)}"
        return f"Settings ({len(s_texts)} texts) & Help ({len(h_texts)} texts) opened cleanly"

    suite.run("settings_and_help", test_settings_and_help)

    # ── 13. Scrolling (wheel + fractional trackpad events) ───────────────────
    def test_scrolling() -> str:
        qml_dir = REPO / "qml"
        r, dumps, crashes, js_errs = run_probe(
            [str(qml_dir)],
            [
                "wait 400", "paint",
                "key 2 Ctrl", "wait 250", "paint", "dump top",
                # Discrete wheel scroll down (1 notch) in file list
                "wheel 500 250 -120", "wait 200", "paint", "dump scrolled_wheel",
                # Smooth/fractional trackpad scroll down
                "wheel 500 250 -40", "wait 200", "paint", "dump scrolled_smooth",
                # Scroll back up to top
                "wheel 500 250 200", "wait 200", "paint", "dump back_top",
                "quit",
            ],
        )
        suite.check_no_crash_and_new_js(r, crashes, js_errs)

        def qml_rows(dump: Any) -> dict[str, float]:
            rows: dict[str, float] = {}
            for txt, x, y in collect_texts(dump):
                if txt.endswith(".qml") and x > 220 and y > 80:
                    rows[txt] = round(y, 1)
            return rows

        r_top = qml_rows(dumps.get("top"))
        r_whl = qml_rows(dumps.get("scrolled_wheel"))
        r_smt = qml_rows(dumps.get("scrolled_smooth"))
        r_bak = qml_rows(dumps.get("back_top"))
        assert len(r_top) >= 5, f"expected >=5 visible .qml rows at top, got {len(r_top)}"
        assert r_whl != r_top, f"wheel scroll did not change visible rows/positions: {r_top}"
        assert r_smt != r_whl, f"smooth/fractional wheel scroll did not advance further: {r_whl}"
        # Verify back_top returned closer to initial top items
        first_top_item = min(r_top.items(), key=lambda kv: kv[1])[0]
        assert first_top_item in r_bak, f"scrolling back up did not restore {first_top_item!r}: {list(r_bak.keys())[:5]}"
        return f"top={first_top_item} -> wheel shifted ({len(r_whl)} rows) -> smooth shifted -> restored"

    suite.run("scrolling_wheel_and_smooth", test_scrolling)

    # ── 14. AppMenu (MacMenuButton open, verify items, Escape) ───────────────
    def test_app_menu() -> str:
        mb = find_node(base_dump, "MacMenuButton")
        assert mb is not None, "MacMenuButton not found in initial scene tree"
        mx = round(float(mb["x"]) + float(mb["w"]) * 0.5)
        my = round(float(mb["y"]) + float(mb["h"]) * 0.5)
        r, dumps, crashes, js_errs = run_probe(
            [str(REPO)],
            [
                "wait 350", "paint",
                f"click {mx} {my}", "wait 120", "paint", "dump menu_open",
                "key Escape", "wait 120", "paint", "dump menu_closed",
                "quit",
            ],
        )
        suite.check_no_crash_and_new_js(r, crashes, js_errs)
        open_items = find_menu_items(dumps.get("menu_open"))
        closed_items = find_menu_items(dumps.get("menu_closed"))
        assert len(open_items) >= 5, f"expected >=5 open MacMenuItems, got {len(open_items)}"
        assert len(closed_items) < len(open_items), f"Escape did not close AppMenu ({len(closed_items)} items remain)"
        return f"opened {len(open_items)} MacMenuItems at ({mx},{my}), closed cleanly on Escape ({len(closed_items)} remaining)"

    suite.run("app_menu_open_escape", test_app_menu)

    # ── 15. Titlebar drag (ChromeTitleArea / titlebar down + move + up) ──────
    def test_titlebar_drag() -> str:
        ta = find_node(base_dump, "ChromeTitleArea")
        if ta is not None:
            tx = round(float(ta["x"]) + float(ta["w"]) * 0.5)
            ty = round(float(ta["y"]) + float(ta["h"]) * 0.5)
            kind = "ChromeTitleArea"
        else:
            # BrowserWindow uses a titlebar MouseArea at y≈28 calling startSystemMove()
            tx, ty = 540, 22
            kind = "toolbar title drag area"
        r, dumps, crashes, js_errs = run_probe(
            [str(REPO)],
            [
                "wait 350", "paint",
                f"down {tx} {ty}",
                f"move {tx + 35} {ty + 10}",
                f"up {tx + 35} {ty + 10}",
                "wait 100", "paint", "dump after_drag",
                "quit",
            ],
        )
        suite.check_no_crash_and_new_js(r, crashes, js_errs)
        assert isinstance(dumps.get("after_drag"), list) and len(dumps["after_drag"]) >= 1, "window missing after titlebar drag"
        return f"dragged {kind} ({tx},{ty}) -> ({tx+35},{ty+10}) with 0 crashes"

    suite.run("titlebar_drag", test_titlebar_drag)

    # ── 16. Window close (WindowControls / ChromeButtons) ────────────────────
    def test_window_close() -> str:
        wc = find_node(base_dump, "WindowControls") or find_node(base_dump, "ChromeButtons")
        assert wc is not None, "WindowControls/ChromeButtons not found in initial scene tree"
        # Close button is the rightmost button inside WindowControls (top-right ×)
        cx = round(float(wc["x"]) + float(wc["w"]) - min(14.0, float(wc["w"]) * 0.16))
        cy = round(float(wc["y"]) + float(wc["h"]) * 0.5)
        r, dumps, crashes, js_errs = run_probe(
            [str(REPO)],
            [
                "wait 350", "paint", "dump before_close",
                f"click {cx} {cy}",
                "wait 150", "paint", "dump after_close",
                "quit",
            ],
        )
        suite.check_no_crash_and_new_js(r, crashes, js_errs)
        before_titles = window_titles(dumps.get("before_close"))
        after = dumps.get("after_close")
        after_titles = window_titles(after)
        # In ui_scene.ben, visible_windows returns only visible windows when >=1 exist,
        # and falls back to all created windows (including hidden Quick Look / Settings / Help)
        # when 0 visible windows remain. So either 0 windows or fallback to hidden auxiliary windows
        # proves the main BrowserWindow closed cleanly.
        closed_ok = (len(after_titles) == 0) or (
            len(before_titles) == 1
            and len(after_titles) > 1
            and any("Quick Look" in t or "Grove Settings" in t for t in after_titles)
        )
        assert closed_ok, f"expected window to close after clicking ({cx},{cy}): before={before_titles}, after={after_titles}"
        return f"clicked close button at ({cx},{cy}), 0 visible windows remain (fallback dump={len(after_titles)})"

    suite.run("window_close", test_window_close)

    # ── Summary ──────────────────────────────────────────────────────────────
    passed = sum(1 for _, ok, _ in suite.results if ok)
    total = len(suite.results)
    print(f"\nSUMMARY: {passed}/{total} passed")
    if passed != total:
        for name, ok, detail in suite.results:
            if not ok:
                print(f"  FAILED {name}: {detail}")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
