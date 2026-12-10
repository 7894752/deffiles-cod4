# deffiles - Call of Duty 4 converter plugins (source reconstruction)

C and C++ source for the sixteen converter DLLs in the `deffiles` folder of the Call of Duty 4: Modern Warfare mod tools
(version 1.0). The asset manager loads these plugins to turn its entries (`.gdf` data) into game files. Compiled with the
original compilers and flags, the source links to DLLs that are byte-identical to the shipped ones once the link timestamps
are restored: 16 of 16 DLLs.

This project is not affiliated with or endorsed by Activision, Infinity Ward, id Software or NVIDIA. No game data, no original
binary and no Microsoft, NVIDIA or Xbox SDK file is part of this source tree.

## The plugins

| DLL | Compiler | What it does |
|---|---|---|
| `xmodel.dll` | VC8 SP1 | Builds models from exported model files: bones, LODs, surfaces, collision and physics data. |
| `xanim.dll` | VC8 SP1 | Builds animations from exported animation files: bone parts, frames, notetracks and delta tracks. |
| `material.dll` | VC8 SP1 | Builds PC materials and their images: techniques, TGA/JPEG/DDS loading, mipmaps, DXT compression (NVIDIA nvDXT), normal maps, wavelet compression. |
| `material_xenon.dll` | VC8 SP1 | The same material and image converter for the Xbox 360 build (big-endian image files, Xbox 360 texture formats). |
| `material_properties.dll` | VC8 SP1 | Writes a material's properties record (surface flags and contents from its info parms) followed by a checksum of the entry's keys and values. |
| `light.dll` | VC7.1 | Builds light definitions with their attenuation images (PC). |
| `light_xenon.dll` | VC7.1 | The same light converter for the Xbox 360 build. |
| `level.dll` | VC8 SP1 | Reads a compiled `.d3dbsp` and writes the layered-material assets and the level's CSV variable file. |
| `textfactory.dll` | VC7.1 | Expands text templates with symbols and expressions into game text files. |
| `weapon.dll` | VC8 SP1 | Writes weapon definitions and registers their model, animation and effect dependencies. |
| `character.dll` | VC7.1 | Writes a character script (`.gsc`) that sets the character's models and attaches parts to their tags. |
| `aitype.dll` | VC8 SP1 | Writes an AI type script (`.gsc`) together with its level-editor entity definition. |
| `mptype.dll` | VC8 SP1 | Writes a multiplayer type script (`.gsc`) that picks one of its characters at random. |
| `xmodelalias.dll` | VC7.1 | Writes a model alias script (`.gsc`) that returns the list of models to choose from. |
| `configstringconvert.dll` | VC7.1 | Writes an entry as a configstring file (`\key\value` pairs). |
| `defaultconvert.dll` | VC7.1 | The converter for entries without their own plugin: writes the entry's keys and values to a text file. |

## Building

```bat
python -I build\build.py --module all --vc71 <dir> --sdk71 <dir> --vc8 <dir> --sdk8 <dir> --dxsdk-dec2004 <dir> ^
    --dxsdk-jun2007 <dir> --dxsdk-aug2007 <dir> --nvdds <dir> --xdk-4802 <dir> --xdk-6132 <dir>
python -I build\build.py --module xmodelalias --vc71 <dir> --sdk71 <dir>
```

`build.py` uses only Python 3's standard library and can be run from any working directory. For each module it compiles every
translation unit listed in `build/sources/<module>.json` with its recorded flags, builds the static libraries the manifest
names, links the DLL into `build/out/<module>/` (or `--out <dir>/<module>`), embeds the side-by-side manifest where the original
has one, and prints the SHA-256 of the result next to the SHA-256 of the original. It never runs or loads what it builds.

Every link writes its own timestamps (COFF header, export directory and debug directory) and its own debug GUID and age into
the DLL. The build writes `<module>_stamped.dll`, a copy that carries the recorded values of the original in those fields,
and prints

```
Stamped SHA256: <sha256>
Original SHA256: <sha256>
RESULT: IDENTICAL
```

With `--originals <dir>` (a folder with your own copies of the original DLLs) it also prints the number of differing bytes of
the raw and the stamped DLL. `--only <obj>...` recompiles only the named objects and reuses the others.

Every folder can also be given as an environment variable, or in `build/paths.local.json` (a JSON object with the variable names
as keys). A module that needs a folder you did not give stops with the name of the missing option.

