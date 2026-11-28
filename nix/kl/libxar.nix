# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 The kido authors
#
# kl package recipe for libxar (BSD-3-Clause): /usr/lib/libxar.1.dylib matching
# macOS's install name and ABI versions (compatibility 1.0.0, current 1.3.0),
# built from Apple's open-source xar release against kl libxml2 and base libs.
{ stdenv
, lib
, bash
, autoconf
, automake
, libtool
, pkg-config
, darwinCrossToolchain
, nativeLd
, libSystem
, libz
, zlibDev
, libbz2
, bzip2Dev
, liblzma
, xzDev
, libiconv
, libressl
, klLibxml2
, xar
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
    "-L${libbz2}/usr/lib"
    "-L${liblzma}/usr/lib"
    "-L${libiconv}/usr/lib"
    "-L${libressl.dev}/lib"
    "-L${libressl}/usr/lib"
    "-Wl,-dylib_file,/usr/lib/system/libdyld.dylib:${libSystem}/usr/lib/system/libdyld.dylib"
    "-Wl,-dylib_file,/usr/lib/libxml2.2.dylib:${klLibxml2}/usr/lib/libxml2.2.dylib"
    "-Wl,-dylib_file,/usr/lib/libz.1.dylib:${libz}/usr/lib/libz.1.dylib"
    "-Wl,-dylib_file,/usr/lib/libbz2.1.0.dylib:${libbz2}/usr/lib/libbz2.1.0.dylib"
    "-Wl,-dylib_file,/usr/lib/liblzma.5.dylib:${liblzma}/usr/lib/liblzma.5.dylib"
    "-Wl,-dylib_file,/usr/lib/libiconv.2.dylib:${libiconv}/usr/lib/libiconv.2.dylib"
    "-Wl,-dylib_file,/usr/lib/libcharset.1.dylib:${libiconv}/usr/lib/libcharset.1.dylib"
    "-Wl,-dylib_file,/usr/lib/libcrypto.46.dylib:${libressl}/usr/lib/libcrypto.46.dylib"
    "-Wl,-platform_version,macos,26.5,26.5"
    "-Wl,-fixup_chains"
    "-Wl,-dead_strip_dylibs"
    "-lSystem"
  ];
  klMeta = {
    name = "libxar";
    version = xar.version;
    arch = arch;
    license = "BSD-3-Clause";
    summary = "eXtensible ARchiver library";
    depends = [ "libxml2" ];
    paths = [
      "usr/lib/libxar.1.dylib"
      "usr/lib/libxar.dylib"
      "usr/share/doc/kl/libxar/LICENSE"
    ];
  };
in
stdenv.mkDerivation {
  pname = "kido-kl-libxar-${arch}";
  inherit (xar) version src patches;

  outputs = [ "out" "dev" ];

  nativeBuildInputs = [ autoconf automake libtool pkg-config ];

  configurePhase = ''
    runHook preConfigure
    cd xar
    export DARWIN_SDK_ROOT="${sdk}"
    export PATH="${darwinCrossToolchain}/bin:$PATH"

    autoreconf -fi

    mkdir -p "$TMPDIR/ccwrap" "$TMPDIR/pkgconfig"
    cat > "$TMPDIR/ccwrap/cc" <<'EOF'
#!${bash}/bin/bash
exec "${t}-clang" -arch ${arch} -fuse-ld="${nativeLd}/bin/ld" -Qunused-arguments "$@"
EOF
    chmod +x "$TMPDIR/ccwrap/cc"

    cat > "$TMPDIR/ccwrap/xml2-config" <<EOF
#!${bash}/bin/bash
case "\''${1:-}" in
  --version) echo "${klLibxml2.version}" ;;
  --cflags) echo "-I${klLibxml2.dev}/include/libxml2" ;;
  --libs) echo "-L${klLibxml2}/usr/lib -lxml2" ;;
  *) echo "-I${klLibxml2.dev}/include/libxml2 -L${klLibxml2}/usr/lib -lxml2" ;;
esac
EOF
    chmod +x "$TMPDIR/ccwrap/xml2-config"
    export PATH="$TMPDIR/ccwrap:$PATH"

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
    cat > "$TMPDIR/pkgconfig/libcrypto.pc" <<EOF
