{
  description = "so_long";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs";

  outputs = { self, nixpkgs }: {
    devShells = {
      default = { system }: import nixpkgs {
        inherit system;
        overlays = [
          (final: prev: {
            so_longEnv = prev.mkShell {
              name = "so_long";
              buildInputs = with final; [
                xorg.libX11
                xorg.xorgproto
                xorg.libXext
                libbsd
                libmd
                xorg.libxcb
                xorg.libXau
                xorg.libXdmcp
              ];
              shellHook = ''
                # export NIX_LDFLAGS="$NIX_LDFLAGS -L${final.xorg.libX11.dev}/include -L${final.xorg.libXext.dev}/include"
              '';
            };
          })
        ];
      };
    };
  };
}