| Option | Variable | Folder | Used by |
|---|---|---|---|
| `--vc71` | `DEFFILES_VC71` | `Vc7` of Visual C++ .NET 2003: `bin/` (`cl.exe` 13.10.3077, `link.exe`, `lib.exe`), `include/`, `lib/` | VC7.1 plugins, nvDXT objects of `material*.dll` |
| `--sdk71` | `DEFFILES_SDK71` | Platform SDK headers in `include/` and the import libraries in `lib/` listed in `build/toolchains.json` | VC7.1 plugins, nvDXT objects of `material*.dll` |
| `--vc8` | `DEFFILES_VC8` | VC folder of Visual C++ 2005 SP1: `bin/` (`cl.exe` 14.00.50727.762, `link.exe`, `lib.exe`, `mt.exe`), `include/`, `lib/`, with `../Common7/IDE` | VC8 plugins |
| `--sdk8` | `DEFFILES_SDK8` | Microsoft Platform SDK for Windows Server 2003 R2 (March 2006): `Include/`, `Lib/` | VC8 plugins |
| `--dxsdk-dec2004` | `DEFFILES_DXSDK_DEC2004` | DirectX 9.0c SDK (December 2004): `Include/` | `light*.dll`, nvDXT objects of `material*.dll` |
| `--dxsdk-jun2007` | `DEFFILES_DXSDK_JUN2007` | DirectX SDK (June 2007): `Lib/x86/d3dx9.lib` (89,010 bytes, `691c3241492bac2ba3aab5fcfcdeb9fa42a4bbd481c0232d5c70f486991ea7b1`) | `xmodel.dll` |
| `--dxsdk-aug2007` | `DEFFILES_DXSDK_AUG2007` | DirectX SDK (August 2007): `Include/` | `material*.dll`, `material_properties.dll` |
| `--nvdds` | `DEFFILES_NVDDS` | `LIBS` folder of NVIDIA DDS Utilities 7.83.0629.1500: `inc/` | `light*.dll`, `material*.dll` |
| `--xdk-4802` | `DEFFILES_XDK_4802` | Xbox 360 XDK 4802: `include/win32/`, `lib/win32/xgraphics.lib` (`eedb8299d806390b1500dd90990bed90e3d26e8403802ea53c12d26188f8644d`), `lib/win32/d3d9.lib` (`454d2b8854ed97138cf0092862ec7a50e88dc45176cf84eaf3de5c6dd793673d`) | `light_xenon.dll` |
| `--xdk-6132` | `DEFFILES_XDK_6132` | Xbox 360 XDK 6132: `include/xbox/`, `lib/win32/vs2005/xgraphics.lib` (`03d1af7bb9bede4844dbab332414c2d83203d4f89fa868724f072744cc30d79b`), `lib/win32/vs2005/d3d9.lib` (`e8e77ce830c50fc483051b21478aaf0c2ec545e8a81a44d34d8b14491fb2cd8d`) | `material_xenon.dll` |
| `--originals` | `DEFFILES_ORIGINALS` | optional: your own copies of the original DLLs | comparison only |

`build/toolchains.json` records the SHA-256 of every compiler, linker, librarian, manifest tool, CRT and import library file;
the build stops if one of them differs. Other compiler or SDK versions compile, but give different code, imports or Rich
headers. The SDK packages only need to be extracted, not installed; only headers and the listed libraries are read.

Expected stamped SHA-256 (equal to the shipped DLLs, 16 of 16):

| DLL | SHA-256 |
|---|---|
| aitype.dll | f7e50640a5a994bf004d0d955a388a84e62e36c6cbbfd19acab0f373d636c7cf |
| character.dll | cf36ba8e304445d402b2f45999ca8ec9453f39cec61fe7148dd5cf996e016e30 |
| configstringconvert.dll | 2001ba238441c934fe501d342c90da638f63d4b24628fca581743783af5dd5f5 |
| defaultconvert.dll | bc3305f0a1a91a73799f7b16896f3c5502948b2f8fbed481b2447a41f33dee12 |
| level.dll | fd330870097027263213acc4163ce589ca8fcda86233be9a27516e46738a899b |
| light.dll | b672ad3be974f98590709b0f849ae0f354c37875625205ad7721e3df5c36f98d |
| light_xenon.dll | c8cc3a39fccc1adb2c6f4c824f95568e1e90db22e700d2c071077653fa4b9663 |
| material.dll | 936bbde2a3cc223f72bf154ea529d48dfc13dfbe85b959852449efe92ce80e9c |
| material_properties.dll | 07ed769223f033b5c5d88e7873f5316620762694efbf9f75a6fc742600a7fd52 |
| material_xenon.dll | 7746061d50ac186d4131359a9603f1aa562a7265c15010c95dc09fdb146a04c5 |
| mptype.dll | 83c21c6dfb06398b92b2d7cb9841d51029e488347a729c098e7213ce2299c195 |
| textfactory.dll | 6f1ea2d50bd0e3d8e10abd013507d2a963a2431fd485641d833a76681acc4668 |
| weapon.dll | f3ecb5311815cc30ad2c719aec8fe921e157a26d5d3a210ffe80773291c0a802 |
| xanim.dll | 0aad656d14b48aa39dc77b6cbdc6278f2bda8c1e263a9202e66d739950425bbd |
| xmodel.dll | b825b9517038e05b2435746753022e6110f947d9c10458478368ce64f175a3e0 |
| xmodelalias.dll | 258dc44e2059bbcf774ae13bc3463d31b0fd64b01bf38e0726e904898ea1cbd8 |

