#!/bin/bash
# Makes the public download: builds the app, signs it, has Apple check it (notarization) and zips it.
#
#   SIGN_IDENTITY=... NOTARY_PROFILE=... tools/release.sh
#
# SIGN_IDENTITY   a "Developer ID Application" certificate, see `security find-identity -v -p codesigning`
# NOTARY_PROFILE  a name saved with `xcrun notarytool store-credentials NAME`
#
# Writes build/release/BreadBox.zip and build/release/SHA256SUMS.txt. It uploads the app to Apple, and
# publishes nothing.
set -euo pipefail
unset CDPATH

die() { echo "release.sh: $*" >&2; exit 1; }

[[ $# -eq 0 ]] || die "usage: SIGN_IDENTITY=... NOTARY_PROFILE=... tools/release.sh"
[[ -n ${SIGN_IDENTITY:-} && -n ${NOTARY_PROFILE:-} ]] || die "set SIGN_IDENTITY and NOTARY_PROFILE"
cd "$(dirname "$0")/.."
[[ -z $(git status --porcelain) ]] || die "commit your changes first, so that the release is what the repository says"

out=build/release
work=$(mktemp -d "${TMPDIR:-/tmp}/breadbox-release.XXXXXX")
trap 'rm -rf "$work"' EXIT
mkdir -p "$out"
rm -f "$out/BreadBox.zip" "$out/SHA256SUMS.txt"

blood build --release app.main -o build/breadbox
SIGN_IDENTITY=$SIGN_IDENTITY tools/bundle.sh build/breadbox "$work"

# ditto keeps what a signature needs, which `zip` doesn't.
ditto -c -k --keepParent "$work/BreadBox.app" "$work/upload.zip"
xcrun notarytool submit "$work/upload.zip" --keychain-profile "$NOTARY_PROFILE" --wait --timeout 30m | tee "$work/answer.txt"
grep -q 'status: Accepted' "$work/answer.txt" || die "Apple did not accept the app. \`xcrun notarytool log ID\` says why"

# The ticket goes into the app, so that it also opens on a Mac that is offline.
xcrun stapler staple -q "$work/BreadBox.app"
xcrun stapler validate -q "$work/BreadBox.app"
spctl --assess --type execute "$work/BreadBox.app" || die "macOS would not open this app"

ditto -c -k --keepParent "$work/BreadBox.app" "$out/BreadBox.zip"
(cd "$out" && shasum -a 256 BreadBox.zip > SHA256SUMS.txt && cat SHA256SUMS.txt)
echo "made $out/BreadBox.zip from $(git rev-parse --short HEAD)"
