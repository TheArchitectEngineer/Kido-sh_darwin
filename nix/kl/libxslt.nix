# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 The kido authors
#
# kl package recipe for libxslt (MIT): /usr/lib/libxslt.1.dylib and
# /usr/lib/libexslt.0.dylib matching macOS's install names and ABI versions,
# built with --without-crypto to exclude LGPL libgcrypt.
{ stdenv
, lib
, bash
, pkg-config
, darwinCrossToolchain
, nativeLd
, libSystem
, libz
, libiconv
, klLibxml2
, libxslt
, appleSdk
, targetTriple ? "arm64-apple-darwin20.4"
, arch ? "arm64"
}:

let
  t = "${darwinCrossToolchain}/bin/${targetTriple}";
  sdk = "${appleSdk}/Platforms/MacOSX.platform/Developer/SDKs/MacOSX.sdk";
  linkFlags = lib.concatStringsSep " " [
    "-isysroot" sdk
    "-fuse-ld=${nativeLd}/bin/ld"
    "-nostdlib"
    "-L${libSystem}/usr/lib"
    "-L${klLibxml2}/usr/lib"
    "-L${libz}/usr/lib"
    "-L${libiconv}/usr/lib"
    "-Wl,-dylib_file,/usr/lib/system/libdyld.dylib:${libSystem}/usr/lib/system/libdyld.dylib"
    "-Wl,-dylib_file,/usr/lib/libxml2.2.dylib:${klLibxml2}/usr/lib/libxml2.2.dylib"
    "-Wl,-dylib_file,/usr/lib/libz.1.dylib:${libz}/usr/lib/libz.1.dylib"
    "-Wl,-dylib_file,/usr/lib/libiconv.2.dylib:${libiconv}/usr/lib/libiconv.2.dylib"
    "-Wl,-dylib_file,/usr/lib/libcharset.1.dylib:${libiconv}/usr/lib/libcharset.1.dylib"
    "-Wl,-platform_version,macos,26.5,26.5"
    "-Wl,-fixup_chains"
    "-Wl,-dead_strip_dylibs"
    "-lSystem"
  ];
  klMeta = {
    name = "libxslt";
    version = libxslt.version;
    arch = arch;
    license = "MIT";
    summary = "XSLT C library and EXSLT extensions";
    depends = [ "libxml2" ];
    paths = [
      "usr/lib/libxslt.1.dylib"
      "usr/lib/libxslt.dylib"
      "usr/lib/libexslt.0.dylib"
      "usr/lib/libexslt.dylib"
      "usr/share/doc/kl/libxslt/LICENSE"
    ];
  };
