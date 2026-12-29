ui/q3a/score_ad
{
	nopicmip
	{
		map ui/q3a/FX2.tga
		tcMod rotate 10
	}
	{
		map ui/q3a/BladeLightningFX.tga
		blendFunc GL_ONE GL_ONE
		tcMod scroll 1 0.5
	}
	{
		map ui/q3a/FXglass.tga
		tcGen base
		tcMod stretch sin 1 .1 .5 0.25
		blendfunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map ui/q3a/Banner2x1.tga
		rgbGen const ( 0.8 0.8 0.8 )
		blendFunc blend
	}
	{
		map ui/q3a/glow2.tga
		blendfunc add
		rgbGen Wave sin .6 0 0 0
		tcmod scroll 0 -0.5
	}
}
