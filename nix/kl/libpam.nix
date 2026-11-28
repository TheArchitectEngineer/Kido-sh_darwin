# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 The kido authors
#
# kl package recipe for libpam (BSD-3-Clause): /usr/lib/libpam.2.dylib from
# OpenPAM matching macOS's install name and ABI versions (compatibility 3.0.0,
# current 3.0.0), strictly zero-GPL.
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
, openpam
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
    name = "libpam";
    version = openpam.version;
    arch = arch;
    license = "BSD-3-Clause";
    summary = "OpenPAM Pluggable Authentication Modules library";
    depends = [ ];
    paths = [
      "usr/lib/libpam.2.dylib"
      "usr/lib/libpam.dylib"
      "usr/share/doc/kl/libpam/LICENSE"
    ];
  };
in
stdenv.mkDerivation {
  pname = "kido-kl-libpam-${arch}";
  inherit (openpam) version src;

  outputs = [ "out" "dev" ];

  nativeBuildInputs = [ autoconf automake libtool pkg-config ];

  configurePhase = ''
    runHook preConfigure
    export DARWIN_SDK_ROOT="${sdk}"
    export PATH="${darwinCrossToolchain}/bin:$PATH"

    if [ ! -x ./configure ]; then
      autoreconf -fi
    fi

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
      --with-modules-dir=/usr/lib/pam \
      --without-doc \
      --without-pam-unix \
      --without-pamtest \
      --without-su
    runHook postConfigure
  '';

  buildPhase = ''
    runHook preBuild
    make -j"$NIX_BUILD_CORES" -C lib/libpam

    "${t}-clang" -arch ${arch} -dynamiclib \
      -Wl,-force_load,lib/libpam/.libs/libpam.a \
      -install_name /usr/lib/libpam.2.dylib \
      -compatibility_version 3.0.0 \
      -current_version 3.0.0 \
      -Wl,-alias,_openpam_ttyconv,_misc_conv \
      ${linkFlags} \
      -o libpam.2.dylib

    # Verify core OpenPAM and POSIX PAM entry points.
    "${t}-nm" -gUj libpam.2.dylib > exported.syms
    for sym in \
      _pam_start _pam_end _pam_authenticate _pam_setcred _pam_acct_mgmt \
      _pam_open_session _pam_close_session _pam_chauthtok \
      _pam_set_item _pam_get_item _pam_strerror _pam_putenv _pam_getenv \
      _pam_getenvlist _pam_set_data _pam_get_data _pam_get_user \
      _pam_get_authtok _pam_prompt _pam_vprompt _pam_info _pam_vinfo \
      _pam_error _pam_verror _pam_setenv _misc_conv \
      _openpam_ttyconv _openpam_nullconv _openpam_borrow_cred \
      _openpam_restore_cred _openpam_free_data _openpam_free_envlist \
      _openpam_get_option _openpam_set_option _openpam_readline \
      _openpam_configure _openpam_dispatch _openpam_dynamic; do
      grep -Fxq "$sym" exported.syms || { echo "missing expected symbol $sym" >&2; exit 1; }
    done
    runHook postBuild
  '';

  installPhase = ''
    runHook preInstall
    install -Dm755 libpam.2.dylib "$out/usr/lib/libpam.2.dylib"
    ln -s libpam.2.dylib "$out/usr/lib/libpam.dylib"
    install -Dm644 LICENSE "$out/usr/share/doc/kl/libpam/LICENSE"

    mkdir -p "$dev/include/security" "$dev/lib/pkgconfig"
    cp include/security/*.h "$dev/include/security/"
    ln -s "$out/usr/lib/libpam.2.dylib" "$dev/lib/libpam.dylib"
    cat > "$dev/lib/pkgconfig/openpam.pc" <<EOF
prefix=$dev
exec_prefix=\''${prefix}
libdir=\''${exec_prefix}/lib
includedir=\''${prefix}/include

Name: OpenPAM
Version: ${openpam.version}
Description: OpenPAM Pluggable Authentication Modules library
Libs: -L\''${libdir} -lpam
Cflags: -I\''${includedir}
EOF

    "${bash}/bin/bash" ${./check-gates.sh} \
      --root "$out" \
      --pkg-name libpam \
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
    description = "kl system package for libpam (${arch})";
    license = licenses.bsd3;
    platforms = platforms.unix;
  };
}
