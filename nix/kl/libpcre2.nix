# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 The kido authors
#
# kl package recipe for libpcre2 (BSD-3-Clause): /usr/lib/libpcre2-8.0.dylib
# and /usr/lib/libpcre2-posix.3.dylib matching macOS's install names and ABI
# versions. SLJIT is disabled on arm64 (strict ARMv8.0-A ISA compliance) and
# arm64e (avoiding unsigned JIT function pointer PAC faults on XNU) while
# keeping all pcre2_jit_*_8 entry points exported cleanly.
{ stdenv
, lib
, bash
, darwinCrossToolchain
, nativeLd
, libSystem
, pcre2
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
    name = "libpcre2";
    version = pcre2.version;
    arch = arch;
    license = "BSD-3-Clause";
    summary = "Perl Compatible Regular Expressions library (version 2)";
    depends = [ ];
    paths = [
      "usr/lib/libpcre2-8.0.dylib"
      "usr/lib/libpcre2-8.dylib"
      "usr/lib/libpcre2-posix.3.dylib"
      "usr/lib/libpcre2-posix.dylib"
      "usr/share/doc/kl/libpcre2/LICENSE"
    ];
  };
in
stdenv.mkDerivation {
  pname = "kido-kl-libpcre2-${arch}";
  inherit (pcre2) version src;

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
      --enable-pcre2-8 \
      --disable-pcre2-16 \
      --disable-pcre2-32 \
      --enable-unicode \
      --disable-jit \
      --disable-pcre2grep-libz \
      --disable-pcre2grep-libbz2 \
      --disable-pcre2test-libedit \
      --disable-pcre2test-libreadline
    runHook postConfigure
  '';

  buildPhase = ''
    runHook preBuild
    make -j"$NIX_BUILD_CORES" libpcre2-8.la libpcre2-posix.la

    "${t}-clang" -arch ${arch} -dynamiclib \
      -Wl,-force_load,.libs/libpcre2-8.a \
      -install_name /usr/lib/libpcre2-8.0.dylib \
      -compatibility_version 12.0.0 \
      -current_version 12.2.0 \
      ${linkFlags} \
      -o libpcre2-8.0.dylib

    "${t}-clang" -arch ${arch} -dynamiclib \
      -Wl,-force_load,.libs/libpcre2-posix.a \
      -install_name /usr/lib/libpcre2-posix.3.dylib \
      -compatibility_version 4.0.0 \
      -current_version 4.4.0 \
      ./libpcre2-8.0.dylib \
      ${linkFlags} \
      -o libpcre2-posix.3.dylib

    # Verify core symbols including JIT API entry points and POSIX wrappers.
    "${t}-nm" -gUj libpcre2-8.0.dylib > pcre2.syms
    for sym in \
      _pcre2_compile_8 _pcre2_code_free_8 _pcre2_match_8 _pcre2_dfa_match_8 \
      _pcre2_match_data_create_from_pattern_8 _pcre2_match_data_free_8 \
      _pcre2_get_ovector_pointer_8 _pcre2_get_error_message_8 _pcre2_config_8 \
      _pcre2_pattern_info_8 _pcre2_substitute_8 _pcre2_jit_compile_8 \
      _pcre2_jit_match_8 _pcre2_jit_stack_create_8 _pcre2_jit_stack_free_8 \
      _pcre2_jit_stack_assign_8 _pcre2_jit_free_unused_memory_8; do
      grep -Fxq "$sym" pcre2.syms || { echo "missing libpcre2-8 symbol $sym" >&2; exit 1; }
    done

    "${t}-nm" -gUj libpcre2-posix.3.dylib > posix.syms
    for sym in _pcre2_regcomp _pcre2_regerror _pcre2_regexec _pcre2_regfree; do
      grep -Fxq "$sym" posix.syms || { echo "missing libpcre2-posix symbol $sym" >&2; exit 1; }
    done
    runHook postBuild
  '';

  installPhase = ''
    runHook preInstall
    install -Dm755 libpcre2-8.0.dylib "$out/usr/lib/libpcre2-8.0.dylib"
    ln -s libpcre2-8.0.dylib "$out/usr/lib/libpcre2-8.dylib"
    install -Dm755 libpcre2-posix.3.dylib "$out/usr/lib/libpcre2-posix.3.dylib"
    ln -s libpcre2-posix.3.dylib "$out/usr/lib/libpcre2-posix.dylib"
    install -Dm644 LICENCE.md "$out/usr/share/doc/kl/libpcre2/LICENSE"

    mkdir -p "$dev/include" "$dev/lib/pkgconfig"
    cp src/pcre2.h src/pcre2posix.h "$dev/include/"
    ln -s "$out/usr/lib/libpcre2-8.0.dylib" "$dev/lib/libpcre2-8.dylib"
    ln -s "$out/usr/lib/libpcre2-posix.3.dylib" "$dev/lib/libpcre2-posix.dylib"
    cat > "$dev/lib/pkgconfig/libpcre2-8.pc" <<EOF
prefix=$dev
exec_prefix=\''${prefix}
libdir=\''${exec_prefix}/lib
includedir=\''${prefix}/include

Name: libpcre2-8
Version: ${pcre2.version}
Description: PCRE2 - Perl compatible regular expressions C library (8 bit)
Libs: -L\''${libdir} -lpcre2-8
Cflags: -I\''${includedir}
EOF
    cat > "$dev/lib/pkgconfig/libpcre2-posix.pc" <<EOF
prefix=$dev
exec_prefix=\''${prefix}
libdir=\''${exec_prefix}/lib
includedir=\''${prefix}/include

Name: libpcre2-posix
Version: ${pcre2.version}
Description: Posix compatible interface to libpcre2-8
Requires: libpcre2-8
Libs: -L\''${libdir} -lpcre2-posix
Cflags: -I\''${includedir}
EOF

    "${bash}/bin/bash" ${./check-gates.sh} \
      --root "$out" \
      --pkg-name libpcre2 \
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
    description = "kl system package for libpcre2 (${arch})";
    license = licenses.bsd3;
    platforms = platforms.unix;
  };
}
