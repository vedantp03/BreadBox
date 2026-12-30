#!/bin/bash
# Makes OUTDIR/Cochlea.app from a built binary, signed for this Mac only.
#
#   blood build app.main -o build/cochlea
#   tools/bundle.sh build/cochlea OUTDIR
#
# A Cochlea.app already in OUTDIR is replaced. Anything else with that name is left alone.
# Use an OUTDIR that iCloud Drive doesn't sync, such as ~/Applications: codesign refuses the marks it leaves.
set -euo pipefail
unset CDPATH

die() { echo "bundle.sh: $*" >&2; exit 1; }

[[ $# -eq 2 ]] || die "usage: tools/bundle.sh BINARY OUTDIR"
root=$(cd "$(dirname "$0")/.." && pwd -P)
binary=$1
bundle_id=app.cochlea.Cochlea
[[ -f $binary ]] || die "no such file: $binary"
file -b "$binary" | grep -q '^Mach-O .*executable arm64' || die "not a program for Apple Silicon Macs: $binary"
version=$(sed -nE 's/^[[:space:]]*version:[[:space:]]*"([^"]*)".*/\1/p' "$root/app/package.blood" | head -1)
[[ $version =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]] || die "app/package.blood needs a version like \"1.2.3\", found \"$version\""

mkdir -p "$2"
final=$(cd "$2" && pwd -P)/Cochlea.app
if [[ -e $final || -L $final ]]; then
    found=$(plutil -extract CFBundleIdentifier raw -o - "$final/Contents/Info.plist" 2>/dev/null) || found="no bundle id"
    [[ ! -L $final && $found == "$bundle_id" ]] || die "refusing to replace $final: it is not Cochlea ($found)"
fi

# Built beside the old app and swapped in at the end, so a failure keeps the old one.
work=$(mktemp -d "${final%/*}/.cochlea-bundle.XXXXXX")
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
    <key>CFBundleExecutable</key><string>Cochlea</string>
    <key>CFBundleIdentifier</key><string>$bundle_id</string>
    <key>CFBundleInfoDictionaryVersion</key><string>6.0</string>
    <key>CFBundleName</key><string>Cochlea</string>
    <key>CFBundlePackageType</key><string>APPL</string>
    <key>CFBundleShortVersionString</key><string>$version</string>
    <key>CFBundleVersion</key><string>$version</string>
    <key>LSApplicationCategoryType</key><string>public.app-category.developer-tools</string>
    <key>LSMinimumSystemVersion</key><string>15.0</string>
    <key>NSHighResolutionCapable</key><true/>
    <key>NSPrincipalClass</key><string>NSApplication</string>
</dict>
</plist>
PLIST
plutil -lint -s "$app/Contents/Info.plist"
cp -X "$root/firmware/blink/blink.bin" "$app/Contents/Resources/"
cp -X "$binary" "$app/Contents/MacOS/Cochlea"
chmod 755 "$app/Contents/MacOS/Cochlea"
codesign --force --sign - "$app"
codesign --verify --strict "$app"
if [[ -e $final ]]; then mv "$final" "$work/old"; fi
mv "$app" "$final"
echo "made $final"
