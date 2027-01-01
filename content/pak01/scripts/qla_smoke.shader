// OSP2-BE black smoke by diwoc (2024)
qla/blackSmoke
{
    nopicmip
    nomipmaps
    cull none
    entityMergable
    {
        map gfx/misc/smokepuff3_new.tga
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen vertex
        alphaGen vertex
    }
}
