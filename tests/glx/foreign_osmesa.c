#include <OSMesa/osmesa.h>

#include <stddef.h>

/* A second provider must not intercept the GL bridge's context API. */
GLAPI OSMesaContext GLAPIENTRY
OSMesaCreateContextExt(GLenum format, GLint depth_bits, GLint stencil_bits,
                      GLint accum_bits, OSMesaContext share)
{
    (void) format;
    (void) depth_bits;
    (void) stencil_bits;
    (void) accum_bits;
    (void) share;
    return NULL;
}

/* Keep this DSO loaded even when the caller uses correctly isolated names. */
GLAPI int GLAPIENTRY
xminForeignOSMesaLoaded(void)
{
    return 1;
}
