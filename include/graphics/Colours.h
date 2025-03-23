/* o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o */ /*!
* @copyright	Copyright (c) 2023, Nick Crowley. All rights reserved.
* 
* Redistribution and use in source and binary forms, with or without modification, are permitted
* provided that the following conditions are met:
* 
* 1. Redistributions of source code must retain the above copyright notice, this list of conditions
*    and the following disclaimer.
* 2. Redistributions in binary form must reproduce the above copyright notice, this list of
*    conditions and the following disclaimer in the documentation and/or other materials provided
*    with the distribution.
* 
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR
* IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
* FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
* CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
* DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
* DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
* WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY
* WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
* 
* The views and conclusions contained in the software and documentation are those of the author 
* and should not be interpreted as representing official policies, either expressed or implied, of
* the projects which contain it.
*/
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Preprocessor Directives o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
#pragma once
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Header Files o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
#include "library/core.Forms.h"
#include "graphics/Percentage.h"
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Name Imports o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Forward Declarations o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Macro Definitions o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Constants & Enumerations o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::forms
{
    //! \enum Colour - Defines common RGB colours
    enum class Colour : uint32_t
    {
        Black = RGB(0x00,0x00,0x00),      //!< 
        Grey = RGB(0x80,0x80,0x80),       //!< 
        DarkGrey = RGB(0x24,0x24,0x24),   //!< 
    
        Blue = RGB(0x00,0x4B,0xff),       //!< 
        CadetBlue = RGB(0x5f,0x93,0xa0),  //!< 
        CornflowerBlue = RGB(0x64,0x95,0xed),
        DarkBlue = RGB(0x00,0x05,0xff),   //!< 
        DodgerBlue = RGB(0x1E,0x90,0xff), //!< 
        SkyBlue = RGB(0x00,0x63,0xff),    //!< 
        Navy = RGB(0x00,0x00,0x80),       //!< 
    
        Cyan = RGB(0x00,0xfa,0xff),       //!< 
        Teal = RGB(0x00,0xff,0x7d),       //!< 
        Lime = RGB(0x00,0xff,0x00),       //!< 
        Green = RGB(0x32,0xcd,0x32),      //!< 
        Leaves = RGB(0x22,0x8b,0x22),     //!< 
        Forest = RGB(0x00,0x64,0x00),     //!< 
        DarkSeaGreen = RGB(0x8f,0xbc,0x8f),

        Yellow = RGB(0xbe,0xff,0x00),     //!< 
        Gold = RGB(0xff,0xff,0x00),       //!< 
        Orange = RGB(0xff,0xc3,0x00),     //!< 
        Honey = RGB(0xff,0x4b,0x00),      //!< 
        Brown = RGB(0x66,0x33,0x00),      //!< 

        Red = RGB(0xff,0x00,0x05),        //!< 
        Rose = RGB(0xff,0x00,0x73),       //!< 
        Pink = RGB(0xff,0x00,0xcd),       //!< 
        Purple = RGB(0xff,0x00,0xff),     //!< 
        Magenta = RGB(0x64,0x00,0xff),    //!< 
        Plum = RGB(0xdd,0xa0,0xdd),       //!< 
        
        PaleGoldenRod = RGB(0xee,0xe8,0xaa),
        Bisque = RGB(0xff,0xe4,0xc4),     //!< 
        Beige = RGB(0xf5,0xf5,0xdc),      //!< 
        Wheat = RGB(0xf5,0xde,0xb3),      //!< 
        Snow = RGB(0xff,0xfa,0xfa),       //!< 
        White = RGB(0xff,0xff,0xff),      //!< 

        Invalid = CLR_INVALID,            //!< Sentinel value for invalid colour
    };
  
    
	enum class ColourDepth
	{
		bpp1 = 1,
		bpp4 = 4,
		bpp8 = 8,
		bpp16 = 16,
		bpp24 = 24,
		bpp32 = 32,
	};

    //! \enum SystemColour - Defines system colours
    enum class SystemColour
    {
        ActiveCaption = 2,                  //!< Active window title bar. 
        InactiveCaption = 3,                //!< Inactive window caption. 
        CaptionText = 9,                    //!< Text in caption, size box, and scroll bar arrow box.
        InactiveCaptionText = 19,           //!< Color of text in an inactive caption.
        GradientActiveCaption = 27,         //!< [windows 5.00] Right side color in the color gradient of an active window's title bar. 
        GradientInactiveCaption = 28,       //!< [windows 5.00] Right side color in the color gradient of an inactive window's title bar

        Menu = 4,                           //!< Menu background.
        MenuText = 7,                       //!< Text in menus.
        MenuHighlight = 29,                 //!< [windows 5.01] The color used to highlight menu items when the menu appears as a flat menu
        MenuBar = 30,                       //!< [windows 5.01] The background color for the menu bar when menus appear as flat menus 
        
        AppWorkspace = 12,                  //!< Background color of multiple document interface (MDI) applications.
        Desktop = 1,                        //!< Desktop
        Dialog = 15,                        //!< Dialog box background
        Window = 5,                         //!< Window background.
        WindowFrame = 6,                    //!< Window frame.
        WindowText = 8,                     //!< Text in windows.

        ActiveBorder = 10,                  //!< Active window border.
        InactiveBorder = 11,                //!< Inactive window border.

        Highlight = 13,                     //!< Item(s) selected in a control.
        HighlightText = 14,                 //!< Text of item(s) selected in a control.
        GrayText = 17,                      //!< Grayed (disabled) text.
        
        ButtonFace = Dialog,                //!< Face color for three-dimensional display elements and for dialog box backgrounds.
        ButtonHighlight = 20,               //!< Highlight color for three-dimensional display elements (for edges facing the light source.)
        ButtonShadow = 16,                  //!< Shadow color for three-dimensional display elements (for edges facing away from the light source).
        ButtonText = 18,                    //!< Text on push buttons.
        ButtonDkShadow = 21,                //!< Dark shadow for three-dimensional display elements.
        ButtonLight = 22,                   //!< Light color for three-dimensional display elements (for edges facing the light source.)
        
        InfoText = 23,                      //!< Text color for tooltip controls.
        Info = 24,                          //!< Background color for tooltip controls.
    
        Hotlight = 26,                      //!< [windows 5.00] Color for a hyperlink or hot-tracked item.
        
        ScrollBar = 0,                      //!< Scroll bar gray area.
     };
  
    //! \enum ThemeColour - Defines themed system colours 
    enum class ThemeColour : int32_t
    { 
        AccentHint                = TMT_ACCENTCOLORHINT,             //!< Accent hint for custom controls.
        ActiveBorder              = TMT_ACTIVEBORDER,                //!< Border around an active window.
        ActiveCaption             = TMT_ACTIVECAPTION,               //!< Caption area on an active window.
        AppWorkspace              = TMT_APPWORKSPACE,                //!< Application workspace.
        Background                = TMT_BACKGROUND,                  //!< Background.
        Blend                     = TMT_BLENDCOLOR,                  //!< Blend hint.
        BodyText                  = TMT_BODYTEXTCOLOR,               //!< Body text.
        Border                    = TMT_BORDERCOLOR,                 //!< Border for this part and state.
        BorderHint                = TMT_BORDERCOLORHINT,             //!< Border hint for custom controls.
        ButtonFace                = TMT_BTNFACE,                     //!< Button face.
        ButtonHighlight           = TMT_BTNHIGHLIGHT,                //!< Highlight around a button.
        ButtonShadow              = TMT_BTNSHADOW,                   //!< Shadow underneath a button.
        ButtonText                = TMT_BTNTEXT,                     //!< Text within a button.
        ButtonAlternateFace       = TMT_BUTTONALTERNATEFACE,         //!< Alternate face of a button.
        CaptionText               = TMT_CAPTIONTEXT,                 //!< Text in caption area of an active window.
        DarkShadow3D              = TMT_DKSHADOW3D,                  //!< Three-dimensional dark shadows.
        EdgeDarkShadow            = TMT_EDGEDKSHADOWCOLOR,           //!< Dark shadow of edge for this part and state.
        EdgeFill                  = TMT_EDGEFILLCOLOR,               //!< Fill of edge for this part and state.
        EdgeHighlight             = TMT_EDGEHIGHLIGHTCOLOR,          //!< Highlight of edge for this part and state.
        EdgeLight                 = TMT_EDGELIGHTCOLOR,              //!< Light of edge for this part and state.
        EdgeShadow                = TMT_EDGESHADOWCOLOR,             //!< Shadow of edge for this part and state.
        Fill                      = TMT_FILLCOLOR,                   //!< Background fill for this part and state.
        FillHint                  = TMT_FILLCOLORHINT,               //!< Fill hint for custom controls.
        FromColour1               = TMT_FROMCOLOR1,                  //!< First source gradient stop.
        FromColour2               = TMT_FROMCOLOR2,                  //!< Second source gradient stop.
        FromColour3               = TMT_FROMCOLOR3,                  //!< Third source gradient stop.
        FromColour4               = TMT_FROMCOLOR4,                  //!< Fourth source gradient stop.
        FromColour5               = TMT_FROMCOLOR5,                  //!< Fifth source gradient stop.
        Glow                      = TMT_GLOWCOLOR,                   //!< Glow when drawing themed icons for this part and state.
        GlyphText                 = TMT_GLYPHTEXTCOLOR,              //!< Font-based glyph for this part and state.
        GlyphTransparent          = TMT_GLYPHTRANSPARENTCOLOR,       //!< Transparent glyph for this part and state.
        GradientActiveCaption     = TMT_GRADIENTACTIVECAPTION,       //!< Gradient applied to caption area of an active window.
        Gradient1                 = TMT_GRADIENTCOLOR1,              //!< First gradient stop for this part and state.
        Gradient2                 = TMT_GRADIENTCOLOR2,              //!< Second gradient stop for this part and state.
        Gradient3                 = TMT_GRADIENTCOLOR3,              //!< Third gradient stop for this part and state.
        Gradient4                 = TMT_GRADIENTCOLOR4,              //!< Fourth gradient stop for this part and state.
        Gradient5                 = TMT_GRADIENTCOLOR5,              //!< Fifth gradient stop for this part and state.
        GradientInActiveCaption   = TMT_GRADIENTINACTIVECAPTION,     //!< Gradient applied to caption area of an inactive window.
        GrayText                  = TMT_GRAYTEXT,                    //!< Dimmed text.
        Heading1Text              = TMT_HEADING1TEXTCOLOR,           //!< Heading level 1 text.
        Heading2Text              = TMT_HEADING2TEXTCOLOR,           //!< Heading level 2 text.
        Highlight                 = TMT_HIGHLIGHT,                   //!< Highlight.
        HighlightText             = TMT_HIGHLIGHTTEXT,               //!< Highlighted text.
        HotTracking               = TMT_HOTTRACKING,                 //!< Highlight when mouse hovers over a control.
        InactiveBorder            = TMT_INACTIVEBORDER,              //!< Border around an inactive window.
        InactiveCaption           = TMT_INACTIVECAPTION,             //!< Caption area on an inactive window.
        InactiveCaptionText       = TMT_INACTIVECAPTIONTEXT,         //!< Text in caption area of an inactive window.
        InfoText                  = TMT_INFOTEXT,                    //!< Informational text.
        InfoBackground            = TMT_INFOBK,                      //!< Background behind informational text.
        Light3D                   = TMT_LIGHT3D,                     //!< Three-dimensional light areas.
        Menu                      = TMT_MENU,                        //!< Menu background.
        MenuBar                   = TMT_MENUBAR,                     //!< Menu bar.
        MenuHighlight             = TMT_MENUHILIGHT,                 //!< Highlight on menu item when mouse hovers over it.
        MenuText                  = TMT_MENUTEXT,                    //!< Text on a menu.
        ScrollBar                 = TMT_SCROLLBAR,                   //!< Scroll bars.
        Shadow                    = TMT_SHADOWCOLOR,                 //!< Shadow underneath text for this part and state.
        TextBorder                = TMT_TEXTBORDERCOLOR,             //!< Text border for this part and state.
        Text                      = TMT_TEXTCOLOR,                   //!< Text for this part and state.
        TextHint                  = TMT_TEXTCOLORHINT,               //!< Text hint.
        TextShadow                = TMT_TEXTSHADOWCOLOR,             //!< Text shadow for this part and state.
        Transparent               = TMT_TRANSPARENTCOLOR,            //!< Transparent areas for this part and state.
        Window                    = TMT_WINDOW,                      //!< Window background.
        WindowFrame               = TMT_WINDOWFRAME,                 //!< Frame around a window.
        WindowText                = TMT_WINDOWTEXT,                  //!< Text in a window.
    };
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Class Declarations o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::meta
{
	struct opaque_t {} constexpr  
	inline opaque;
	
	struct transparent_t {} constexpr 
	inline transparent;
}

namespace core
{
	auto constexpr 
	inline opaque = meta::opaque;

	auto constexpr 
	inline transparent = meta::transparent;
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Non-member Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Global Functions o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::forms
{
	using AnyColour = std::variant<Colour,SystemColour,meta::transparent_t>;

    char unsigned constexpr
    inline getRed(Colour c) noexcept {
        return static_cast<char unsigned>((std::to_underlying(c) >> 0) & 0xff);
    }

    char unsigned constexpr
    inline getGreen(Colour c) noexcept {
        return static_cast<char unsigned>((std::to_underlying(c) >> 8) & 0xff);
    }
    
    char unsigned constexpr
    inline getBlue(Colour c) noexcept {
        return static_cast<char unsigned>((std::to_underlying(c) >> 16) & 0xff);
    }
    
    char unsigned constexpr
    inline getAlpha(Colour c) noexcept {
        return static_cast<char unsigned>((std::to_underlying(c) >> 24) & 0xff);
    }
    
    namespace detail
	{
	    /**
		 * @brief  Convert an sRGB channel to linear RGB
		 * @param  channel    R, G or B channel
		 */
		float
		inline rgb2linear(uint8_t channel)
		{
		    float s = channel / 255.0f;
		    return static_cast<float>(s <= 0.04045 ? s / 12.92 : pow((s + 0.055) / 1.055, 2.4));
		}

		/**
		 * convert  Convert linear RGB channel to sRGB channel
		 * @param   linear    R, G or B channel in linear format
		 */
		uint8_t 
		inline linear2rgb(float linear)
		{
		    float s = static_cast<float>(linear <= 0.0031308 ? linear * 12.92 : 1.055 * pow(linear, 1.0/2.4) - 0.055);
		    return static_cast<uint8_t>(s * 255);
		}
    }

    template <std::integral Red, std::integral Green, std::integral Blue>
    Colour
	inline to_colour(Red r, Green g, Blue b);

    //! @brief  Darken a colour @p c by a percentage
    Colour
    inline darken(Colour c, Percentage fraction)
	{
		return to_colour(
			detail::linear2rgb(detail::rgb2linear(getRed(c)) * fraction),
			detail::linear2rgb(detail::rgb2linear(getGreen(c)) * fraction),
			detail::linear2rgb(detail::rgb2linear(getBlue(c)) * fraction)
		);
	}

	/**
	 * @brief  Interpolate between 2 colours
	 * @param  color1    First colour
	 * @param  color2    Second colour
	 * @param  amount    How much interpolation
	 * @see  https://stackoverflow.com/questions/13488957/interpolate-from-one-color-to-another
	 */
	Colour
	inline interpolate(Colour color1, Colour color2, Percentage fraction)
	{
	    uint8_t in[3];

	    for(int x = 0; x < 3; x++) {
	        float c1 = detail::rgb2linear((std::to_underlying(color1) >> (16 - x * 8)) & 0xff);
	        float c2 = detail::rgb2linear((std::to_underlying(color2) >> (16 - x * 8)) & 0xff);
	        in[x] = detail::linear2rgb(fraction * (c2 - c1) + c1);
	    }
	    return static_cast<Colour>(in[0] << 16 | in[1] << 8 | in[2]);
	}
    
	Colour
	inline to_colour(AnyColour c) 
	{
        ThrowIf(c, std::holds_alternative<meta::transparent_t>(c));
        
        if (auto const* rgb = std::get_if<Colour>(&c); rgb)
            return *rgb;
		return static_cast<Colour>(::GetSysColor(win::DWord{std::get<SystemColour>(c)}));
	}

    template <std::integral Red, std::integral Green, std::integral Blue>
    Colour
	inline to_colour(Red r, Green g, Blue b) {
        return static_cast<Colour>(RGB(r,g,b));
    }

    inline namespace literals
    {
        inline namespace colour_depth_literals
        {
	        ColourDepth consteval
	        operator""_bpp(uint64_t n) noexcept {
		        return static_cast<ColourDepth>(n);
	        }
        }
    }
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=-o End of File o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o