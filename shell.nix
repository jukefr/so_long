{
  pkgs ? import <nixpkgs> { },
}:

pkgs.mkShell {
  name = "so_long";
  buildInputs = with pkgs; [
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
    # export NIX_LDFLAGS="$NIX_LDFLAGS -L${pkgs.xorg.libX11.dev}/include -L${pkgs.xorg.libXext.dev}/include"
  '';
}
