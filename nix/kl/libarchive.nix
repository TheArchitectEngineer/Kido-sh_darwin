# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 The kido authors
#
# kl package recipe for libarchive (BSD-2-Clause): /usr/lib/libarchive.2.dylib
# matching macOS's install name and ABI versions (compatibility 9.0.0, current
# 9.2.0), linked strictly against KidoDarwin base permissive libraries.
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
, expat
, libressl
, libarchive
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
    "-L${libz}/usr/lib"
    "-L${libbz2}/usr/lib"
    "-L${liblzma}/usr/lib"
    "-L${libiconv}/usr/lib"
    "-L${expat}/usr/lib"
    "-L${libressl.dev}/lib"
    "-L${libressl}/usr/lib"
    "-Wl,-dylib_file,/usr/lib/system/libdyld.dylib:${libSystem}/usr/lib/system/libdyld.dylib"
    "-Wl,-dylib_file,/usr/lib/libz.1.dylib:${libz}/usr/lib/libz.1.dylib"
    "-Wl,-dylib_file,/usr/lib/libbz2.1.0.dylib:${libbz2}/usr/lib/libbz2.1.0.dylib"
    "-Wl,-dylib_file,/usr/lib/liblzma.5.dylib:${liblzma}/usr/lib/liblzma.5.dylib"
    "-Wl,-dylib_file,/usr/lib/libiconv.2.dylib:${libiconv}/usr/lib/libiconv.2.dylib"
    "-Wl,-dylib_file,/usr/lib/libcharset.1.dylib:${libiconv}/usr/lib/libcharset.1.dylib"
    "-Wl,-dylib_file,/usr/lib/libexpat.1.dylib:${expat}/usr/lib/libexpat.1.dylib"
    "-Wl,-dylib_file,/usr/lib/libcrypto.46.dylib:${libressl}/usr/lib/libcrypto.46.dylib"
    "-Wl,-platform_version,macos,26.5,26.5"
    "-Wl,-fixup_chains"
    "-Wl,-dead_strip_dylibs"
    "-lSystem"
  ];
  klMeta = {
    name = "libarchive";
    version = libarchive.version;
    arch = arch;
    license = "BSD-2-Clause";
    summary = "Multi-format archive and compression library";
    depends = [ ];
    paths = [
      "usr/lib/libarchive.2.dylib"
      "usr/lib/libarchive.dylib"
      "usr/share/doc/kl/libarchive/LICENSE"
    ];
  };
