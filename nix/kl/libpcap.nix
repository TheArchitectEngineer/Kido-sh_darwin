# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 The kido authors
#
# kl package recipe for libpcap (BSD-3-Clause): /usr/lib/libpcap.A.dylib
# matching macOS's install name and ABI versions (compatibility 1.0.0, current
# 1.0.0), built from upstream libpcap against Darwin BPF.
{ stdenv
, lib
, bash
, flex
, bison
, darwinCrossToolchain
, nativeLd
, libSystem
, libpcap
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
    name = "libpcap";
    version = libpcap.version;
    arch = arch;
    license = "BSD-3-Clause";
    summary = "Portable packet capture library";
    depends = [ ];
    paths = [
      "usr/lib/libpcap.A.dylib"
      "usr/lib/libpcap.dylib"
      "usr/share/doc/kl/libpcap/LICENSE"
    ];
  };
in
stdenv.mkDerivation {
  pname = "kido-kl-libpcap-${arch}";
  inherit (libpcap) version src;

  outputs = [ "out" "dev" ];

  nativeBuildInputs = [ flex bison ];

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
      --with-pcap=bpf \
      --disable-universal \
      --disable-shared \
      --disable-dbus \
      --disable-rdma \
      --disable-bluetooth \
      --disable-usb \
      --without-libnl \
      --disable-remote
    runHook postConfigure
  '';

  buildPhase = ''
    runHook preBuild
    make -j"$NIX_BUILD_CORES" libpcap.a

    "${t}-clang" -arch ${arch} -dynamiclib \
      -Wl,-force_load,libpcap.a \
      -install_name /usr/lib/libpcap.A.dylib \
      -compatibility_version 1.0.0 \
      -current_version 1.0.0 \
      ${linkFlags} \
      -o libpcap.A.dylib

    # Verify core POSIX/BPF capture and filter symbols.
    "${t}-nm" -gUj libpcap.A.dylib > exported.syms
    for sym in \
      _bpf_dump _bpf_filter _bpf_image _bpf_validate \
      _pcap_activate _pcap_breakloop _pcap_close _pcap_compile \
      _pcap_create _pcap_datalink _pcap_dispatch _pcap_dump \
      _pcap_dump_close _pcap_dump_open _pcap_findalldevs _pcap_freealldevs \
      _pcap_freecode _pcap_geterr _pcap_lib_version _pcap_loop \
      _pcap_next _pcap_next_ex _pcap_open_dead _pcap_open_live \
      _pcap_open_offline _pcap_setfilter _pcap_statustostr; do
      grep -Fxq "$sym" exported.syms || { echo "missing expected symbol $sym" >&2; exit 1; }
    done
    runHook postBuild
  '';

  installPhase = ''
    runHook preInstall
    install -Dm755 libpcap.A.dylib "$out/usr/lib/libpcap.A.dylib"
    ln -s libpcap.A.dylib "$out/usr/lib/libpcap.dylib"
    install -Dm644 LICENSE "$out/usr/share/doc/kl/libpcap/LICENSE"

    mkdir -p "$dev/include/pcap" "$dev/lib/pkgconfig"
    cp pcap.h pcap-bpf.h pcap-namedb.h "$dev/include/"
    cp pcap/*.h "$dev/include/pcap/"
    ln -s "$out/usr/lib/libpcap.A.dylib" "$dev/lib/libpcap.dylib"
    cat > "$dev/lib/pkgconfig/libpcap.pc" <<EOF
prefix=$dev
exec_prefix=\''${prefix}
libdir=\''${exec_prefix}/lib
includedir=\''${prefix}/include

Name: libpcap
Version: ${libpcap.version}
Description: Platform-independent network traffic capture library
Libs: -L\''${libdir} -lpcap
Cflags: -I\''${includedir}
EOF

    "${bash}/bin/bash" ${./check-gates.sh} \
      --root "$out" \
      --pkg-name libpcap \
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
    description = "kl system package for libpcap (${arch})";
    license = licenses.bsd3;
    platforms = platforms.unix;
  };
}
