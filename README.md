# deffiles — Call of Duty 4: Modern Warfare Converter Plugins (Byte-Identical Source)

Compiles with Visual C++ 2005 SP1 (8.0) and Visual C++ .NET 2003 (7.1) to the exact bytes of the sixteen converter DLLs that shipped
with the Call of Duty 4: Modern Warfare mod tools.

The converter plugins turn the asset manager's entries (`.gdf` data) into game files. They continue the Call of Duty, United
Offensive and Call of Duty 2 converters and add the Xbox 360 material and light converters, the level, weapon, material properties
and text-template converters. The source is written so that the original compilers reproduce the original machine code.

This project is not affiliated with or endorsed by Activision, Infinity Ward, id Software, ZeniMax, NVIDIA or Microsoft.
"Call of Duty", "Quake" and "Xbox" are trademarks of their respective owners and are used here only to describe what the code is.
No game data, no original binary and no Microsoft software is part of this repository.

## The plugins

| DLL | What it does |
|---|---|
| `xmodel.dll` | Builds models from exported model files: bones, LODs, surfaces, collision and physics data. |
| `xanim.dll` | Builds animations from exported animation files: bone parts, frames, notetracks and delta tracks. |
| `material.dll` | Builds PC materials and their images: techniques, TGA/JPEG/DDS loading, mipmaps, DXT compression (NVIDIA nvDXT), normal maps, wavelet compression. |
| `material_xenon.dll` | The same material and image converter for the Xbox 360 build (big-endian image files, Xbox 360 texture formats). |
| `material_properties.dll` | Writes a material's properties record (surface flags and contents from its info parms) followed by a checksum of the entry's keys and values. |
| `light.dll` | Builds light definitions with their attenuation images (PC). |
| `light_xenon.dll` | The same light converter for the Xbox 360 build. |
| `level.dll` | Reads a compiled `.d3dbsp` and writes the layered-material assets and the level's CSV variable file. |
| `textfactory.dll` | Expands text templates with symbols and expressions into game text files. |
| `weapon.dll` | Writes weapon definitions and registers their model, animation and effect dependencies. |
| `character.dll` | Writes a character script (`.gsc`) that sets the character's models and attaches parts to their tags. |
| `aitype.dll` | Writes an AI type script (`.gsc`) together with its level-editor entity definition. |
| `mptype.dll` | Writes a multiplayer type script (`.gsc`) that picks one of its characters at random. |
| `xmodelalias.dll` | Writes a model alias script (`.gsc`) that returns the list of models to choose from. |
| `configstringconvert.dll` | Writes an entry as a configstring file (`\key\value` pairs). |
| `defaultconvert.dll` | The converter for entries without their own plugin: writes the entry's keys and values to a text file. |

## Status

| DLL | Compiler | Stamped SHA-256 (equal to the shipped DLL) |
|---|---|---|
| aitype.dll | VC8 SP1 | `f7e50640a5a994bf004d0d955a388a84e62e36c6cbbfd19acab0f373d636c7cf` |
| character.dll | VC7.1 | `cf36ba8e304445d402b2f45999ca8ec9453f39cec61fe7148dd5cf996e016e30` |
| configstringconvert.dll | VC7.1 | `2001ba238441c934fe501d342c90da638f63d4b24628fca581743783af5dd5f5` |
| defaultconvert.dll | VC7.1 | `bc3305f0a1a91a73799f7b16896f3c5502948b2f8fbed481b2447a41f33dee12` |
| level.dll | VC8 SP1 | `fd330870097027263213acc4163ce589ca8fcda86233be9a27516e46738a899b` |
| light.dll | VC7.1 | `b672ad3be974f98590709b0f849ae0f354c37875625205ad7721e3df5c36f98d` |
| light_xenon.dll | VC7.1 | `c8cc3a39fccc1adb2c6f4c824f95568e1e90db22e700d2c071077653fa4b9663` |
| material.dll | VC8 SP1 | `936bbde2a3cc223f72bf154ea529d48dfc13dfbe85b959852449efe92ce80e9c` |
| material_properties.dll | VC8 SP1 | `07ed769223f033b5c5d88e7873f5316620762694efbf9f75a6fc742600a7fd52` |
| material_xenon.dll | VC8 SP1 | `7746061d50ac186d4131359a9603f1aa562a7265c15010c95dc09fdb146a04c5` |
| mptype.dll | VC8 SP1 | `83c21c6dfb06398b92b2d7cb9841d51029e488347a729c098e7213ce2299c195` |
| textfactory.dll | VC7.1 | `6f1ea2d50bd0e3d8e10abd013507d2a963a2431fd485641d833a76681acc4668` |
| weapon.dll | VC8 SP1 | `f3ecb5311815cc30ad2c719aec8fe921e157a26d5d3a210ffe80773291c0a802` |
| xanim.dll | VC8 SP1 | `0aad656d14b48aa39dc77b6cbdc6278f2bda8c1e263a9202e66d739950425bbd` |
| xmodel.dll | VC8 SP1 | `b825b9517038e05b2435746753022e6110f947d9c10458478368ce64f175a3e0` |
| xmodelalias.dll | VC7.1 | `258dc44e2059bbcf774ae13bc3463d31b0fd64b01bf38e0726e904898ea1cbd8` |

