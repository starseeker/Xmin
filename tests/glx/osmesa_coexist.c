#include <OSMesa/osmesa.h>

#include <stdio.h>

extern int GLAPIENTRY xminForeignOSMesaLoaded(void);

int
main(void)
{
    enum { ImageSide = 32, Channels = 4 };
    unsigned char pixels[ImageSide * ImageSide * Channels] = { 0 };
    OSMesaContext context;
    int success;

    if (!xminForeignOSMesaLoaded())
        return 1;
    context = OSMesaCreateContextExt(OSMESA_RGBA, 0, 0, 0, NULL);
    if (!context) {
        fprintf(stderr, "Foreign OSMesa entry point intercepted context creation\n");
        return 1;
    }
    success = OSMesaMakeCurrent(context, pixels, GL_UNSIGNED_BYTE,
                               ImageSide, ImageSide);
    if (success) {
        glClearColor(1.0F, 0.0F, 0.0F, 1.0F);
        glClear(GL_COLOR_BUFFER_BIT);
        glFinish();
        success = OSMesaGetCurrentContext() == context &&
            glGetString(GL_RENDERER) != NULL && glGetError() == GL_NO_ERROR &&
            pixels[0] == 255 && pixels[1] == 0 && pixels[2] == 0;
    }
    OSMesaDestroyContext(context);
    return success ? 0 : 1;
}
