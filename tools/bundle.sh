#!/bin/bash
# Makes OUTDIR/BreadBox.app from a built binary, and signs it.
#
#   blood build --release app.main -o build/breadbox
#   tools/bundle.sh build/breadbox OUTDIR
#
# SIGN_IDENTITY is the certificate to sign with, as `security find-identity -v -p codesigning` shows it.
# Without it the app is signed for this Mac only (ad hoc). `tools/release.sh` makes the public download.
# A BreadBox.app already in OUTDIR is replaced. Anything else with that name is left alone.
# Use an OUTDIR that iCloud Drive doesn't sync, such as ~/Applications: codesign refuses the marks it leaves.
set -euo pipefail
unset CDPATH

die() { echo "bundle.sh: $*" >&2; exit 1; }

[[ $# -eq 2 ]] || die "usage: tools/bundle.sh BINARY OUTDIR"
root=$(cd "$(dirname "$0")/.." && pwd -P)
binary=$1
bundle_id=app.breadbox.BreadBox
sign=(codesign --force --sign "${SIGN_IDENTITY:--}")
# Apple only notarizes apps with the hardened runtime and a signed time.
[[ -z ${SIGN_IDENTITY:-} ]] || sign+=(--options runtime --timestamp)
[[ -f $binary ]] || die "no such file: $binary"
file -b "$binary" | grep -q '^Mach-O .*executable arm64' || die "not a program for Apple Silicon Macs: $binary"
version=$(sed -nE 's/^[[:space:]]*version:[[:space:]]*"([^"]*)".*/\1/p' "$root/app/package.blood" | head -1)
[[ $version =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]] || die "app/package.blood needs a version like \"1.2.3\", found \"$version\""
for file in LICENSE THIRD-PARTY.md tools/icon/BreadBox.icns; do
    [[ -s $root/$file ]] || die "missing file: $file"
done

mkdir -p "$2"
final=$(cd "$2" && pwd -P)/BreadBox.app
if [[ -e $final || -L $final ]]; then
    found=$(plutil -extract CFBundleIdentifier raw -o - "$final/Contents/Info.plist" 2>/dev/null) || found="no bundle id"
    [[ ! -L $final && $found == "$bundle_id" ]] || die "refusing to replace $final: it is not BreadBox ($found)"
fi

# Built beside the old app and swapped in at the end, so a failure keeps the old one.
work=$(mktemp -d "${final%/*}/.breadbox-bundle.XXXXXX")
cleanup() {
    if [[ -d $work/old && ! -e $final ]]; then mv "$work/old" "$final"; fi
    rm -rf "$work"
}
trap cleanup EXIT
app=$work/new
mkdir -p "$app/Contents/MacOS" "$app/Contents/Resources"
cat > "$app/Contents/Info.plist" <<PLIST
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleDevelopmentRegion</key><string>en</string>
    <key>CFBundleExecutable</key><string>BreadBox</string>
    <key>CFBundleIconFile</key><string>BreadBox</string>
    <key>CFBundleIdentifier</key><string>$bundle_id</string>
    <key>CFBundleInfoDictionaryVersion</key><string>6.0</string>
    <key>CFBundleName</key><string>BreadBox</string>
    <key>CFBundlePackageType</key><string>APPL</string>
    <key>CFBundleShortVersionString</key><string>$version</string>
    <key>CFBundleSupportedPlatforms</key><array><string>MacOSX</string></array>
    <key>CFBundleVersion</key><string>$version</string>
    <key>LSApplicationCategoryType</key><string>public.app-category.developer-tools</string>
    <key>LSMinimumSystemVersion</key><string>15.0</string>
    <key>NSHighResolutionCapable</key><true/>
    <key>NSHumanReadableCopyright</key><string>Copyright (c) 2026 The BreadBox authors. MIT License.</string>
    <key>NSPrincipalClass</key><string>NSApplication</string>
</dict>
</plist>
PLIST
plutil -lint -s "$app/Contents/Info.plist"
# -X leaves extended attributes behind. codesign rejects some of them.
cp -X "$root/tools/icon/BreadBox.icns" "$root/LICENSE" "$root/THIRD-PARTY.md" "$app/Contents/Resources/"
cp -X "$binary" "$app/Contents/MacOS/BreadBox"
chmod 755 "$app/Contents/MacOS/BreadBox"
"${sign[@]}" "$app"
codesign --verify --strict "$app"
if [[ -e $final ]]; then mv "$final" "$work/old"; fi
mv "$app" "$final"
echo "made $final"