- **1,857 of 1,857** project functions compile to the same bytes and relocations as the original, checked one by one.
- **16 of 16** DLLs link normally. The build also writes `<module>_stamped.dll`, a copy with the recorded timestamps (COFF header,
  export directory and debug directory) and debug GUID and age restored. Those copies are byte-identical to the originals. Code, data,
  imports, relocations, layout and the Rich header come from compilation and linking.
- Byte identity proves the compiled image, not the source text: where several spellings compile to the same bytes, the choice among
  them is not evidence about the original.

The sixteen DLLs were not built from one source snapshot. Their embedded source paths, assertion line numbers and code show several
revisions of the same files, for example the 2005 image code of `light*.dll` next to the 2007 image code of `material*.dll`,
different revisions of the math, vector and parsing code, and two revisions of the NVIDIA library. Where a file compiles to the same
code for every plugin that uses it, there is one copy; where the plugins were built from different revisions, each keeps its own.
Each plugin is compiled with `<NAME>_EXPORTS` defined (for example `XMODEL_EXPORTS`, `MATERIAL_XENON_EXPORTS`); where one shared file
was built slightly differently into different plugins, the difference is a conditional on that define with a comment naming the
plugins (the recorded source paths of assertion messages, the character limit of `mptype.dll`, the C linkage of the parser
declarations in `level.dll` and `textfactory.dll`).

Functions that nothing calls are still part of the original objects: some remain in the DLL, others are discarded by the linker but
leave their imports, strings or data behind. Where their text is not known, they are reconstructed and marked "Dead-code
reconstruction (not original source)". In `material.dll` (`material/com_shared.cpp`, `material/profile.cpp` and a few helpers in
`material_common/math/com_math.cpp`) the discarded functions still influence the link, because the linker's folding of identical
functions (`/OPT:ICF`) depends on the whole set of functions in the objects; the original functions of those units are not known, so
they are represented by stand-ins that give the same link, each marked. Hand-written assembly is used only where the original has it:
the stack walk of the assertion handler, the biased x87 rounding helpers, `fsincos`, the `int 3` breakpoint helper, `rdtsc` profiling
and the Quake III memory routines.

## Requirements

- Windows and Python 3 (standard library only).
- Visual C++ .NET 2003 (`cl.exe` 13.10.3077) and Visual C++ 2005 SP1 (`cl.exe` 14.00.50727.762, with `mt.exe`), the Platform SDK
  headers and import libraries of each, the DirectX SDKs of December 2004, June 2007 and August 2007, the NVIDIA DDS Utilities
  7.83.0629.1500 headers and the Xbox 360 XDKs 4802 and 6132. A module needs only the folders it uses (table below).
- `build/toolchains.json` records the SHA-256 of every compiler, linker, librarian, manifest tool, CRT and import library file; the
  build stops if one of them differs. Other versions compile, but give different code, imports or Rich headers. The SDK packages only
  need to be extracted, not installed; only headers and the listed libraries are read.

| Option | Variable | Folder | Used by |
|---|---|---|---|
| `--vc71` | `DEFFILES_VC71` | `Vc7` of Visual C++ .NET 2003: `bin/` (`cl.exe`, `link.exe`, `lib.exe`), `include/`, `lib/` | VC7.1 plugins, nvDXT objects of `material*.dll` |
| `--sdk71` | `DEFFILES_SDK71` | Platform SDK headers in `include/` and the import libraries in `lib/` listed in `build/toolchains.json` | VC7.1 plugins, nvDXT objects of `material*.dll` |
| `--vc8` | `DEFFILES_VC8` | VC folder of Visual C++ 2005 SP1: `bin/` (`cl.exe`, `link.exe`, `lib.exe`, `mt.exe`), `include/`, `lib/`, with `../Common7/IDE` | VC8 plugins |
| `--sdk8` | `DEFFILES_SDK8` | Microsoft Platform SDK for Windows Server 2003 R2 (March 2006): `Include/`, `Lib/` | VC8 plugins |
| `--dxsdk-dec2004` | `DEFFILES_DXSDK_DEC2004` | DirectX 9.0c SDK (December 2004): `Include/` | `light*.dll`, nvDXT objects of `material*.dll` |
| `--dxsdk-jun2007` | `DEFFILES_DXSDK_JUN2007` | DirectX SDK (June 2007): `Lib/x86/d3dx9.lib` (89,010 bytes, `691c3241492bac2ba3aab5fcfcdeb9fa42a4bbd481c0232d5c70f486991ea7b1`) | `xmodel.dll` |
| `--dxsdk-aug2007` | `DEFFILES_DXSDK_AUG2007` | DirectX SDK (August 2007): `Include/` | `material*.dll`, `material_properties.dll` |
| `--nvdds` | `DEFFILES_NVDDS` | `LIBS` folder of NVIDIA DDS Utilities 7.83.0629.1500: `inc/` | `light*.dll`, `material*.dll` |
| `--xdk-4802` | `DEFFILES_XDK_4802` | Xbox 360 XDK 4802: `include/win32/`, `lib/win32/xgraphics.lib` (`eedb8299d806390b1500dd90990bed90e3d26e8403802ea53c12d26188f8644d`), `lib/win32/d3d9.lib` (`454d2b8854ed97138cf0092862ec7a50e88dc45176cf84eaf3de5c6dd793673d`) | `light_xenon.dll` |
| `--xdk-6132` | `DEFFILES_XDK_6132` | Xbox 360 XDK 6132: `include/xbox/`, `lib/win32/vs2005/xgraphics.lib` (`03d1af7bb9bede4844dbab332414c2d83203d4f89fa868724f072744cc30d79b`), `lib/win32/vs2005/d3d9.lib` (`e8e77ce830c50fc483051b21478aaf0c2ec545e8a81a44d34d8b14491fb2cd8d`) | `material_xenon.dll` |
| `--originals` | `DEFFILES_ORIGINALS` | optional: your own copies of the original DLLs | comparison only |

