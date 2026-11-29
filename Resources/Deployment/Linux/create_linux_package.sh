#!/bin/bash
# Creates the .deb and/or the .rpm of one app from its already built binary.
#
#   create_linux_package.sh <App: Mema|MemaMo|MemaRe> <binary> <version x.y.z> <output dir> [deb|rpm|all]
#
# Build the binary on the distribution family the package is made for: a binary built on
# Debian/Ubuntu does not install on Fedora (its libcurl symbol versions differ), so the release
# workflow builds the .deb on Ubuntu and the .rpm in a Fedora container.
#
# The architecture is taken from the machine the script runs on (the binary is built natively):
# x86_64 -> x64 (deb: amd64), aarch64 -> arm64. The files are named
#   <App>_v<version>_Linux-<x64|arm64>.deb / .rpm
# and install the binary as /usr/bin/<package name> (mema, mema-mo, mema-re).
#
# Needs dpkg-deb (package dpkg) and rpmbuild (package rpm; on Debian/Ubuntu: apt install rpm).
set -euo pipefail

if [ "$#" -lt 4 ] || [ "$#" -gt 5 ]; then
  echo "usage: $0 <Mema|MemaMo|MemaRe> <binary> <version> <output dir> [deb|rpm|all]" >&2
  exit 1
fi
app="$1"; binary="$(realpath "$2")"; version="$3"; outdir="$(realpath -m "$4")"; formats="${5:-all}"

# we are in Resources/Deployment/Linux/ -> the project root holds CHANGELOG.md and LICENSE
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)"

case "$app" in
  Mema)   pkg=mema;    summary="Mema - multi purpose audio matrix and level metering tool" ;;
  MemaMo) pkg=mema-mo; summary="Mema.Mo - audio level monitoring tool" ;;
  MemaRe) pkg=mema-re; summary="Mema.Re - audio level and spectrum reporting tool" ;;
  *) echo "unknown app $app" >&2; exit 1 ;;
esac
description="$summary. Part of the Mema tool family by Christian Ahrens."

case "$(uname -m)" in
  x86_64)        arch=x64;   debarch=amd64; rpmarch=x86_64 ;;
  aarch64|arm64) arch=arm64; debarch=arm64; rpmarch=aarch64 ;;
  *) echo "unsupported architecture $(uname -m)" >&2; exit 1 ;;
esac

# Runtime libraries. JUCE loads libGL, libjack and libcurl at runtime or links them by soname, so
# they are not all found automatically; the lists are the shared libraries of the built binary
# (checked with ldd) plus the ones JUCE dlopens. Debian/Ubuntu renamed several of them during the
# 64-bit time_t transition (libasound2 -> libasound2t64, ...), hence the "a | b" alternatives.
deb_depends="libasound2t64 | libasound2, libcurl4t64 | libcurl4, libfreetype6, libfontconfig1, \
libx11-6, libxcomposite1, libxcursor1, libxext6, libxinerama1, libxrandr2, libxrender1, \
libwebkit2gtk-4.1-0, libgl1, libglu1-mesa | libglu1, libjack-jackd2-0 | libjack-0.125"
deb_recommends="libjack-jackd2-0"
# Fedora (and openSUSE) names; rpmbuild adds the soname requirements of the binary on its own.
rpm_requires="alsa-lib libcurl freetype fontconfig libX11 libXcomposite libXcursor libXext \
libXinerama libXrandr libXrender webkit2gtk4.1 mesa-libGL mesa-libGLU"

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
# Desktop entry (application menu, GNOME overview) with the icon. JUCE sets the window class to the
# application name, which StartupWMClass hands to the desktop so that the running window is matched
# to the entry and shows the icon.
case "$app" in
  Mema) appname=Mema ;; MemaMo) appname=Mema.Mo ;; MemaRe) appname=Mema.Re ;;
esac
icon="$root/Resources/Deployment/Linux/icons/$app.png"
desktop="$work/$pkg.desktop"
cat > "$desktop" <<EOF
[Desktop Entry]
Type=Application
Name=$appname
Comment=$summary
Exec=$pkg
Icon=$pkg
Terminal=false
Categories=AudioVideo;Audio;
StartupWMClass=$appname
EOF
mkdir -p "$outdir"
base="${app}_v${version}_Linux-${arch}"

# ---- deb ----
if [ "$formats" != rpm ]; then
stage="$work/deb"
install -d "$stage/DEBIAN" "$stage/usr/bin" "$stage/usr/share/doc/$pkg"
install -m 755 "$binary" "$stage/usr/bin/$pkg"
install -D -m 644 "$desktop" "$stage/usr/share/applications/$pkg.desktop"
install -D -m 644 "$icon" "$stage/usr/share/icons/hicolor/512x512/apps/$pkg.png"
install -m 644 "$root/CHANGELOG.md" "$stage/usr/share/doc/$pkg/CHANGELOG.md"
install -m 644 "$root/LICENSE" "$stage/usr/share/doc/$pkg/copyright"
installed_kb="$(du -sk "$stage/usr" | cut -f1)"
cat > "$stage/DEBIAN/control" <<EOF
Package: $pkg
Version: $version
Architecture: $debarch
Maintainer: Christian Ahrens <christianahrens@me.com>
Section: sound
Priority: optional
Installed-Size: $installed_kb
Depends: $deb_depends
Recommends: $deb_recommends
Homepage: https://github.com/ChristianAhrens/Mema
Description: $summary
 $description
EOF
dpkg-deb --root-owner-group --build "$stage" "$outdir/$base.deb"
fi

# ---- rpm ----
if [ "$formats" != deb ]; then
rpmtop="$work/rpm"
mkdir -p "$rpmtop"/{BUILD,RPMS,SPECS}
cat > "$rpmtop/SPECS/$pkg.spec" <<EOF
Name:       $pkg
Version:    $version
Release:    1
Summary:    $summary
License:    GPL-3.0-or-later
URL:        https://github.com/ChristianAhrens/Mema
Requires:   $rpm_requires
Recommends: pipewire-jack-audio-connection-kit-libs
# The binary is built elsewhere: nothing to strip, no debuginfo, no build id links
AutoReqProv: yes
%global debug_package %{nil}
%global __os_install_post %{nil}
%global _build_id_links none

%description
$description

%install
install -D -m 755 "$binary" %{buildroot}/usr/bin/$pkg
install -D -m 644 "$root/CHANGELOG.md" %{buildroot}/usr/share/doc/$pkg/CHANGELOG.md
install -D -m 644 "$root/LICENSE" %{buildroot}/usr/share/licenses/$pkg/LICENSE

install -D -m 644 "$desktop" %{buildroot}/usr/share/applications/$pkg.desktop
install -D -m 644 "$icon" %{buildroot}/usr/share/icons/hicolor/512x512/apps/$pkg.png

%files
/usr/bin/$pkg
/usr/share/applications/$pkg.desktop
/usr/share/icons/hicolor/512x512/apps/$pkg.png
/usr/share/doc/$pkg/CHANGELOG.md
%license /usr/share/licenses/$pkg/LICENSE
EOF
rpmbuild -bb --target "$rpmarch" --define "_topdir $rpmtop" --define "_rpmdir $rpmtop/RPMS" \
  "$rpmtop/SPECS/$pkg.spec"
cp "$rpmtop"/RPMS/*/"$pkg-$version-1.$rpmarch.rpm" "$outdir/$base.rpm"
fi

echo "Created packages for $base in $outdir"
