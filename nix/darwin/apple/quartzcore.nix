# Copyright (c) 2026 The kido authors
# SPDX-License-Identifier: Apache-2.0
{ stdenv
, lib
, darwinCrossToolchain
, targetTriple ? "arm64-apple-darwin20.4"
, nativeLd
, libSystem
, libobjc
, corefoundation
, foundation
, metal
, src
, appleSdk
}:

let
  cc = "${darwinCrossToolchain}/bin/${targetTriple}-clang";
in
stdenv.mkDerivation {
  pname = "kido-quartzcore";
  version = "0.1";

  inherit src;

  buildPhase = ''
    runHook preBuild

    export DARWIN_SDK_ROOT="${appleSdk}/Platforms/MacOSX.platform/Developer/SDKs/MacOSX.sdk"

    mkdir -p cf-headers
    ln -s ${corefoundation}/include cf-headers/CoreFoundation

    CFLAGS="-x objective-c -fno-objc-arc -fblocks -fPIC -Os -DNDEBUG -D__PUREDARWIN__=1 \
      -Wall -Wextra -Wno-unused-parameter \
      -isysroot $DARWIN_SDK_ROOT \
      -Isrc/Frameworks/QuartzCore \
      -Isrc/Frameworks/Metal \
      -I${foundation}/usr/include \
      -Icf-headers \
      -I${libobjc}/usr/include \
      -I${libSystem}/usr/include \
      -I${corefoundation}/include"

    ${cc} $CFLAGS -c src/Frameworks/QuartzCore/KidoQuartzCore.m -o KidoQuartzCore.o

    ${cc} -isysroot "$DARWIN_SDK_ROOT" -dynamiclib \
      -fuse-ld=${nativeLd}/bin/ld -nostdlib \
      -L${libSystem}/usr/lib -L${libobjc}/usr/lib -L${corefoundation}/usr/lib \
      -L${foundation}/usr/lib -L${metal}/usr/lib \
      -Wl,-dylib_file,/usr/lib/system/libdyld.dylib:${libSystem}/usr/lib/system/libdyld.dylib \
      -Wl,-platform_version,macos,26.5,26.5 \
      -Wl,-compatibility_version,1.2.0 \
      -Wl,-current_version,1195.14.4 \
      -Wl,-install_name,/System/Library/Frameworks/QuartzCore.framework/Versions/A/QuartzCore \
      -Wl,-fixup_chains \
      -lMetal -lobjc -lFoundation -lCoreFoundation -lSystem \
      -o QuartzCore KidoQuartzCore.o

    runHook postBuild
  '';

  installPhase = ''
    runHook preInstall
    fwdir=$out/System/Library/Frameworks/QuartzCore.framework
    mkdir -p "$fwdir/Versions/A/Resources"
    cp QuartzCore "$fwdir/Versions/A/QuartzCore"
    cp src/Frameworks/QuartzCore/Info.plist "$fwdir/Versions/A/Resources/Info.plist"
    ln -sf A "$fwdir/Versions/Current"
    ln -sf Versions/Current/QuartzCore "$fwdir/QuartzCore"
    ln -sf Versions/Current/Resources "$fwdir/Resources"

    mkdir -p "$out/usr/lib"
    ln -sf ../../System/Library/Frameworks/QuartzCore.framework/Versions/A/QuartzCore "$out/usr/lib/libQuartzCore.dylib"
    runHook postInstall
  '';

  dontFixup = true;

  meta = with lib; {
    description = "Clean-room QuartzCore.framework (CALayer, CAMetalLayer) backed by KidoDarwin Metal display";
    platforms = platforms.unix;
  };
}
