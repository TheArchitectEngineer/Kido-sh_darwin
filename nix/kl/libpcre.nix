# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 The kido authors
#
# kl package recipe for libpcre (BSD-3-Clause): /usr/lib/libpcre.0.dylib and
# /usr/lib/libpcreposix.0.dylib matching macOS's install names and ABI versions.
{ stdenv
, lib
, bash
, darwinCrossToolchain
, nativeLd
, libSystem
, pcre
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
    "-Wl,-dylib_file,/usr/lib/system/libdyld.dylib:${libSystem}/usr/lib/system/libdyld.dylib"
    "-Wl,-platform_version,macos,26.5,26.5"
    "-Wl,-fixup_chains"
    "-Wl,-dead_strip_dylibs"
    "-lSystem"
  ];
  klMeta = {
    name = "libpcre";
    version = pcre.version;
    arch = arch;
    license = "BSD-3-Clause";
    summary = "Legacy Perl Compatible Regular Expressions library";
    depends = [ ];
    paths = [
      "usr/lib/libpcre.0.dylib"
      "usr/lib/libpcre.dylib"
      "usr/lib/libpcreposix.0.dylib"
      "usr/lib/libpcreposix.dylib"
      "usr/share/doc/kl/libpcre/LICENSE"
    ];
  };
in
stdenv.mkDerivation {
  pname = "kido-kl-libpcre-${arch}";
  inherit (pcre) version src;

  outputs = [ "out" "dev" ];

  configurePhase = ''
    runHook preConfigure
    export DARWIN_SDK_ROOT="${sdk}"
    export PATH="${darwinCrossToolchain}/bin:$PATH"

    mkdir -p "$TMPDIR/ccwrap"
    cat > "$TMPDIR/ccwrap/cc" <<'EOF'
#!${bash}/bin/bash
exec "${t}-clang" -arch ${arch} -fuse-ld="${nativeLd}/bin/ld" -Qunused-arguments "$@"
EOF
    chmod +x "$TMPDIR/ccwrap/cc"

    export CC="$TMPDIR/ccwrap/cc"
    export AR="${t}-ar"
    export RANLIB="${t}-ranlib"
    export NM="${t}-nm"
    export STRIP="${t}-strip"
    export CFLAGS="-isysroot ${sdk} -O2 -fPIC -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 -fno-stack-protector -I${libSystem}/usr/include"
    export LDFLAGS="${linkFlags} -Wl,-dylinker_install_name,/usr/lib/dyld"

    ./configure \
      --host=${targetTriple} \
      --build=${stdenv.buildPlatform.config} \
      --prefix=/usr \
      --disable-shared \
      --enable-static \
      --enable-utf \
      --enable-unicode-properties \
      --disable-cpp \
      --disable-jit \
      --disable-pcregrep-libz \
      --disable-pcregrep-libbz2 \
      --disable-pcretest-libedit \
      --disable-pcretest-libreadline
    runHook postConfigure
  '';

  buildPhase = ''
    runHook preBuild
    make -j"$NIX_BUILD_CORES" libpcre.la libpcreposix.la

    "${t}-clang" -arch ${arch} -dynamiclib \
      -Wl,-force_load,.libs/libpcre.a \
      -install_name /usr/lib/libpcre.0.dylib \
      -compatibility_version 1.0.0 \
      -current_version 1.1.0 \
      ${linkFlags} \
      -o libpcre.0.dylib

    "${t}-clang" -arch ${arch} -dynamiclib \
      -Wl,-force_load,.libs/libpcreposix.a \
      -install_name /usr/lib/libpcreposix.0.dylib \
      -compatibility_version 1.0.0 \
      -current_version 1.0.0 \
      ./libpcre.0.dylib \
      ${linkFlags} \
      -o libpcreposix.0.dylib

    # Verify full 31-symbol macOS libpcre.0.tbd and 4-symbol libpcreposix.0.tbd parity.
    "${t}-nm" -gUj libpcre.0.dylib > pcre.syms
    for sym in \
      _pcre_assign_jit_stack _pcre_callout _pcre_compile _pcre_compile2 \
      _pcre_config _pcre_copy_named_substring _pcre_copy_substring \
      _pcre_dfa_exec _pcre_exec _pcre_free _pcre_free_study \
      _pcre_free_substring _pcre_free_substring_list _pcre_fullinfo \
      _pcre_get_named_substring _pcre_get_stringnumber _pcre_get_stringtable_entries \
      _pcre_get_substring _pcre_get_substring_list _pcre_jit_free_unused_memory \
      _pcre_jit_stack_alloc _pcre_jit_stack_free _pcre_maketables \
      _pcre_malloc _pcre_pattern_to_host_byte_order _pcre_refcount \
      _pcre_stack_free _pcre_stack_guard _pcre_stack_malloc _pcre_study \
      _pcre_version; do
      grep -Fxq "$sym" pcre.syms || { echo "missing libpcre symbol $sym" >&2; exit 1; }
    done

    "${t}-nm" -gUj libpcreposix.0.dylib > posix.syms
    for sym in _regcomp _regerror _regexec _regfree; do
      grep -Fxq "$sym" posix.syms || { echo "missing libpcreposix symbol $sym" >&2; exit 1; }
    done
    runHook postBuild
  '';

  installPhase = ''
    runHook preInstall
    install -Dm755 libpcre.0.dylib "$out/usr/lib/libpcre.0.dylib"
    ln -s libpcre.0.dylib "$out/usr/lib/libpcre.dylib"
    install -Dm755 libpcreposix.0.dylib "$out/usr/lib/libpcreposix.0.dylib"
    ln -s libpcreposix.0.dylib "$out/usr/lib/libpcreposix.dylib"
    install -Dm644 LICENCE "$out/usr/share/doc/kl/libpcre/LICENSE"

    mkdir -p "$dev/include" "$dev/lib/pkgconfig"
    cp pcre.h pcreposix.h "$dev/include/"
    ln -s "$out/usr/lib/libpcre.0.dylib" "$dev/lib/libpcre.dylib"
    ln -s "$out/usr/lib/libpcreposix.0.dylib" "$dev/lib/libpcreposix.dylib"
    cat > "$dev/lib/pkgconfig/libpcre.pc" <<EOF
prefix=$dev
exec_prefix=\''${prefix}
libdir=\''${exec_prefix}/lib
includedir=\''${prefix}/include

Name: libpcre
Version: ${pcre.version}
Description: PCRE - Perl compatible regular expressions C library
Libs: -L\''${libdir} -lpcre
Cflags: -I\''${includedir}
EOF
    cat > "$dev/lib/pkgconfig/libpcreposix.pc" <<EOF
prefix=$dev
exec_prefix=\''${prefix}
libdir=\''${exec_prefix}/lib
includedir=\''${prefix}/include

Name: libpcreposix
Version: ${pcre.version}
Description: PCREPosix - Posix compatible interface to libpcre
Requires: libpcre
Libs: -L\''${libdir} -lpcreposix
Cflags: -I\''${includedir}
EOF

    "${bash}/bin/bash" ${./check-gates.sh} \
      --root "$out" \
      --pkg-name libpcre \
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
    description = "kl system package for libpcre (${arch})";
    license = licenses.bsd3;
    platforms = platforms.unix;
  };
}
