#!/usr/bin/env bash
# Run after `nix develop` has prepared .qt-env (no Grove process or real settings).
set -euo pipefail
cd "$(dirname "$0")/.."
test_dir=$(mktemp -d)
trap 'rm -rf "$test_dir"' EXIT
cp qml/*.qml "$test_dir/"
cp scripts/tests/tst_list_columns.qml "$test_dir/"
printf '%s\n' 'singleton Theme 1.0 Theme.qml' 'singleton Help 1.0 Help.qml' 'singleton Async 1.0 Async.qml' > "$test_dir/qmldir"
QT_QPA_PLATFORM=offscreen .qt-env/bin/qmltestrunner -input "$test_dir" -import "$PWD/.qt-env/lib/qt-6/qml"
