// Draw the stock full-width header once. Subtract its red base using
// 1 - saturate((1 - header) + base), then add the UI background color.
ui/q3a/header
{
    nomipmaps
    nopicmip
    {
        clampmap ui/assets/main_menu/header.png
        rgbGen identity
    }
    {
        map $whiteimage
        blendFunc GL_ONE_MINUS_DST_COLOR GL_ZERO
        rgbGen identity
    }
    {
        map $whiteimage
        blendFunc add
        rgbGen const ( 0.28 0.08 0.08 )
    }
    {
        map $whiteimage
        blendFunc GL_ONE_MINUS_DST_COLOR GL_ZERO
        rgbGen identity
    }
    {
        map $whiteimage
        blendFunc add
        rgbGen exactVertex
    }
}