prefix=${libressl.dev}
libdir=${libressl.dev}/lib
includedir=${libressl.dev}/include

Name: LibreSSL-libcrypto
Version: ${libressl.version}
Description: LibreSSL cryptography library
Libs: -L${libressl.dev}/lib -lcrypto
Cflags: -I${libressl.dev}/include
EOF
    cat > "$TMPDIR/pkgconfig/liblzma.pc" <<EOF
prefix=${xzDev}
libdir=${liblzma}/usr/lib
includedir=${xzDev}/include

Name: liblzma
Version: ${liblzma.version}
Description: XZ compression library
Libs: -L${liblzma}/usr/lib -llzma
Cflags: -I${xzDev}/include
EOF
    export PKG_CONFIG_LIBDIR="$TMPDIR/pkgconfig"
    export PKG_CONFIG_PATH="$TMPDIR/pkgconfig"

    export CC="$TMPDIR/ccwrap/cc"
    export AR="${t}-ar"
    export RANLIB="${t}-ranlib"
    export NM="${t}-nm"
    export STRIP="${t}-strip"
    export CFLAGS="-isysroot ${sdk} -O2 -fPIC -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 -fno-stack-protector -I${libSystem}/usr/include -I${klLibxml2.dev}/include/libxml2 -I${zlibDev}/include -I${bzip2Dev}/include -I${xzDev}/include -I${libressl.dev}/include"
    export CPPFLAGS="$CFLAGS"
    export LDFLAGS="${linkFlags} -Wl,-dylinker_install_name,/usr/lib/dyld"

    ./configure \
      --host=${targetTriple} \
      --build=${stdenv.buildPlatform.config} \
      --prefix=/usr \
      --disable-shared \
      --enable-static \
      --with-xml2-config="$TMPDIR/ccwrap/xml2-config"
    runHook postConfigure
  '';

  buildPhase = ''
    runHook preBuild
    make -j"$NIX_BUILD_CORES" lib_static

    "${t}-clang" -arch ${arch} -dynamiclib \
      -Wl,-force_load,lib/libxar.a \
      -install_name /usr/lib/libxar.1.dylib \
      -compatibility_version 1.0.0 \
      -current_version 1.3.0 \
      -lxml2 -lz -lbz2 -llzma -lcrypto \
      ${linkFlags} \
      -o libxar.1.dylib

    # Verify core XAR archive, property, and signature symbols.
    "${t}-nm" -gUj libxar.1.dylib > exported.syms
    for sym in \
      _xar_open _xar_close _xar_add _xar_add_frombuffer \
      _xar_extract _xar_extract_tobuffer _xar_extract_tobuffersz \
      _xar_file_first _xar_file_next _xar_iter_new _xar_iter_free \
      _xar_prop_get _xar_prop_set _xar_opt_get _xar_opt_set \
      _xar_signature_first _xar_signature_next _xar_signature_type \
      _xar_darwinattr_archive _xar_darwinattr_extract; do
      grep -Fxq "$sym" exported.syms || { echo "missing expected symbol $sym" >&2; exit 1; }
    done
    runHook postBuild
  '';

  installPhase = ''
    runHook preInstall
    install -Dm755 libxar.1.dylib "$out/usr/lib/libxar.1.dylib"
    ln -s libxar.1.dylib "$out/usr/lib/libxar.dylib"
    install -Dm644 LICENSE "$out/usr/share/doc/kl/libxar/LICENSE"

    mkdir -p "$dev/include/xar" "$dev/lib/pkgconfig"
    cp include/xar.h "$dev/include/xar/"
    ln -s "$out/usr/lib/libxar.1.dylib" "$dev/lib/libxar.dylib"
    cat > "$dev/lib/pkgconfig/libxar.pc" <<EOF
prefix=$dev
exec_prefix=\''${prefix}
libdir=\''${exec_prefix}/lib
includedir=\''${prefix}/include

Name: libxar
Version: ${xar.version}
Description: eXtensible ARchiver library
Requires: libxml-2.0
Libs: -L\''${libdir} -lxar
Cflags: -I\''${includedir}
EOF

    "${bash}/bin/bash" ${./check-gates.sh} \
      --root "$out" \
      --pkg-name libxar \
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
    description = "kl system package for libxar (${arch})";
    license = licenses.bsd3;
    platforms = platforms.unix;
  };
}
