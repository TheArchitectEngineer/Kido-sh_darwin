# Copyright (c) 2026 The kido authors
# SPDX-License-Identifier: Apache-2.0
#
# Zero-symbol compatibility stub dylibs and umbrella frameworks for macOS
# binaries that record LC_LOAD_DYLIB dependencies without importing symbols:
#   - /usr/lib/libdtrace.dylib (Erlang beam.smp)
#   - /System/Library/Frameworks/QuartzCore.framework (MLX libmlx.dylib)
#   - /System/Library/Frameworks/Carbon.framework (Erlang beam.smp)
#   - /System/Library/Frameworks/Cocoa.framework (Erlang beam.smp)
{ stdenv
, lib
, darwinCrossToolchain
, targetTriple ? "arm64-apple-darwin20.4"
, arch ? "arm64e"
, nativeLd
, libSystem
, appleSdk
}:

let
  t = "${darwinCrossToolchain}/bin/${targetTriple}";
in
stdenv.mkDerivation {
  pname = "kido-compat-stubs";
  version = "1.0.0";

  dontUnpack = true;
  dontConfigure = true;

  buildPhase = ''
    runHook preBuild
    export DARWIN_SDK_ROOT="${appleSdk}/Platforms/MacOSX.platform/Developer/SDKs/MacOSX.sdk"

    printf '/* SPDX-License-Identifier: Apache-2.0 */\n' > empty.c
    ${t}-clang -arch ${arch} -isysroot "$DARWIN_SDK_ROOT" -Os -c empty.c -o empty.o

    link_stub() {
      local out_file="$1"
      local install_name="$2"
      local compat_ver="$3"
      local current_ver="$4"
      ${t}-clang -arch ${arch} -isysroot "$DARWIN_SDK_ROOT" -dynamiclib \
        -fuse-ld=${nativeLd}/bin/ld -nostdlib \
        -L${libSystem}/usr/lib \
        -Wl,-dylib_file,/usr/lib/system/libdyld.dylib:${libSystem}/usr/lib/system/libdyld.dylib \
        -Wl,-platform_version,macos,26.5,26.5 \
        -Wl,-fixup_chains \
        -Wl,-dead_strip \
        -Wl,-install_name,"$install_name" \
        -Wl,-compatibility_version,"$compat_ver" \
        -Wl,-current_version,"$current_ver" \
        empty.o -lSystem -o "$out_file"

      if [ -n "$(${t}-nm -gUj "$out_file")" ]; then
        echo "compat-stubs: $out_file unexpectedly exports symbols" >&2
        exit 1
      fi
    }

    link_stub libdtrace.dylib \
      /usr/lib/libdtrace.dylib 1.0.0 1.0.0
    link_stub QuartzCore \
      /System/Library/Frameworks/QuartzCore.framework/Versions/A/QuartzCore 1.2.0 1195.14.4
    link_stub Carbon \
      /System/Library/Frameworks/Carbon.framework/Versions/A/Carbon 2.0.0 170.0.0
    link_stub Cocoa \
      /System/Library/Frameworks/Cocoa.framework/Versions/A/Cocoa 1.0.0 24.0.0

    runHook postBuild
  '';

  installPhase = ''
    runHook preInstall

    mkdir -p "$out/usr/lib"
    cp libdtrace.dylib "$out/usr/lib/libdtrace.dylib"

    for fw in QuartzCore Carbon Cocoa; do
      fwdir="$out/System/Library/Frameworks/$fw.framework"
      mkdir -p "$fwdir/Versions/A"
      cp "$fw" "$fwdir/Versions/A/$fw"
      ln -sf A "$fwdir/Versions/Current"
      ln -sf "Versions/Current/$fw" "$fwdir/$fw"
    done

    mkdir -p "$out/usr/bin"
    cat > "$out/usr/bin/security" <<'SH'
#!/bin/sh
cmd="''${1:-}"
shift 2>/dev/null || true
case "$cmd" in
  export|find-certificate)
    out=""
    while [ $# -gt 0 ]; do
      if [ "$1" = "-o" ] && [ $# -ge 2 ]; then
        out="$2"
        shift 2
        continue
      fi
      shift
    done
    if [ ! -r /etc/ssl/cert.pem ]; then
      echo "security: /etc/ssl/cert.pem not found" >&2
      exit 1
    fi
    if [ -n "$out" ]; then
      exec cp /etc/ssl/cert.pem "$out"
    else
      exec cat /etc/ssl/cert.pem
    fi
    ;;
esac
echo "security: unsupported command '$cmd'" >&2
exit 1
SH
    chmod 0755 "$out/usr/bin/security"

    runHook postInstall
  '';

  dontFixup = true;

  meta = with lib; {
    description = "Zero-symbol macOS compatibility stubs (libdtrace, QuartzCore, Carbon, Cocoa)";
    platforms = platforms.unix;
  };
}
