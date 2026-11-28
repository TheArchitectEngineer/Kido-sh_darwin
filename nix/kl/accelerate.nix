# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 The kido authors
#
# kl package recipe for KidoDarwin's zero-GPL Accelerate.framework
# (BSD-3-Clause AND Apache-2.0):
#   /System/Library/Frameworks/Accelerate.framework/Versions/A/Accelerate
#
# Combines four permissive subsystems linked solely against libSystem.B.dylib:
#   1. CBLAS + BLAS (OpenBLAS, BSD-3-Clause, NO_FORTRAN=1 pure C + ARM64 NEON)
#   2. LAPACK (Netlib CLAPACK 3.2.1, BSD-3-Clause, pure C with 32-bit LP64 int,
#      zero Fortran compiler, plus clean-room Apache-2.0 f2c math runtime)
#   3. BNNS BroadcastMatMul (clean-room Apache-2.0, Float32/Float16/BFloat16)
#   4. Core vDSP + vForce (clean-room Apache-2.0, single/double + radix-2 FFT)
#
# Exports both standard Fortran/CBLAS symbols and Apple's $NEWLAPACK aliases
# (including all 27 Accelerate symbols imported by MLX / libmlx.dylib).
{ stdenv
, lib
, bash
, fetchurl
, perl
, python3
, darwinCrossToolchain
, nativeLd
, libSystem
, appleSdk
, openblas
, targetTriple ? "arm64-apple-darwin20.4"
, arch ? "arm64"
}:

let
  t = "${darwinCrossToolchain}/bin/${targetTriple}";
  sdk = "${appleSdk}/Platforms/MacOSX.platform/Developer/SDKs/MacOSX.sdk";

  clapackSrc = fetchurl {
    url = "https://netlib.org/clapack/clapack-3.2.1-CMAKE.tgz";
    hash = "sha256-Cz94K8JIRdhfNrr7/w8vE4Tcct9zD9pOeSTsGnC6ylo=";
  };

  apacheLicense = builtins.path {
    path = ../../LICENSES/Apache-2.0.txt;
    name = "Apache-2.0.txt";
  };

  # Strictly portable ARMv8.0-A flags for arm64; standard PAC ABI for arm64e.
  archCpuFlags = lib.optionalString (arch == "arm64") "-mcpu=apple-a10 -mno-outline-atomics";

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
    name = "accelerate";
    version = openblas.version;
    arch = arch;
    license = "BSD-3-Clause AND Apache-2.0";
    summary = "Zero-GPL Accelerate.framework (OpenBLAS CBLAS/BLAS, CLAPACK, BNNS, vDSP, vForce)";
    depends = [ ];
    paths = [
      "System/Library/Frameworks/Accelerate.framework"
      "usr/share/doc/kl/accelerate/LICENSE"
    ];
  };
in
stdenv.mkDerivation {
  pname = "kido-kl-accelerate-${arch}";
  version = openblas.version;

  dontUnpack = true;
  outputs = [ "out" "dev" ];

  nativeBuildInputs = [ perl python3 ];

  configurePhase = ''
    runHook preConfigure
    export DARWIN_SDK_ROOT="${sdk}"

    # 1. Stage OpenBLAS and CLAPACK sources.
    mkdir -p "$TMPDIR/openblas" "$TMPDIR/clapack" "$TMPDIR/kido" "$TMPDIR/bin"
    cp -r "${openblas.src}/." "$TMPDIR/openblas/"
    chmod -R u+w "$TMPDIR/openblas"
    tar -xzf "${clapackSrc}" -C "$TMPDIR/clapack" --strip-components=1
    chmod -R u+w "$TMPDIR/clapack"

    # 2. Provide a patched complex.h recognizing __arm64__/__aarch64__ (the pinned
    #    oss-sdk complex.h only checks __arm__/__riscv), and wrap the cross-compiler
    #    for OpenBLAS (strict ARMv8.0-A on arm64, clean -arch on arm64e).
    mkdir -p "$TMPDIR/compat-inc"
    sed 's/#elif defined(__arm__) || defined(__riscv)/#elif defined(__arm__) || defined(__arm64__) || defined(__aarch64__) || defined(__riscv)/' \
      "${sdk}/usr/include/complex.h" > "$TMPDIR/compat-inc/complex.h"

    cat > "$TMPDIR/bin/ob-cc" <<'EOF'
#!${bash}/bin/bash
args=()
for a in "$@"; do
  case "$a" in
    -march=*|-mcpu=*|-mtune=*) continue ;;
  esac
  args+=("$a")
