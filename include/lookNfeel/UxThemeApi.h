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
#include "system/SharedHandle.h"
#include "graphics/Colours.h"
#include "graphics/DrawFlags.h"
#include "graphics/Rectangle.h"
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Name Imports o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Forward Declarations o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::com 
{
	using SharedImageList = shared_ptr<::IImageList>;
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Macro Definitions o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Constants & Enumerations o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::forms
{
	enum class ThemeMetric : int32_t
	{
		AlphaLevel          = TMT_ALPHALEVEL,                  //!< Alpha value (0-255) for @c DrawThemeIcon().
		AlphaThreshold      = TMT_ALPHATHRESHOLD,              //!< Minimum alpha value (0-255) for a pixel to be considered opaque.
		AnimationDelay      = TMT_ANIMATIONDELAY,              //!< Animation delay.
		AnimationDuration   = TMT_ANIMATIONDURATION,           //!< Animation duration.
		BorderThickness     = TMT_BORDERSIZE,                  //!< Thickness of border for parts using border fill.
		Charset             = TMT_CHARSET,                     //!< Character set.
		ColorizationColour  = TMT_COLORIZATIONCOLOR,           //!< Colorization color.
		ColorizationOpacity = TMT_COLORIZATIONOPACITY,         //!< Colorization opacity.
		FramesPerSecond     = TMT_FRAMESPERSECOND,             //!< Frames per second.
		FromHue1            = TMT_FROMHUE1,                    //!< First source hue.
		FromHue2            = TMT_FROMHUE2,                    //!< Second source hue.
		FromHue3            = TMT_FROMHUE3,                    //!< Third source hue.
		FromHue4            = TMT_FROMHUE4,                    //!< Fourth source hue.
		FromHue5            = TMT_FROMHUE5,                    //!< Fifth source hue.
		GlowIntensity       = TMT_GLOWINTENSITY,               //!< Glow intensity.
		GlyphIndex          = TMT_GLYPHINDEX,                  //!< Character index into font for font-based glyphs.
		GradientRatio1      = TMT_GRADIENTRATIO1,              //!< Amount of first gradient color (0-255).
		GradientRatio2      = TMT_GRADIENTRATIO2,              //!< Amount of second gradient color (0-255).
		GradientRatio3      = TMT_GRADIENTRATIO3,              //!< Amount of third gradient color (0-255).
		GradientRatio4      = TMT_GRADIENTRATIO4,              //!< Amount of fourth gradient color (0-255).
		GradientRatio5      = TMT_GRADIENTRATIO5,              //!< Amount of fifth gradient color (0-255).
		Height              = TMT_HEIGHT,                      //!< Height of the part.
		ImageCount          = TMT_IMAGECOUNT,                  //!< Number of state images in an image file.
		MinColourDepth      = TMT_MINCOLORDEPTH,               //!< Minimum color depth.
		MinDpi1             = TMT_MINDPI1,                     //!< Minimum DPI for first image file.
		MinDpi2             = TMT_MINDPI2,                     //!< Minimum DPI for second image file.
		MinDpi3             = TMT_MINDPI3,                     //!< Minimum DPI for third image file.
		MinDpi4             = TMT_MINDPI4,                     //!< Minimum DPI for fourth image file.
		MinDpi5             = TMT_MINDPI5,                     //!< Minimum DPI for fifth image file.
		Opacity             = TMT_OPACITY,                     //!< Opacity.
		PixelsPerFrame      = TMT_PIXELSPERFRAME,              //!< Pixels per frame.
		ProgressChunkSize   = TMT_PROGRESSCHUNKSIZE,           //!< Size of progress control "chunk" shapes.
		ProgressSpaceSize   = TMT_PROGRESSSPACESIZE,           //!< Total size of all progress control "chunks".
		RoundCornerHeight   = TMT_ROUNDCORNERHEIGHT,           //!< Roundness (0-100%) of part's corners (height).
		RoundCornerWidth    = TMT_ROUNDCORNERWIDTH,            //!< Roundness (0-100%) of part's corners (width).
		Saturation          = TMT_SATURATION,                  //!< Saturation (0-255) for icons drawn with DrawThemeIcon.
		TextBorderThickness = TMT_TEXTBORDERSIZE,              //!< Thickness of border around text characters.
		TextGlowAmount      = TMT_TEXTGLOWSIZE,                //!< Text glow size.
		ToColour1           = TMT_TOCOLOR1,                    //!< First destination color.
		ToColour2           = TMT_TOCOLOR2,                    //!< Second destination color.
		ToColour3           = TMT_TOCOLOR3,                    //!< Third destination color.
		ToColour4           = TMT_TOCOLOR4,                    //!< Fourth destination color.
		ToColour5           = TMT_TOCOLOR5,                    //!< Fifth destination color.
		ToHue1              = TMT_TOHUE1,                      //!< First destination hue.
		ToHue2              = TMT_TOHUE2,                      //!< Second destination hue.
		ToHue3              = TMT_TOHUE3,                      //!< Third destination hue.
		ToHue4              = TMT_TOHUE4,                      //!< Fourth destination hue.
		ToHue5              = TMT_TOHUE5,                      //!< Fifth destination hue.
		TrueSizeStretchMark = TMT_TRUESIZESTRETCHMARK,         //!< Percentage of true-size image's size at which it will be stretched.
		Width               = TMT_WIDTH,                       //!< Width of the part.
	};
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Class Declarations o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::forms
{
	/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
	* @brief	Identifies a {part,state} 2-tuple used by UxTheme API
	* @remarks	Declared outside of @c UxThemeApi to allow use in static constexpr members of nested structs
	*/
	class ComponentState
	{
	public:
		consteval
		ComponentState(int part, int state) : Component(part), State(state) 
		{}

		int Component, State;
	};

	/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
	* @brief	High-level Windows UxTheme API wrapper
	*/
	class [[nodiscard]] UxThemeApi
	{
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Types & Constants o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		enum class SizeKind 
		{
			Actual  = TS_TRUE,
			Minimum = TS_MIN,
			Scaled  = TS_DRAW,
		};

		struct CheckBox
		{
			ComponentState constexpr inline static Disabled{ BP_CHECKBOX, CBS_UNCHECKEDDISABLED };
			ComponentState constexpr inline static DisabledChecked{ BP_CHECKBOX, CBS_CHECKEDDISABLED };
			ComponentState constexpr inline static DisabledMixed{ BP_CHECKBOX, CBS_MIXEDDISABLED };
			ComponentState constexpr inline static Hot{ BP_CHECKBOX, CBS_UNCHECKEDHOT };
			ComponentState constexpr inline static HotChecked{ BP_CHECKBOX, CBS_CHECKEDHOT };
			ComponentState constexpr inline static HotMixed{ BP_CHECKBOX, CBS_MIXEDHOT };
			ComponentState constexpr inline static Normal{ BP_CHECKBOX, CBS_UNCHECKEDNORMAL };
			ComponentState constexpr inline static NormalChecked{ BP_CHECKBOX, CBS_CHECKEDNORMAL };
			ComponentState constexpr inline static NormalMixed{ BP_CHECKBOX, CBS_MIXEDNORMAL };
			ComponentState constexpr inline static Pressed{ BP_CHECKBOX, CBS_UNCHECKEDPRESSED };
			ComponentState constexpr inline static PressedChecked{ BP_CHECKBOX, CBS_CHECKEDPRESSED };
			ComponentState constexpr inline static PressedMixed{ BP_CHECKBOX, CBS_MIXEDPRESSED };
		};

		struct CommandLink
		{
			ComponentState constexpr inline static Defaulted{ BP_COMMANDLINK, CMDLS_DEFAULTED };
			ComponentState constexpr inline static DefaultedAnimating{ BP_COMMANDLINK, CMDLS_DEFAULTED_ANIMATING };
			ComponentState constexpr inline static Disabled{ BP_COMMANDLINK, CMDLS_DISABLED };
			ComponentState constexpr inline static Hot{ BP_COMMANDLINK, CMDLS_HOT };
			ComponentState constexpr inline static Normal{ BP_COMMANDLINK, CMDLS_NORMAL };
			ComponentState constexpr inline static Pressed{ BP_COMMANDLINK, CMDLS_PRESSED };
		};

		struct GroupBox
		{
			ComponentState constexpr inline static Disabled{ BP_GROUPBOX, GBS_DISABLED };
			ComponentState constexpr inline static Normal{ BP_GROUPBOX, GBS_NORMAL };
		};

		struct PushButton
		{
			ComponentState constexpr inline static Defaulted{ BP_PUSHBUTTON, PBS_DEFAULTED };
			ComponentState constexpr inline static Disabled{ BP_PUSHBUTTON, PBS_DISABLED };
			ComponentState constexpr inline static Hot{ BP_PUSHBUTTON, PBS_HOT };
			ComponentState constexpr inline static Normal{ BP_PUSHBUTTON, PBS_NORMAL };
			ComponentState constexpr inline static Pressed{ BP_PUSHBUTTON, PBS_PRESSED };
		};

		struct RadioButton
		{
			ComponentState constexpr inline static Disabled{ BP_RADIOBUTTON, RBS_UNCHECKEDDISABLED };
			ComponentState constexpr inline static DisabledChecked{ BP_RADIOBUTTON, RBS_CHECKEDDISABLED };
			ComponentState constexpr inline static Hot{ BP_RADIOBUTTON, RBS_UNCHECKEDHOT };
			ComponentState constexpr inline static HotChecked{ BP_RADIOBUTTON, RBS_CHECKEDHOT };
			ComponentState constexpr inline static Normal{ BP_RADIOBUTTON, RBS_UNCHECKEDNORMAL };
			ComponentState constexpr inline static NormalChecked{ BP_RADIOBUTTON, RBS_CHECKEDNORMAL };
			ComponentState constexpr inline static Pressed{ BP_RADIOBUTTON, RBS_UNCHECKEDPRESSED };
			ComponentState constexpr inline static PressedChecked{ BP_RADIOBUTTON, RBS_CHECKEDPRESSED };
		};
		
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Representation o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o

		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Construction & Destruction o=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		virtual ~UxThemeApi() = default;
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Copy & Move Semantics o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o

		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Static Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o

		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~o Observer Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
		* @brief  Opens theme data for a window and its associated class
		*
		* @param[in] window     Window handle
		* @param[in] classList  Semicolon-delimited list of theme class names
		*
		* @returns  Valid theme handle
		*
		* @throws  std::invalid_argument  Missing argument
		* @throws  std::system_error      Operation failed
		*/
		SharedTheme
		virtual openThemeData(::HWND window, std::wstring_view classList) const;
		
		/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
		* @brief  Draws the border and fill defined by the visual style for the specified control part
		*
		* @param[in] theme      Theme handle
		* @param[in] dc         Device context
		* @param[in] state      Component and state to draw
		* @param[in] area       Rectangle in which the part is drawn
		* @param[in] clip       [optional] Clipping rectangle 
		*
		* @throws  std::invalid_argument  Missing argument
		* @throws  std::system_error      Operation failed
		*/
		void
		virtual drawThemeBackground(SharedTheme theme, SharedDeviceContext dc, ComponentState state, Rect const& area, std::optional<Rect> clip) const;
		
		/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
		* @brief  Draws one or more edges defined by the visual style
		*
		* @param[in] theme       Theme handle
		* @param[in] dc          Device context
		* @param[in] state       Component and state to draw
		* @param[in] dest        Rectangle in which the edges are drawn
		* @param[in] edge        Combination of one inner-border flag and one outer-border flag
		* @param[in] border      Type of border to draw
		* @param[in] content     [optional] Receives the interior rectangle if provided
		*
		* @returns  Interior rectangle if @p border includes @c BorderFlags::Adjust; otherwise, an empty optional
		* 
		* @throws  std::invalid_argument  Missing argument
		* @throws  std::system_error      Operation failed
		*/
		std::optional<Rect>
		virtual drawThemeEdge(SharedTheme theme, SharedDeviceContext dc, ComponentState state, Rect const& dest, nstd::bitset<EdgeFlags> edge, nstd::bitset<BorderFlags> border) const;

		/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
		* @brief  Draws an icon from an image list with themed effects
		*
		* @param[in] theme      Theme handle
		* @param[in] dc         Device context
		* @param[in] state      Component and state for icon effects
		* @param[in] area       Rectangle in which the icon is drawn
		* @param[in] imageList  Image list containing the icon
		* @param[in] index      Index of icon in the image list
		*
		* @throws  std::invalid_argument  Missing argument
		* @throws  std::system_error      Operation failed
		*/
		void
		virtual drawThemeIcon(SharedTheme theme, SharedDeviceContext dc, ComponentState state, Rect const& area, com::SharedImageList imageList, int index) const;

		/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
		* @brief  Draws text using the color and font defined by the visual style
		*
		* @param[in] theme      Theme handle
		* @param[in] dc         Device context
		* @param[in] state      Component and state that contains the text
		* @param[in] text       Text to draw
		* @param[in] area       Rectangle in which the text is to be drawn
		* @param[in] flags      Text drawing flags
		*
		* @throws  std::invalid_argument  Missing argument
		* @throws  std::system_error      Operation failed
		*/
		void
		virtual drawThemeText(SharedTheme theme, SharedDeviceContext dc, ComponentState state, std::wstring_view text, Rect const& area, nstd::bitset<DrawTextFlags> flags) const;
		
		/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
		* @brief  Calculates the original size of the part defined by the visual style
		*
		* @param[in] theme      Theme handle
		* @param[in] dc         Device context
		* @param[in] state      Component and state to calculate size for
		* @param[in] kind       Kind of size to retrieve
		* @param[in] area       [optional] Drawing destination; poorly documented
		*
		* @returns  Size of the specified part
		*
		* @throws  std::invalid_argument  Missing argument
		* @throws  std::system_error      Operation failed
		*/
		Size
		virtual getThemePartSize(SharedTheme theme, SharedDeviceContext dc, ComponentState state, SizeKind kind, std::optional<Rect> area) const;
		
		/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
		* @brief  Retrieves the RGB colour associated with a theme colour
		*
		* @param[in] theme      Theme handle
		* @param[in] state      Component and state that contains the color property
		* @param[in] property   Theme colour identifier
		*
		* @returns  RGB color value
		*
		* @throws  std::invalid_argument  Missing argument
		* @throws  std::system_error      Operation failed
		*/
		Colour
		virtual getThemeColour(SharedTheme theme, ComponentState state, ThemeColour property) const;
		
		/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
		* @brief  Retrieves the value of a metric property
		*
		* @param[in] theme      Theme handle
		* @param[in] dc         Device context
		* @param[in] state      Component and state that contains the metric property
		* @param[in] metric     Property to retrieve
		*
		* @returns  Metric value
		*
		* @throws  std::invalid_argument  Missing argument
		* @throws  std::system_error      Operation failed
		*/
		int
		virtual getThemeMetric(SharedTheme theme, SharedDeviceContext dc, ComponentState state, ThemeMetric metric) const;
		
		/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
		* @brief  Retrieves the bounding rectangle of the background
		*
		* @param[in] theme      Theme handle
		* @param[in] dc         Device context
		* @param[in] state      Component and state to retrieve extent for
		* @param[in] content    Rectangle that contains the content area
		*
		* @returns  Bounding rectangle of the background
		*
		* @throws  std::invalid_argument  Missing argument
		* @throws  std::system_error      Operation failed
		*/
		Rect
		virtual getThemeBackgroundExtent(SharedTheme theme, SharedDeviceContext dc, ComponentState state, Rect const& content) const;

		/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
		* @brief  Calculates the size and location of text when rendered in the themed font
		*
		* @param[in] theme      Theme handle
		* @param[in] dc         Device context
		* @param[in] state      Component and state that contains the font
		* @param[in] text       Text to measure
		* @param[in] flags      Text drawing flags
		* @param[in] bounds     [optional] Bounding rectangle for text layout
		*
		* @returns  Rectangle containing the text extent
		*
		* @throws  std::invalid_argument  Missing argument
		* @throws  std::system_error      Operation failed
		*/
		Rect
		virtual getThemeTextExtent(SharedTheme theme, SharedDeviceContext dc, ComponentState state, std::wstring_view text, nstd::bitset<DrawTextFlags> flags, std::optional<Rect> bounds) const;

		/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
		* @brief  Tests whether a visual style for the current application is active
		*
		* @returns  @c true if a visual style is active; otherwise @c false
		*/
		bool
		virtual isThemeActive() const;
		
		/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
		* @brief  Tests whether the current application is themed
		*
		* @returns  @c true if the application is themed; otherwise @c false
		*/
		bool
		virtual isAppThemed() const;
		
		/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
		* @brief  Tests whether a theme part is defined
		*
		* @param[in] theme      Theme handle
		* @param[in] state      Component and state to test
		*
		* @returns  @c true if the part is defined; otherwise @c false
		*
		* @throws  std::invalid_argument  Missing argument
		*/
		bool
		virtual isThemePartDefined(SharedTheme theme, ComponentState state) const;
		
		/* ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` ` */ /*!
		* @brief  Sets the window theme
		*
		* @param[in] window        Window handle
		* @param[in] subAppName    [optional] Subapplication name to use in place of the calling application's name
		* @param[in] subIdList     [optional] Semicolon-delimited list of class name/ID pairs
		*
		* @throws  std::invalid_argument  Missing argument
		* @throws  std::system_error      Operation failed
		*
		* @remarks  If both @p subAppName and @p subIdList are empty, the theme is reset to default
		*/
		void
		virtual setWindowTheme(::HWND window, std::wstring_view subAppName, std::wstring_view subIdList) const;

		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Mutator Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	};

	using SharedUxThemeApi = std::shared_ptr<UxThemeApi>;
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Non-member Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Global Functions o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::forms
{
	SharedUxThemeApi
	FormsExport uxThemeApi();
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=-o End of File o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
