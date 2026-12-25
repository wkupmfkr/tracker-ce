#include "FT812.h"

#include "display.h"
#include "displayControls.h"
#include "sliceControl.h"

cSlicePoints::cSlicePoints(strControlProperties* properties)
  : cDisplayControl(controlIdSlicePoints, 1)
{
    colorsCount = 3;
    colors = display.getTheme().sliceColors;

    if (properties == nullptr)
    {
        posX = 0;
        posY = 0;
        text = nullptr;
        points = nullptr;
        value = 0;
        width = 0;
        height = 0;
        style = 0;
        return;
    }

    colors = (properties->colors == nullptr) ? colors : properties->colors;

    points = (strSlicePoints*)properties->data;

    posX = properties->x;
    posY = properties->y;

    text = properties->text;
    value = 0;

    width = properties->w;
    height = properties->h;

    setStyle(properties->style);
}

cSlicePoints::~cSlicePoints()
{
}

//--------------------------------------------------------------------------------
void cSlicePoints::setStyle(uint32_t style)
{
    this->style = style;

    textStyle = (style & controlStyleCenterX ? OPT_CENTERX : 0) |
                (style & controlStyleCenterY ? OPT_CENTERY : 0) |
                (style & controlStyleRightX ? OPT_RIGHTX : 0);

    textFont = FONT_INDEX_FROM_STYLE;
    textFont = (textFont >= 0) ? textFont : 0;
    textFont = fonts[textFont].handle;
}

void cSlicePoints::setText(const char* text)
{
    this->text = text;
}

void cSlicePoints::setValue(int value)
{
    this->value = value;
}

void cSlicePoints::setColors(const uint32_t* colors)
{
    this->colors = colors;
}

void cSlicePoints::setData(void* data)
{
    points = (strSlicePoints*)data;
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
void cSlicePoints::update()
{
    if (points == nullptr)
    {
        return;
    }

    API_SAVE_CONTEXT();
    // Packed 1/16 pixel spacing and first visible grid line, supplied by Sample Editor.
    const unsigned spacing = static_cast<unsigned>(value) >> 16;
    if (spacing >= 16)
    {
        API_COLOR(colors[0]);
        API_COLOR_A(75);
        API_LINE_WIDTH(8);
        API_BEGIN(LINES);
        for (unsigned x = static_cast<unsigned>(value) & 0xffff; x < unsigned(width * 16); x += spacing)
        {
            API_VERTEX2F(posX + x / 16, posY);
            API_VERTEX2F(posX + x / 16, posY + height);
        }
        API_END();
        API_COLOR_A(255);
    }
    API_RESTORE_CONTEXT();
    API_LINE_WIDTH(16);

    uint16_t start = 0;
    constexpr int selectedDiff = 9;

    for (uint8_t i = 0; i < points->sliceCount; i++)
    {
        if (points->slice[i] >= 0)
        {
            start = points->slice[i] + posX;
            bool selected = false;

            if (points->selected == i)
            {
                selected = true;
                API_COLOR(points->isSliceZerocrossed[i] ? colors[2] : colors[1]);
            }
            else
            {
                API_COLOR(colors[0]);
            }

            // point
            API_BEGIN(LINES);
            API_VERTEX2F(start, posY - (1 + (selected ? selectedDiff : 0)));
            API_VERTEX2F(start, posY + height);
            API_END();

            // znaczek
            API_BEGIN(LINE_STRIP);
            API_VERTEX2F(start - 4, posY - (7 + (selected ? selectedDiff : 0)));
            API_VERTEX2F(start + 4, posY - (7 + (selected ? selectedDiff : 0)));
            API_VERTEX2F(start, posY - (2 + (selected ? selectedDiff : 0)));
            API_VERTEX2F(start - 4, posY - (7 + (selected ? selectedDiff : 0)));
            API_END();
        }
    }
}