## Layout

- `build/build.py`, `build/toolchains.json`, `build/sources/<module>.json` - the build (see above).
- `src/<plugin>/` - the files of one plugin.
- `src/shared/`, `src/common/`, `src/universal/` - code compiled into several plugins: assertion handling (`shared/vc71`,
  `shared/vc8`, `shared/vc8_2007` for the three compiler and source generations), converter utilities, rounding helpers,
  script parsing (`universal/q_parse.h`) and expression evaluation.
- `src/xconverter/` - the script parser, script reader and model headers shared by `xmodel.dll` and `xanim.dll`.
- `src/material_common/` - the image and material code shared by `material.dll` and `material_xenon.dll`; `src/material/` also
  holds files that both material plugins compile.
- `src/thirdparty/` - third-party libraries (see below).

Each plugin is compiled with `<NAME>_EXPORTS` defined (for example `XMODEL_EXPORTS`, `MATERIAL_XENON_EXPORTS`). Where one shared
file was built slightly differently into different plugins, the difference is written as a conditional on that define, with a
comment naming the plugins. Examples are the recorded source paths of assertion messages (`xmodel.dll` was built from a checkout
spelled `C:\trees`, `aitype.dll` and `mptype.dll` from the converter project folders), the character limit of `mptype.dll`, and
the C linkage of the parser declarations in `level.dll` and `textfactory.dll`.

The sixteen DLLs were not built from one source snapshot. Their embedded source paths, assertion line numbers and code show
several revisions of the same files, for example the 2005 image code of `light*.dll` next to the 2007 image code of
`material*.dll`, different revisions of the math, vector and parsing code, and two revisions of the NVIDIA library. Where a file
compiles to the same code for every plugin that uses it, there is one copy. Where the plugins were built from different
revisions, each plugin keeps its own revision of the file.

Functions that nothing calls are still part of the original objects: some remain in the DLL, others are discarded by the
linker but leave their imports, strings or data behind. Where their text is not known, they are reconstructed and marked
"Dead-code reconstruction (not original source)". In `material.dll` (`material/com_shared.cpp`, `material/profile.cpp`
and a few helpers in `material_common/math/com_math.cpp`) the discarded functions still influence the link: the linker's
folding of identical functions (`/OPT:ICF`) depends on the whole set of functions in the objects. The original functions of
those units are not known, so they are represented by stand-ins that give the same link; each is marked.

Hand-written assembly is used only where the original has it: the stack walk of the assertion handler, the biased x87 rounding
helpers, `fsincos`, the `int 3` breakpoint helper, `rdtsc` profiling and the Quake III memory routines.

## Third-party components

- **Quake III Arena / id Software** (`q_parse.cpp`, `q_shared.cpp`, `cmdlib.cpp`, parts of `com_math.cpp` and others): files
  that descend from the id Software GPL source release keep their original headers (GNU GPL version 2 or later).
- **Independent JPEG Group, libjpeg 6b** (`src/thirdparty/jpeg-6b`): Copyright (C) 1991-1998, Thomas G. Lane. This software
  is based in part on the work of the Independent JPEG Group. The files are the jpeg-6b release with the changes listed in
  `src/thirdparty/jpeg-6b/CHANGES.txt`; the licence is in `src/thirdparty/jpeg-6b/README.ijg`.
- **NVIDIA nvDXT texture library** (`src/thirdparty/nvdxt_7_83`, plus `src/light/thirdparty/nvdxt` for the objects that exist
  only in the June 2005 revision linked into `light*.dll`): the parts of NVIDIA's statically linked DDS Utilities library that
  the DLLs contain. `light*.dll` compile the shared files with `NVDXT_JUNE_2005` defined, which selects the code of that earlier
  revision. Files that follow published NVIDIA SDK sources keep NVIDIA's header. `src/thirdparty/nvdxt_inc` holds the June 2005
  revisions of three DDS Utilities headers and `src/thirdparty/nvdxt_783_inc` the 7.83 `dds/tVector.h` that `material_xenon.dll`
  was compiled with (each described in its README.txt). The library includes Paul Heckbert's `zoom` code (1988-1989), which
  carries its own notice in `pic.h`.
- **RSA Data Security, Inc. MD4 Message-Digest Algorithm** (`src/thirdparty/rsa_md4_1991_1992/md4.cpp`, `src/light/md4.cpp`):
  derived from the RSA Data Security, Inc. MD4 Message-Digest Algorithm; the RSA licence text is kept in the file.

## License

The reconstruction as a whole is distributed under `COPYING` (GPL version 3 or later, with id Software's additional terms).
The third-party components above keep their own licences.

## Credits

- Reconstruction by Jane.
- Published by Rose.
