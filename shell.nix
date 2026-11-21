{pkgs ? import <nixpkgs> {}}:

pkgs.mkShell
{
  buildInputs = with pkgs; [
    glm
    glfw
    libGL
    cmake
    gcc
    pkg-config
    assimp
  ];
}
