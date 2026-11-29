// Implementation file for building header-only libraries
// Kept separate so no other file has to suffer the build time
#include <GLES3/gl3.h>
#define NANOVG_GLES3_IMPLEMENTATION
#include "nanovg/nanovg.h"
#include "nanovg/nanovg_gl.h"
#define TINYOBJLOADER_IMPLEMENTATION
//#define TINYOBJLOADER_USE_MULTITHREADING  // multi-threaded parsing
//#define TINYOBJLOADER_USE_SIMD            // SIMD (SSE2/AVX2/NEON) newline scan
#include "3rdparty/tiny_obj_loader.h"

extern NVGcontext* _ctx;