done
exec "${t}-clang" -arch ${arch} ${archCpuFlags} \
  -isysroot "${sdk}" \
  -I"$TMPDIR/compat-inc" \
  -I"${libSystem}/usr/include" \
  -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 \
  -fno-stack-protector \
  -Qunused-arguments \
  "''${args[@]}"
EOF
    chmod +x "$TMPDIR/bin/ob-cc"

    # Expand TMPDIR inside ob-cc now so child make invocations see the literal path.
    sed -i "s|\$TMPDIR|$TMPDIR|g" "$TMPDIR/bin/ob-cc"

    # 3. Prepare patched f2c.h for CLAPACK 3.2.1:
    #    - 32-bit integer/logical/ftnlen matching Apple LP64 $NEWLAPACK ABI
    #    - Redirect f2c return-value BLAS calls to kido_f2c_* adapters over CBLAS
    #    - Empty blaswrap.h so CLAPACK calls OpenBLAS's sgemm_/dgemm_/etc. directly
    mkdir -p "$TMPDIR/clapack-inc"
    "${python3}/bin/python3" - "$TMPDIR/clapack/INCLUDE/f2c.h" "$TMPDIR/clapack-inc/f2c.h" <<'PY'
import sys
src, dst = sys.argv[1], sys.argv[2]
txt = open(src, "r", encoding="utf-8").read()
repls = [
    ("typedef long int integer;", "typedef int integer;"),
    ("typedef unsigned long int uinteger;", "typedef unsigned int uinteger;"),
    ("typedef long int logical;", "typedef int logical;"),
    ("typedef long int flag;", "typedef int flag;"),
    ("typedef long int ftnlen;", "typedef int ftnlen;"),
    ("typedef long int ftnint;", "typedef int ftnint;"),
]
for old, new in repls:
    assert old in txt, f"expected line not found in f2c.h: {old}"
    txt = txt.replace(old, new, 1)

txt += """
/* KidoDarwin: redirect f2c return-value BLAS calls to CBLAS adapters so
 * OpenBLAS exports standard Apple/gfortran ABI while CLAPACK gets f2c ABI. */
#ifndef KIDO_F2C_BLAS_REDIRECT
#define KIDO_F2C_BLAS_REDIRECT
#define sdot_   kido_f2c_sdot_
#define sdsdot_ kido_f2c_sdsdot_
#define snrm2_  kido_f2c_snrm2_
#define sasum_  kido_f2c_sasum_
#define scnrm2_ kido_f2c_scnrm2_
#define scasum_ kido_f2c_scasum_
#define cdotc_  kido_f2c_cdotc_
#define cdotu_  kido_f2c_cdotu_
#define zdotc_  kido_f2c_zdotc_
#define zdotu_  kido_f2c_zdotu_
#define c_abs   kido_f2c_c_abs
#define z_abs   kido_f2c_z_abs
#endif
"""
open(dst, "w", encoding="utf-8").write(txt)
PY
    : > "$TMPDIR/clapack-inc/blaswrap.h"
    runHook postConfigure
  '';

  buildPhase = ''
    runHook preBuild

    # -------------------------------------------------------------------------
    # Step 1: Build OpenBLAS static library (CBLAS + Fortran-ABI BLAS, zero Fortran)
    # -------------------------------------------------------------------------
    make -C "$TMPDIR/openblas" -j"$NIX_BUILD_CORES" libs \
      OSNAME=Darwin \
      ARCH=arm64 \
      BINARY=64 \
      TARGET=ARMV8 \
      CROSS=1 \
      HOSTCC="${stdenv.cc}/bin/cc" \
      CC="$TMPDIR/bin/ob-cc" \
      AR="${t}-ar" \
      RANLIB="${t}-ranlib" \
      NO_FORTRAN=1 \
      NO_LAPACK=1 \
      NO_LAPACKE=1 \
      NO_SHARED=1 \
      NO_WARMUP=1 \
      NO_AFFINITY=1 \
      BUILD_BFLOAT16=0 \
      BUILD_HFLOAT16=0 \
      USE_THREAD=1 \
      USE_LOCKING=1 \
      NUM_THREADS=64 \
      COMMON_OPT="-O2 -fPIC"

    ob_lib=$(ls "$TMPDIR/openblas"/libopenblas*.a | head -n 1)
    [ -f "$ob_lib" ] || { echo "ERROR: libopenblas*.a not produced" >&2; exit 1; }
    cp "$ob_lib" "$TMPDIR/libopenblas.a"
    chmod u+w "$TMPDIR/libopenblas.a"

    # Remove xerbla/lsame objects from libopenblas.a if present so our clean-room
    # non-aborting xerbla_ and lsame_ in kido_f2c_rt.c are the single definition.
    for obj in $("${t}-ar" t "$TMPDIR/libopenblas.a" | grep -E '^(xerbla|lsame)\.o$' || true); do
      "${t}-ar" d "$TMPDIR/libopenblas.a" "$obj"
    done
    "${t}-ranlib" "$TMPDIR/libopenblas.a"

    # -------------------------------------------------------------------------
    # Step 2: Build Netlib CLAPACK 3.2.1 (all 4 precisions, pure C, 32-bit int)
    # -------------------------------------------------------------------------
    mkdir -p "$TMPDIR/clapack-obj"
    "${python3}/bin/python3" - "$TMPDIR/clapack" "$TMPDIR/clapack-inc" "$TMPDIR/clapack-obj" "$NIX_BUILD_CORES" <<'PY'
