{
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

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
            # Make the tools use libc++ headers on all platforms to match the compiler
            (llvm.clang-tools.override { enableLibcxx = true; })

            ast-grep
            cmake
            codebook
            conan
            just
          ];
        };
      }
    );
  };
}