in
stdenv.mkDerivation {
  pname = "kido-kl-libarchive-${arch}";
  inherit (libarchive) version src;

  outputs = [ "out" "dev" ];

  nativeBuildInputs = [ autoconf automake libtool pkg-config ];

  configurePhase = ''
    runHook preConfigure
    export DARWIN_SDK_ROOT="${sdk}"
    export PATH="${darwinCrossToolchain}/bin:$PATH"

    autoreconf -fi

    mkdir -p "$TMPDIR/ccwrap" "$TMPDIR/pkgconfig"
    cat > "$TMPDIR/ccwrap/cc" <<'EOF'
#!${bash}/bin/bash
exec "${t}-clang" -arch ${arch} -fuse-ld="${nativeLd}/bin/ld" -Qunused-arguments "$@"
EOF
    chmod +x "$TMPDIR/ccwrap/cc"

    cat > "$TMPDIR/pkgconfig/zlib.pc" <<EOF
prefix=${zlibDev}
libdir=${libz}/usr/lib
includedir=${zlibDev}/include

Name: zlib
Version: ${libz.version}
Description: zlib compression library
Libs: -L${libz}/usr/lib -lz
Cflags: -I${zlibDev}/include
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
    cat > "$TMPDIR/pkgconfig/expat.pc" <<EOF
prefix=${expat.dev}
libdir=${expat}/usr/lib
includedir=${expat.dev}/include

Name: expat
Version: ${expat.version}
Description: expat XML parser
Libs: -L${expat}/usr/lib -lexpat
Cflags: -I${expat.dev}/include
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
    export PKG_CONFIG_LIBDIR="$TMPDIR/pkgconfig"
    export PKG_CONFIG_PATH="$TMPDIR/pkgconfig"

    export CC="$TMPDIR/ccwrap/cc"
    export AR="${t}-ar"
    export RANLIB="${t}-ranlib"
    export NM="${t}-nm"
    export STRIP="${t}-strip"
    export CFLAGS="-isysroot ${sdk} -O2 -fPIC -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 -fno-stack-protector -I${libSystem}/usr/include -I${zlibDev}/include -I${bzip2Dev}/include -I${xzDev}/include -I${libiconv.dev}/include -I${expat.dev}/include -I${libressl.dev}/include"
    export CPPFLAGS="$CFLAGS"
    export LDFLAGS="${linkFlags} -Wl,-dylinker_install_name,/usr/lib/dyld"
    export am_cv_func_iconv_works=yes

    ./configure \
      --host=${targetTriple} \
      --build=${stdenv.buildPlatform.config} \
      --prefix=/usr \
      --disable-shared \
      --enable-static \
      --disable-bsdtar \
      --disable-bsdcat \
      --disable-bsdcpio \
      --disable-bsdunzip \
      --with-zlib \
      --with-bz2lib \
      --with-lzma \
      --with-iconv \
      --with-expat \
      --with-openssl \
      --without-xml2 \
      --without-lzo2 \
      --without-lz4 \
      --without-zstd \
      --without-nettle \
      --without-mbedtls \
      --without-cng \
      --without-libb2 \
      --disable-acl
    runHook postConfigure
  '';

  buildPhase = ''
    runHook preBuild
    make -j"$NIX_BUILD_CORES" libarchive.la

    "${t}-clang" -arch ${arch} -dynamiclib \
      -Wl,-force_load,.libs/libarchive.a \
      -install_name /usr/lib/libarchive.2.dylib \
      -compatibility_version 9.0.0 \
      -current_version 9.2.0 \
      -lz -lbz2 -llzma -liconv -lexpat -lcrypto \
      ${linkFlags} \
      -o libarchive.2.dylib

    # Verify core symbols required by bsdtar, cmake, and Homebrew consumers.
    "${t}-nm" -gUj libarchive.2.dylib > exported.syms
    for sym in \
      _archive_version_number _archive_version_string _archive_zlib_version \
      _archive_bzlib_version _archive_liblzma_version _archive_libzstd_version \
      _archive_liblz4_version _archive_read_new _archive_read_free \
      _archive_read_open_memory _archive_read_support_format_all \
      _archive_read_support_filter_all _archive_write_new _archive_write_free \
      _archive_entry_new _archive_entry_free; do
      grep -Fxq "$sym" exported.syms || { echo "missing expected symbol $sym" >&2; exit 1; }
    done
    runHook postBuild
  '';

  installPhase = ''
    runHook preInstall
    install -Dm755 libarchive.2.dylib "$out/usr/lib/libarchive.2.dylib"
    ln -s libarchive.2.dylib "$out/usr/lib/libarchive.dylib"
    install -Dm644 COPYING "$out/usr/share/doc/kl/libarchive/LICENSE"

    mkdir -p "$dev/include" "$dev/lib/pkgconfig"
    cp libarchive/archive.h libarchive/archive_entry.h "$dev/include/"
    ln -s "$out/usr/lib/libarchive.2.dylib" "$dev/lib/libarchive.dylib"
    cat > "$dev/lib/pkgconfig/libarchive.pc" <<EOF
prefix=$dev
exec_prefix=\''${prefix}
libdir=\''${exec_prefix}/lib
includedir=\''${prefix}/include

Name: libarchive
Version: ${libarchive.version}
Description: Multi-format archive and compression library
Libs: -L\''${libdir} -larchive
Cflags: -I\''${includedir}
EOF

    "${bash}/bin/bash" ${./check-gates.sh} \
      --root "$out" \
      --pkg-name libarchive \
      --arch "${arch}" \
      --license "${klMeta.license}" \
      --base-dylibs ${./base-dylibs.txt} \
      --otool "${t}-otool" \
      --objdump "${t}-objdump"
    runHook postInstall
  '';

  dontFixup = true;

  passthru = {
    kl = klMeta;
  };

  meta = with lib; {
    description = "kl system package for libarchive (${arch})";
    license = licenses.bsd2;
    platforms = platforms.unix;
  };
}