import concurrent.futures, os, re, subprocess, sys

src_root, inc_dir, obj_dir, ncores = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
cmake_txt = open(os.path.join(src_root, "SRC", "CMakeLists.txt"), "r", encoding="utf-8").read()

# Extract the standard non-XBLAS file groups (ALLAUX, SCLAUX, DZLAUX, SLASRC, DLASRC, CLASRC, ZLASRC).
groups = ["ALLAUX", "SCLAUX", "DZLAUX", "SLASRC", "DLASRC", "CLASRC", "ZLASRC"]
skip_basenames = {"slamch.c", "dlamch.c", "lsame.c", "xerbla.c", "xerbla_array.c", "second.c", "dsecnd.c"}

files = []
seen = set()
for grp in groups:
    m = re.search(rf"set\(\s*{grp}\b(.*?)\)", cmake_txt, re.S)
    assert m, f"missing group {grp} in CLAPACK SRC/CMakeLists.txt"
    body = re.sub(r"#[^\n]*", "", m.group(1))
    for tok in body.split():
        if not tok.endswith(".c") or "$" in tok:
            continue
        base = os.path.basename(tok)
        if base in skip_basenames:
            continue
        full = os.path.normpath(os.path.join(src_root, "SRC", tok))
        if not os.path.isfile(full):
            raise SystemExit(f"missing CLAPACK source file: {full}")
        if full not in seen:
            seen.add(full)
            files.append(full)

print(f"Compiling {len(files)} CLAPACK C source files with {ncores} workers...")

cflags = [
    "${t}-clang",
    "-arch", "${arch}",
    ${lib.optionalString (arch == "arm64") ''"-mcpu=apple-a10", "-mno-outline-atomics",''}
    "-isysroot", "${sdk}",
    "-I" + inc_dir,
    "-I${libSystem}/usr/include",
    "-O2", "-fPIC",
    "-std=gnu89",
    "-U_FORTIFY_SOURCE", "-D_FORTIFY_SOURCE=0",
    "-fno-stack-protector",
    "-Wno-everything",
    "-Wno-implicit-function-declaration",
    "-Wno-implicit-int",
    "-Wno-return-type",
    "-Qunused-arguments",
]

def compile_one(src_path):
    stem = os.path.splitext(os.path.basename(src_path))[0]
    out_obj = os.path.join(obj_dir, stem + ".o")
    res = subprocess.run(cflags + ["-c", src_path, "-o", out_obj], capture_output=True, text=True)
    if res.returncode != 0:
        return (src_path, res.stderr)
    return None

failures = []
with concurrent.futures.ThreadPoolExecutor(max_workers=ncores) as ex:
    for err in ex.map(compile_one, files):
        if err is not None:
            failures.append(err)

if failures:
    for p, msg in failures[:10]:
        print(f"COMPILE FAIL {p}:\n{msg}", file=sys.stderr)
    raise SystemExit(f"{len(failures)} CLAPACK files failed to compile")