in
stdenv.mkDerivation {
  pname = "kido-kl-libxslt-${arch}";
  inherit (libxslt) version src patches;

  outputs = [ "out" "dev" ];

  nativeBuildInputs = [ pkg-config ];

  configurePhase = ''
    runHook preConfigure
    export DARWIN_SDK_ROOT="${sdk}"
    export PATH="${darwinCrossToolchain}/bin:$PATH"

    mkdir -p "$TMPDIR/ccwrap" "$TMPDIR/pkgconfig"
    cat > "$TMPDIR/ccwrap/cc" <<'EOF'
#!${bash}/bin/bash
exec "${t}-clang" -arch ${arch} -fuse-ld="${nativeLd}/bin/ld" -Qunused-arguments "$@"
EOF
    chmod +x "$TMPDIR/ccwrap/cc"

    cat > "$TMPDIR/pkgconfig/libxml-2.0.pc" <<EOF
prefix=${klLibxml2.dev}
libdir=${klLibxml2}/usr/lib
includedir=${klLibxml2.dev}/include/libxml2

Name: libXML
Version: ${klLibxml2.version}
Description: libXML library version 2
Libs: -L${klLibxml2}/usr/lib -lxml2
Cflags: -I${klLibxml2.dev}/include/libxml2
EOF
    export PKG_CONFIG_LIBDIR="$TMPDIR/pkgconfig"
    export PKG_CONFIG_PATH="$TMPDIR/pkgconfig"

    export CC="$TMPDIR/ccwrap/cc"
    export AR="${t}-ar"
    export RANLIB="${t}-ranlib"
    export NM="${t}-nm"
    export STRIP="${t}-strip"
    export CFLAGS="-isysroot ${sdk} -O2 -fPIC -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 -fno-stack-protector -I${libSystem}/usr/include -I${klLibxml2.dev}/include/libxml2"
    export LDFLAGS="${linkFlags} -Wl,-dylinker_install_name,/usr/lib/dyld"
    export LIBXML_CFLAGS="-I${klLibxml2.dev}/include/libxml2"
    export LIBXML_LIBS="-L${klLibxml2}/usr/lib -lxml2"

    ./configure \
      --host=${targetTriple} \
      --build=${stdenv.buildPlatform.config} \
      --prefix=/usr \
      --disable-shared \
      --enable-static \
      --without-crypto \
      --without-python \
      --without-plugins \
      --with-debugger
    runHook postConfigure
  '';

  buildPhase = ''
    runHook preBuild
    make -j"$NIX_BUILD_CORES" -C libxslt
    make -j"$NIX_BUILD_CORES" -C libexslt

    "${t}-clang" -arch ${arch} -dynamiclib \
      -Wl,-force_load,libxslt/.libs/libxslt.a \
      -install_name /usr/lib/libxslt.1.dylib \
      -compatibility_version 3.0.0 \
      -current_version 3.26.0 \
      -lxml2 \
      ${linkFlags} \
      -o libxslt.1.dylib

    "${t}-clang" -arch ${arch} -dynamiclib \
      -Wl,-force_load,libexslt/.libs/libexslt.a \
      -install_name /usr/lib/libexslt.0.dylib \
      -compatibility_version 9.0.0 \
      -current_version 9.15.0 \
      ./libxslt.1.dylib \
      -lxml2 \
      ${linkFlags} \
      -o libexslt.0.dylib

    # Verify core symbols for libxslt and exact 17-symbol non-crypto parity for libexslt.
    "${t}-nm" -gUj libxslt.1.dylib > xslt.syms
    for sym in \
      _xsltApplyStylesheet _xsltApplyStylesheetUser _xsltCleanupGlobals \
      _xsltFreeStylesheet _xsltInit _xsltNewTransformContext \
      _xsltParseStylesheetDoc _xsltParseStylesheetFile _xsltSaveResultToString \
      _xsltSecurityForbid _xslAddCall _xslHandleDebugger; do
      grep -Fxq "$sym" xslt.syms || { echo "missing libxslt symbol $sym" >&2; exit 1; }
    done

    "${t}-nm" -gUj libexslt.0.dylib > exslt.syms
    for sym in \
      _exsltCommonRegister _exsltDateRegister _exsltDateXpathCtxtRegister \
      _exsltDynRegister _exsltFuncRegister _exsltLibexsltVersion \
      _exsltLibraryVersion _exsltLibxmlVersion _exsltLibxsltVersion \
      _exsltMathRegister _exsltMathXpathCtxtRegister _exsltRegisterAll \
      _exsltSaxonRegister _exsltSetsRegister _exsltSetsXpathCtxtRegister \
      _exsltStrRegister _exsltStrXpathCtxtRegister; do
      grep -Fxq "$sym" exslt.syms || { echo "missing libexslt symbol $sym" >&2; exit 1; }
    done
    if grep -Fxq "_exsltCryptoRegister" exslt.syms; then
      echo "ERROR: libexslt unexpectedly built with crypto support" >&2
      exit 1
    fi
    runHook postBuild
  '';

  installPhase = ''
    runHook preInstall
    install -Dm755 libxslt.1.dylib "$out/usr/lib/libxslt.1.dylib"
    ln -s libxslt.1.dylib "$out/usr/lib/libxslt.dylib"
    install -Dm755 libexslt.0.dylib "$out/usr/lib/libexslt.0.dylib"
    ln -s libexslt.0.dylib "$out/usr/lib/libexslt.dylib"
    install -Dm644 Copyright "$out/usr/share/doc/kl/libxslt/LICENSE"

    mkdir -p "$dev/include/libxslt" "$dev/include/libexslt" "$dev/lib/pkgconfig"
    cp libxslt/*.h "$dev/include/libxslt/"
    cp libexslt/*.h "$dev/include/libexslt/"
    ln -s "$out/usr/lib/libxslt.1.dylib" "$dev/lib/libxslt.dylib"
    ln -s "$out/usr/lib/libexslt.0.dylib" "$dev/lib/libexslt.dylib"
    cat > "$dev/lib/pkgconfig/libxslt.pc" <<EOF
prefix=$dev
exec_prefix=\''${prefix}
libdir=\''${exec_prefix}/lib
includedir=\''${prefix}/include

Name: libxslt
Version: ${libxslt.version}
Description: XSLT library version 2
Requires: libxml-2.0
Libs: -L\''${libdir} -lxslt
Cflags: -I\''${includedir}
EOF
    cat > "$dev/lib/pkgconfig/libexslt.pc" <<EOF
prefix=$dev
exec_prefix=\''${prefix}
libdir=\''${exec_prefix}/lib
includedir=\''${prefix}/include

Name: libexslt
Version: ${libxslt.version}
Description: EXSLT Extension library
Requires: libxml-2.0 libxslt
Libs: -L\''${libdir} -lexslt
Cflags: -I\''${includedir}
EOF

    "${bash}/bin/bash" ${./check-gates.sh} \
      --root "$out" \
      --pkg-name libxslt \
      --arch "${arch}" \
      --license "${klMeta.license}" \
      --base-dylibs ${./base-dylibs.txt} \
      --allowed-dep /usr/lib/libxml2.2.dylib \
      --otool "${t}-otool" \
      --objdump "${t}-objdump"
    runHook postInstall
  '';

  dontFixup = true;

  passthru = {
    kl = klMeta;
  };

  meta = with lib; {
    description = "kl system package for libxslt (${arch})";
    license = licenses.mit;
    platforms = platforms.unix;
  };
}
