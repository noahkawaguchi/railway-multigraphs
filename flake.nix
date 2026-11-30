{
  inputs.nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";

  outputs = { nixpkgs, ... }: {
    devShells = nixpkgs.lib.genAttrs [ "aarch64-linux" "x86_64-linux" "aarch64-darwin" ] (
      system:
      let
        pkgs = import nixpkgs { inherit system; };
        llvm = pkgs.llvmPackages_22;
      in
      {
        # Use LLVM Clang and libc++ on all platforms, with Clang-Tidy, Clang-Format, and Clangd from
        # the same LLVM version as the compiler
        default = pkgs.mkShell.override { stdenv = llvm.libcxxStdenv; } {
          packages = with pkgs; [
            llvm.clang-tools
            cmake
            codebook
            conan
            jq
            just
          ];
        };
      }
    );
  };
}