# Record which CLAPACK functions are safe for direct $NEWLAPACK aliasing
# (all subroutines, double-precision functions, integer/logical functions; skip
# f2c real-returning functions promoted to doublereal which need float wrappers).
alias_candidates = []
for src_path in files:
    txt = open(src_path, "r", encoding="utf-8", errors="ignore").read()
    # Find global function definitions matching foo_(...)
    for m in re.finditer(r"^(?:(?:/\*[^*]*\*/\s*)*)(int|doublereal|integer|logical|VOID)\s+([a-z][a-z0-9_]*_)\s*\(", txt, re.M):
        ret_ty, sym = m.group(1), m.group(2)
        base = sym[:-1]
        if base in ("slamch", "dlamch", "second", "dsecnd"):
            continue
        # Skip f2c single/complex REAL functions returning doublereal instead of float.
        if ret_ty == "doublereal" and base[0] in ("s", "c"):
            continue
        # Skip complex hidden-pointer VOID functions (c*/z* functions returning complex by pointer).
        if ret_ty == "VOID" and ("/* Complex */" in m.group(0) or "/* Double Complex */" in m.group(0)):
            continue
        alias_candidates.append(sym)

with open(os.path.join(obj_dir, "clapack_alias_syms.txt"), "w", encoding="utf-8") as fh:
    for s in sorted(set(alias_candidates)):
        fh.write(s + "\n")
print(f"Recorded {len(set(alias_candidates))} CLAPACK $NEWLAPACK alias candidates")
PY

    find "$TMPDIR/clapack-obj" -name '*.o' | LC_ALL=C sort > "$TMPDIR/clapack_objs.list"
    xargs "${t}-ar" rcs "$TMPDIR/libclapack.a" < "$TMPDIR/clapack_objs.list"
    "${t}-ranlib" "$TMPDIR/libclapack.a"

    # -------------------------------------------------------------------------
    # Step 3: Compile KidoDarwin clean-room modules (f2c runtime, BNNS, vDSP, vForce)
    # -------------------------------------------------------------------------
    KIDO_CFLAGS="-arch ${arch} ${archCpuFlags} -isysroot ${sdk} -I${libSystem}/usr/include -std=c11 -O2 -fPIC -Wall -Wextra -Werror -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 -fno-stack-protector -Qunused-arguments"
    for mod in kido_f2c_rt kido_bnns kido_vdsp kido_vforce; do
      "${t}-clang" $KIDO_CFLAGS -c "${./accelerate}/$mod.c" -o "$TMPDIR/kido/$mod.o"
    done

    # -------------------------------------------------------------------------
    # Step 4: Generate Mach-O $NEWLAPACK alias list covering CBLAS, BLAS, LAPACK
    # -------------------------------------------------------------------------
    "${t}-nm" -g --defined-only "$TMPDIR/libopenblas.a" > "$TMPDIR/openblas.nm"
    "${t}-nm" -g --defined-only "$TMPDIR/libclapack.a" > "$TMPDIR/clapack.nm"

    "${python3}/bin/python3" - "$TMPDIR/openblas.nm" "$TMPDIR/clapack.nm" "$TMPDIR/clapack-obj/clapack_alias_syms.txt" "$TMPDIR/newlapack.aliases" <<'PY'
import re, sys

ob_nm, cl_nm, cl_cand_path, out_path = sys.argv[1:5]

def defined_text_syms(path):
    syms = set()
    for line in open(path, "r", encoding="utf-8", errors="ignore"):
        parts = line.split()
        if len(parts) >= 3 and parts[1] == "T":
            syms.add(parts[2])
    return syms

ob_syms = defined_text_syms(ob_nm)
cl_syms = defined_text_syms(cl_nm)
cl_cand = {"_" + l.strip() for l in open(cl_cand_path, "r", encoding="utf-8") if l.strip()}

aliases = {}

# 1. All OpenBLAS cblas_* functions -> _cblas_*$NEWLAPACK
for sym in sorted(ob_syms):
    if sym.startswith("_cblas_"):
        aliases[sym + "$NEWLAPACK"] = sym

# 2. All standard Fortran-ABI BLAS functions from OpenBLAS -> _<name>$NEWLAPACK
blas_re = re.compile(r"^_([sdcz][a-z0-9]+|i[sdcz]amax|lsame)_$")
for sym in sorted(ob_syms):
    if blas_re.match(sym):
        # Skip single/complex dot/norm/asum complex-returning aliases only if mismatched;
        # OpenBLAS exports standard C/Apple ABI for float/complex returns.
        target = sym[:-1] + "$NEWLAPACK"
        aliases.setdefault(target, sym)

