ioqlBrightWeapon
{
	nopicmip
	sort 9
	{
		map $whiteimage
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen entity
		alphaGen entity
		alphaFunc GT0
		depthWrite
	}
}

ioqlBrightAlt
{
	sort 15
	{
		map gfx/misc/qla_brightwave.tga
		blendFunc GL_SRC_ALPHA GL_ONE
		tcMod transform 0.5 0 0 0.5 0.25 0.25
		tcMod rotate 30
		tcMod scroll 1 .1
		rgbGen entity
		alphaGen entity
		alphaFunc GT0
		depthWrite
	}
}

ioqlBrightFlag
{
	nopicmip
	sort 9
	cull none
	{
		map $whiteimage
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen entity
		alphaGen entity
		alphaFunc GT0
		depthWrite
	}
}

ioqlBrightFlagAlt
{
	sort 15
	cull none
	{
		map gfx/misc/qla_brightwave.tga
		blendFunc GL_SRC_ALPHA GL_ONE
		tcMod transform 0.5 0 0 0.5 0.25 0.25
		tcMod rotate 30
		tcMod scroll 1 .1
		rgbGen entity
		alphaGen entity
		alphaFunc GT0
		depthWrite
	}
}

// Draw the back faces after the colored surfaces have written depth.
ioqlBrightOutline0
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 0.25 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline1
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 0.288 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline2
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 0.331 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline3
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 0.38 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline4
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 0.437 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline5
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 0.503 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline6
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 0.578 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline7
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 0.665 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline8
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 0.765 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline9
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 0.879 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline10
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 1.011 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline11
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 1.163 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline12
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 1.338 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline13
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 1.538 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline14
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 1.769 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline15
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 2.034 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline16
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 2.339 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline17
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 2.69 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline18
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 3.094 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline19
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 3.558 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline20
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 4.092 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline21
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 4.705 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline22
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 5.411 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline23
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 6.223 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline24
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 7.156 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline25
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 8.23 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline26
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 9.464 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline27
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 10.884 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline28
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 12.516 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline29
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 14.394 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline30
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 16.553 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}

ioqlBrightOutline31
{
    sort nearest
    cull back
    deformVertexes wave 100 sin 19.036 0 0 0
    {
        map $whiteimage
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen entity
        alphaGen entity
        depthWrite
    }
}
