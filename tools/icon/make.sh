#!/bin/bash
# Makes the icon again from icon.svg: BreadBox.icns for the app and icon.png for the README.
# Needs Apple's command line tools. Run it after changing icon.svg.
set -euo pipefail
unset CDPATH
cd "$(dirname "$0")"

work=$(mktemp -d "${TMPDIR:-/tmp}/breadbox-icon.XXXXXX")
trap 'rm -rf "$work"' EXIT

mkdir "$work/BreadBox.iconset"
swiftc -o "$work/make-icon" make-icon.swift
"$work/make-icon" icon.svg "$work/BreadBox.iconset"
iconutil -c icns -o BreadBox.icns "$work/BreadBox.iconset"
cp "$work/BreadBox.iconset/icon_128x128@2x.png" icon.png