## Build

```bat
python -I build\build.py --module all --vc71 <dir> --sdk71 <dir> --vc8 <dir> --sdk8 <dir> --dxsdk-dec2004 <dir> --dxsdk-jun2007 <dir> --dxsdk-aug2007 <dir> --nvdds <dir> --xdk-4802 <dir> --xdk-6132 <dir>
```

For each module the build compiles every translation unit listed in `build/sources/<module>.json` with its recorded flags, builds the
static libraries the manifest names, links the DLL into `build/out/<module>/` (or `--out <dir>/<module>`), embeds the side-by-side
manifest where the original has one, writes `<module>_stamped.dll` and prints its SHA-256 next to the original's with
`RESULT: IDENTICAL`. It never runs or loads what it builds. `--module <name>` builds one DLL (for example
`--module xmodelalias --vc71 <dir> --sdk71 <dir>`); `--originals <dir>` also prints the number of differing bytes of the raw and the
stamped DLL; `--only <obj>...` recompiles only the named objects. Every folder can also be given as an environment variable or in
`build/paths.local.json` (a JSON object with the variable names as keys); a module that needs a folder you did not give stops with the
name of the missing option.

## Binaries

This repository contains no DLLs. If you just need the converters, use the official Call of Duty 4 mod tools.

## How the match is established

Each function is compiled with the original compiler and measured flags. Its instruction bytes, relocation targets, jump tables and
C++ exception-handling contributions must agree with the original. The complete linked image is then compared byte for byte,
including headers, data, imports, relocations and padding. The per-function checks used private tooling; the standalone build needs
only the source in `src/` and the manifests in `build/sources/`.

## Repository layout

```
src/        the reconstruction (<plugin>/ the files of one plugin, shared/ common/ universal/ code compiled into several plugins:
            assertion handling for the three compiler and source generations, converter utilities, rounding helpers, script parsing
            and expression evaluation, xconverter/ parser and model headers of xmodel.dll and xanim.dll, material_common/ image and
            material code of both material plugins, thirdparty/ jpeg-6b, nvDXT, NVIDIA headers, RSA MD4)
build/      build.py, toolchains.json, sources/<module>.json
COPYING     GPLv3 with id Software's additional terms
THIRD_PARTY_NOTICES.md
```

## License

GPL-3.0-or-later with the additional terms id Software applied to its Wolfenstein source releases: see [COPYING](COPYING). Files that
descend from the Quake III Arena source keep their original headers (GPL version 2 or, at your option, any later version), which is used
here under version 3. The Independent JPEG Group's library, the NVIDIA texture-tool code and the RSA MD4 code are under their own terms;
see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Credits

- Reconstruction by Jane.
- Published by Rose.

Evidence and sources:

- id Software: the Quake III Arena source release, the base of the shared math, string, parsing and command libraries.
- The Independent JPEG Group: libjpeg 6b.
- NVIDIA: the NVIDIA SDK image library and the DDS Utilities 7.83 headers; Paul Heckbert's zoom and filter code and Xiaolin Wu's
  colour quantizer, on which the texture tools are built.
- The Call of Duty, United Offensive and Call of Duty 2 releases of the same converter plugins, which show the earlier state of the
  same files.
- Function and variable names come from strings in the binaries, the published sources above and the symbol tables, link maps and
  debug information of other builds of the same game family, wherever the compiled image agrees; the rest are descriptive.

## Ports

This repository is the byte-identical reference build and stays that way. Ports to x64, to modern compilers or to other platforms
are welcome as forks; the hope is that someone takes this on.
