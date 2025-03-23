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
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Header Files o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
#pragma comment(lib, "UxTheme.lib")
#include "lookNfeel/UxThemeApi.h"
#include "win/HResult.h"
using namespace core;

forms::SharedUxThemeApi
forms::uxThemeApi()
{
	std::shared_ptr const static api = std::make_shared<UxThemeApi>();
	return api;
}

forms::SharedTheme
forms::UxThemeApi::openThemeData(::HWND window, std::wstring_view classList) const
{
	ThrowIfEmpty(window);
	ThrowIfEmpty(classList);

	if (::HTHEME theme = ::OpenThemeData(window, classList.data()); !theme)
		win::HResult{ E_FAIL }.throwAlways("OpenThemeData() failed");
	else
		return SharedTheme{ theme };
}

void
forms::UxThemeApi::drawThemeBackground(SharedTheme theme, SharedDeviceContext dc, ComponentState state, Rect const& area, std::optional<Rect> clip) const
{
	ThrowIfEmpty(theme);
	ThrowIfEmpty(dc);

	if (win::HResult r = ::DrawThemeBackground(*theme, *dc, state.Component, state.State, area.cast<::RECT const*>(), (clip ? clip->cast<::RECT const*>() : nullptr)); !r)
		r.throwAlways("DrawThemeBackground() failed");
}

std::optional<Rect>
forms::UxThemeApi::drawThemeEdge(SharedTheme theme, SharedDeviceContext dc, ComponentState state, Rect const& dest, nstd::bitset<EdgeFlags> edge, nstd::bitset<BorderFlags> border) const
{
	ThrowIfEmpty(theme);
	ThrowIfEmpty(dc);

	Rect content;
	if (win::HResult r = ::DrawThemeEdge(*theme, *dc, state.Component, state.State, dest.cast<::RECT const*>(), edge.value(), border.value(), (border.test(BorderFlags::Adjust) ? content.cast<::RECT*>() : nullptr)); !r)
		r.throwAlways("DrawThemeEdge() failed");
	return nstd::make_optional_if<Rect>(border.test(BorderFlags::Adjust), content);
}

void
forms::UxThemeApi::drawThemeIcon(SharedTheme theme, SharedDeviceContext dc, ComponentState state, Rect const& area, com::SharedImageList imageList, int index) const
{
	ThrowIfEmpty(theme);
	ThrowIfEmpty(dc);
	ThrowIfEmpty(imageList);

	if (win::HResult r = ::DrawThemeIcon(*theme, *dc, state.Component, state.State, area.cast<::RECT const*>(), IImageListToHIMAGELIST(imageList.get()), index); !r)
		r.throwAlways("DrawThemeIcon() failed");
}

void
forms::UxThemeApi::drawThemeText(SharedTheme theme, SharedDeviceContext dc, ComponentState state, std::wstring_view text, Rect const& area, nstd::bitset<DrawTextFlags> flags) const
{
	ThrowIfEmpty(theme);
	ThrowIfEmpty(dc);
	ThrowIfEmpty(text);

	if (win::HResult r = ::DrawThemeText(*theme, *dc, state.Component, state.State, text.data(), win::Int(text.size()), flags.value(), win::Reserved<DWORD>, area.cast<::RECT const*>()); !r)
		r.throwAlways("DrawThemeText() failed");
}

forms::Size
forms::UxThemeApi::getThemePartSize(SharedTheme theme, SharedDeviceContext dc, ComponentState state, SizeKind kind, std::optional<Rect> area) const
{
	ThrowIfEmpty(theme);
	ThrowIfEmpty(dc);

	::SIZE size{};
	if (win::HResult r = ::GetThemePartSize(*theme, *dc, state.Component, state.State, (area ? area->cast<::RECT const*>() : nullptr), static_cast<THEMESIZE>(kind), &size); !r)
		r.throwAlways("GetThemePartSize() failed");
	else
		return Size{ size };
}

forms::Colour
forms::UxThemeApi::getThemeColour(SharedTheme theme, ComponentState state, ThemeColour property) const
{
	ThrowIfEmpty(theme);

	::COLORREF color{};
	if (win::HResult r = ::GetThemeColor(*theme, state.Component, state.State, std::to_underlying(property), &color); !r)
		r.throwAlways("GetThemeColor() failed");
	else
		return Colour{ color };
}

int
forms::UxThemeApi::getThemeMetric(SharedTheme theme, SharedDeviceContext dc, ComponentState state, ThemeMetric metric) const
{
	ThrowIfEmpty(theme);

	int value{};
	if (win::HResult r = ::GetThemeMetric(*theme, *dc, state.Component, state.State, std::to_underlying(metric), &value); !r)
		r.throwAlways("GetThemeInt() failed");
	else
		return value;
}

forms::Rect
forms::UxThemeApi::getThemeBackgroundExtent(SharedTheme theme, SharedDeviceContext dc, ComponentState state, Rect const& content) const
{
	ThrowIfEmpty(theme);
	ThrowIfEmpty(dc);

	forms::Rect extent;
	if (win::HResult r = ::GetThemeBackgroundExtent(*theme, *dc, state.Component, state.State, content.cast<::RECT const*>(), extent.cast<::RECT*>()); !r)
		r.throwAlways("GetThemeBackgroundExtent() failed");
	else
		return extent;
}

forms::Rect
forms::UxThemeApi::getThemeTextExtent(SharedTheme theme, SharedDeviceContext dc, ComponentState state, std::wstring_view text, nstd::bitset<DrawTextFlags> flags, std::optional<Rect> bounds) const
{
	ThrowIfEmpty(theme);
	ThrowIfEmpty(dc);
	ThrowIfEmpty(text);

	forms::Rect extent;
	if (win::HResult r = ::GetThemeTextExtent(*theme, *dc, state.Component, state.State, text.data(), win::Int(text.size()), flags.value(), (bounds ? bounds->cast<::RECT const*>() : nullptr), extent.cast<::RECT*>()); !r)
		r.throwAlways("GetThemeTextExtent() failed");
	else
		return extent;
}

bool
forms::UxThemeApi::isThemeActive() const
{
	return ::IsThemeActive() != FALSE;
}

bool
forms::UxThemeApi::isAppThemed() const
{
	return ::IsAppThemed() != FALSE;
}

bool
forms::UxThemeApi::isThemePartDefined(SharedTheme theme, ComponentState state) const
{
	ThrowIfEmpty(theme);
	return ::IsThemePartDefined(*theme, state.Component, state.State) != FALSE;
}

void
forms::UxThemeApi::setWindowTheme(::HWND window, std::wstring_view subAppName, std::wstring_view subIdList) const
{
	ThrowIfEmpty(window);

	if (win::HResult r = ::SetWindowTheme(window, subAppName.data(), subIdList.data()); !r)
		r.throwAlways("SetWindowTheme() failed");
}