# 3. All verified CLAPACK routines -> _<name>$NEWLAPACK
for sym in sorted(cl_syms & cl_cand):
    if sym.endswith("_") and not sym.endswith("__"):
        target = sym[:-1] + "$NEWLAPACK"
        aliases.setdefault(target, sym)

# Also alias _lsame_ -> _lsame$NEWLAPACK and _xerbla_ -> _xerbla$NEWLAPACK
aliases.setdefault("_lsame$NEWLAPACK", "_lsame_")
aliases.setdefault("_xerbla$NEWLAPACK", "_xerbla_")

with open(out_path, "w", encoding="utf-8") as fh:
    for alias_sym, orig_sym in sorted(aliases.items()):
        fh.write(f"{orig_sym} {alias_sym}\n")

print(f"Generated {len(aliases)} $NEWLAPACK Mach-O symbol aliases")
PY

    # -------------------------------------------------------------------------
    # Step 5: Link canonical Accelerate.framework dylib
    # -------------------------------------------------------------------------
    "${t}-clang" -arch ${arch} -dynamiclib \
      -Wl,-force_load,"$TMPDIR/libopenblas.a" \
      -Wl,-force_load,"$TMPDIR/libclapack.a" \
      "$TMPDIR/kido/kido_f2c_rt.o" \
      "$TMPDIR/kido/kido_bnns.o" \
      "$TMPDIR/kido/kido_vdsp.o" \
      "$TMPDIR/kido/kido_vforce.o" \
      -Wl,-alias_list,"$TMPDIR/newlapack.aliases" \
      -install_name /System/Library/Frameworks/Accelerate.framework/Versions/A/Accelerate \
      -compatibility_version 1.0.0 \
      -current_version 4.0.0 \
      ${linkFlags} \
      -o "$TMPDIR/Accelerate"

    # -------------------------------------------------------------------------
    # Step 6: Verify ALL 27 MLX imports + CBLAS + BNNS + vDSP + vForce exports
    # -------------------------------------------------------------------------
    "${t}-nm" -gUj "$TMPDIR/Accelerate" > "$TMPDIR/exported.syms"
    sym_count=$(wc -l < "$TMPDIR/exported.syms")
    echo "Accelerate ($arch) exported $sym_count global symbols"

    for sym in \
      _BNNSFilterApplyTwoInput \
      _BNNSFilterCreateLayerBroadcastMatMul \
      _BNNSFilterDestroy \
      '_cblas_cgemm$NEWLAPACK' \
      '_cblas_dgemm$NEWLAPACK' \
      '_cblas_sgemm$NEWLAPACK' \
      '_cblas_zgemm$NEWLAPACK' \
      _cblas_sgemm _cblas_dgemm _cblas_cgemm _cblas_zgemm \
      _cblas_sgemv _cblas_dgemv _cblas_saxpy _cblas_daxpy \
      _cblas_sdot _cblas_ddot _cblas_snrm2 _cblas_dnrm2 \
      _cblas_sscal _cblas_dscal _cblas_scopy _cblas_dcopy \
      _cblas_sger _cblas_dger _cblas_strsm _cblas_dtrsm \
      _cblas_ssyrk _cblas_dsyrk \
      '_cgeev$NEWLAPACK' '_cgesdd$NEWLAPACK' '_cheevd$NEWLAPACK' \
      '_dgeev$NEWLAPACK' '_dgeqrf$NEWLAPACK' '_dgesdd$NEWLAPACK' \
      '_dgetrf$NEWLAPACK' '_dgetri$NEWLAPACK' '_dorgqr$NEWLAPACK' \
      '_dpotrf$NEWLAPACK' '_dsyevd$NEWLAPACK' '_dtrtri$NEWLAPACK' \
      '_sgeev$NEWLAPACK' '_sgeqrf$NEWLAPACK' '_sgesdd$NEWLAPACK' \
      '_sgetrf$NEWLAPACK' '_sgetri$NEWLAPACK' '_sorgqr$NEWLAPACK' \
      '_spotrf$NEWLAPACK' '_ssyevd$NEWLAPACK' '_strtri$NEWLAPACK' \
      _cgeev_ _cgesdd_ _cheevd_ _dgeev_ _dgeqrf_ _dgesdd_ _dgetrf_ _dgetri_ \
      _dorgqr_ _dpotrf_ _dsyevd_ _dtrtri_ _sgeev_ _sgeqrf_ _sgesdd_ _sgetrf_ \
      _sgetri_ _sorgqr_ _spotrf_ _ssyevd_ _strtri_ \
      _vDSP_vadd _vDSP_vsub _vDSP_vmul _vDSP_vdiv _vDSP_vma _vDSP_vsma \
      _vDSP_vsadd _vDSP_vsmul _vDSP_dotpr _vDSP_svesq _vDSP_sve _vDSP_meanv \
      _vDSP_maxv _vDSP_minv _vDSP_vclip _vDSP_vabs _vDSP_vneg _vDSP_vclr \
      _vDSP_vfill _vDSP_mmul _vDSP_mtrans \
      _vDSP_vaddD _vDSP_vsubD _vDSP_vmulD _vDSP_vdivD _vDSP_vmaD _vDSP_vsmaD \
      _vDSP_vsaddD _vDSP_vsmulD _vDSP_dotprD _vDSP_svesqD _vDSP_sveD _vDSP_meanvD \
      _vDSP_maxvD _vDSP_minvD _vDSP_vclipD _vDSP_vabsD _vDSP_vnegD _vDSP_vclrD \
      _vDSP_vfillD _vDSP_mmulD _vDSP_mtransD \
      _vDSP_create_fftsetup _vDSP_destroy_fftsetup _vDSP_fft_zip _vDSP_fft_zrip \
      _vDSP_create_fftsetupD _vDSP_destroy_fftsetupD _vDSP_fft_zipD _vDSP_fft_zripD \
      _vvexpf _vvexp _vvlogf _vvlog _vvlog1pf _vvlog1p _vvexpm1f _vvexpm1 \
      _vvpowf _vvpow _vvsqrtf _vvsqrt _vvrsqrtf _vvrsqrt _vvrecf _vvrec \
      _vvsinf _vvsin _vvcosf _vvcos _vvtanf _vvtan _vvtanhf _vvtanh \
      _vvsinhf _vvsinh _vvcoshf _vvcosh _vvsincosf _vvsincos \
      _vvfabsf _vvfabs _vvceilf _vvceil _vvfloorf _vvfloor; do
      grep -Fxq "$sym" "$TMPDIR/exported.syms" || { echo "ERROR: missing expected Accelerate symbol: $sym" >&2; exit 1; }
    done

    runHook postBuild
  '';

  installPhase = ''
    runHook preInstall
    fw="$out/System/Library/Frameworks/Accelerate.framework"
    mkdir -p "$fw/Versions/A" "$out/usr/share/doc/kl/accelerate"
    install -Dm755 "$TMPDIR/Accelerate" "$fw/Versions/A/Accelerate"
    ln -s A "$fw/Versions/Current"
    ln -s Versions/Current/Accelerate "$fw/Accelerate"

    if LC_ALL=C grep -qF '/nix/store/' "$fw/Versions/A/Accelerate"; then
      echo "ERROR: /nix/store/ path leaked into Accelerate dylib" >&2
      exit 1
    fi

    # Bundle all upstream permissive license texts cleanly.
    {
      echo "=== OpenBLAS ${openblas.version} (BSD-3-Clause) ==="
      cat "$TMPDIR/openblas/LICENSE"
      echo ""
      echo "=== Netlib CLAPACK 3.2.1 (BSD-3-Clause) ==="
      cat "$TMPDIR/clapack/COPYING"
      echo ""
      echo "=== KidoDarwin Accelerate BNNS / vDSP / vForce / f2c runtime (Apache-2.0) ==="
      cat "${apacheLicense}"
    } > "$out/usr/share/doc/kl/accelerate/LICENSE"
    chmod 644 "$out/usr/share/doc/kl/accelerate/LICENSE"

    # Populate dev output with exported symbol list and framework dylib link.
    mkdir -p "$dev/share/accelerate" "$dev/lib"
    cp "$TMPDIR/exported.syms" "$dev/share/accelerate/Accelerate.exports"
    ln -s "$out/System/Library/Frameworks/Accelerate.framework/Versions/A/Accelerate" "$dev/lib/Accelerate"

    "${bash}/bin/bash" ${./check-gates.sh} \
      --root "$out" \
      --pkg-name accelerate \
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
    description = "kl system package for zero-GPL Accelerate.framework (${arch})";
    license = [ licenses.bsd3 licenses.asl20 ];
    platforms = platforms.unix;
  };
}
