{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  packages = with pkgs; [
    cmake
    ninja
    gcc
    python3
    git
    pkg-config
    zlib
    zstd
    libxml2
    libffi
    ncurses
  ];

  shellHook = ''
    export LTHL_LLVM_ROOT=/home/cborek/git/lthl/llvm-project
    export LTHL_LLVM_BUILD="$LTHL_LLVM_ROOT/build"
    export PATH="$LTHL_LLVM_BUILD/bin:$PATH"

    echo "LTHL LLVM source: $LTHL_LLVM_ROOT"
    echo "LTHL LLVM build:  $LTHL_LLVM_BUILD"

    if [ ! -x "$LTHL_LLVM_BUILD/bin/llvm-mc" ]; then
      echo "llvm-mc not built yet; configure and build from the source tree."
    fi
  '';
}