NVIDIA DDS Utilities 7.83 header dds/tVector.h, unmodified.

material_xenon.dll was compiled with this release text of tVector.h, which defines
nvMatrix::tvallocate inside the class. Its include path lists this folder before
src/thirdparty/nvdxt_inc, whose tVector.h has the June 2005 placement used by
light.dll and material.dll.