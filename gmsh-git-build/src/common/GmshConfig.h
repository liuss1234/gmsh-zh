// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef GMSH_CONFIG_H
#define GMSH_CONFIG_H

/* #undef HAVE_3M */
#define HAVE_64BIT_SIZE_T
/* #undef HAVE_ACIS */
#define HAVE_BAMG
#define HAVE_BOUNDARY_LAYERS
/* #undef HAVE_BLAS */
#define HAVE_BLOSSOM
/* #undef HAVE_DLOPEN */
#define HAVE_DOMHEX
#define HAVE_DUAL_MESH
#define HAVE_EIGEN
#define HAVE_FFMPEG
#define HAVE_FLTK
/* #undef HAVE_GEOMETRYCENTRAL */
#define HAVE_GMM
#define HAVE_HIERARCHICAL_BASIS
#define HAVE_HXT
/* #undef HAVE_LAPACK */
/* #undef HAVE_LIBCGNS */
/* #undef HAVE_LIBCGNS_CPEX0045 */
#define HAVE_LIBJPEG
#define HAVE_LIBPNG
#define HAVE_LIBZ
/* #undef HAVE_LINUX_JOYSTICK */
#define HAVE_MATHEX
/* #undef HAVE_MED */
#define HAVE_MESH
/* #undef HAVE_MESQUITE */
#define HAVE_METIS
/* #undef HAVE_MTMETIS */
/* #undef HAVE_MMG */
#define HAVE_MPEG_ENCODE
/* #undef HAVE_MPI */
/* #undef HAVE_MUMPS */
#define HAVE_NETGEN
#define HAVE_NII2MESH
#define HAVE_NONCONFORMAL_REFINEMENT
/* #undef HAVE_NUMPY */
#define HAVE_NO_SOCKLEN_T
/* #undef HAVE_NO_VSNPRINTF */
#define HAVE_OCC
#define HAVE_OCC_CAF
#define HAVE_OCTREE_SIZE_FIELD
#define HAVE_ONELAB
/* #undef HAVE_ONELAB2 */
/* #undef HAVE_UDT */
#define HAVE_OPENGL
#define HAVE_OPTHOM
/* #undef HAVE_PARASOLID */
/* #undef HAVE_PARASOLID_STEP */
#define HAVE_PARSER
/* #undef HAVE_PETSC */
/* #undef HAVE_PETSC4PY */
#define HAVE_PLUGINS
#define HAVE_POST
/* #undef HAVE_POPPLER */
#define HAVE_QUADTRI
#define HAVE_DISCRETECAD
#define HAVE_QUADMESHINGTOOLS
/* #undef HAVE_SALOME */
/* #undef HAVE_SGEOM */
/* #undef HAVE_SLEPC */
#define HAVE_SOLVER
/* #undef HAVE_TAUCS */
#define HAVE_TETGENBR
#define HAVE_TINYXML2
/* #undef HAVE_VISUDEV */
#define HAVE_VOROPP
/* #undef HAVE_ZIPPER */

#define GMSH_CONFIG_OPTIONS " 64Bit Bamg Blossom BoundaryLayers DiscreteCAD DomHex DualMesh Eigen[contrib] FFmpeg Fltk Gmm[contrib] HierarchicalBasis Hxt Jpeg MathEx[contrib] Mesh Metis[contrib] Mpeg Netgen Nii2mesh NoSocklenT NonConformalRefinement ONELAB OctreeSizeField OpenCASCADE OpenCASCADE-CAF OpenGL OpenMP OptHom Parser Plugins Png Post QuadMeshingTools QuadTri Solver TetGen/BR TinyXML2[contrib] Voro++[contrib] Zlib tinyobjloader"



#endif
