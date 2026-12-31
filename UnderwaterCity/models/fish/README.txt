UnderwaterCity - Low Poly Fish Test Asset

Files:
- underwater_fish.3ds : low-poly fish mesh
- fish.bmp            : 24-bit BMP texture referenced by the 3DS material

Important:
1. Keep underwater_fish.3ds and fish.bmp together in the same folder.
2. The 3DS material name is FishMaterial and its texture filename is fish.bmp.
3. This is a simple static low-poly test model (no animation).
4. Your Model_3DS loader must support 3DS material texture maps and resolve
   the texture filename relative to the model or the working directory.
5. Your GLTexture class must support the image format used by the loader.
