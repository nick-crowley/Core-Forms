#include "lookNfeel/DarkModernLookNFeel.h"
#include "win/Platform.h"
#pragma comment(lib, "Dwmapi.lib")
#pragma comment(lib, "uxtheme.lib")
using namespace core;
using namespace forms;

std::shared_ptr<ILookNFeelProvider> const
DarkModernLookNFeel::Instance = std::make_shared<DarkModernLookNFeel>();

DarkModernLookNFeel::DarkModernLookNFeel()
{
	this->Colours.Button = SystemColour::ButtonDkShadow;
	this->Colours.Caption = { .Active = Colour::Black, .Inactive = Colour::DarkGrey};
	this->Colours.Control = Colour::DarkGrey;
    this->Colours.Highlight = SystemColour::GrayText;
    this->Colours.Primary = Colour::White;
    this->Colours.Secondary = SystemColour::ButtonDkShadow;
    this->Colours.Tertiary = SystemColour::ButtonShadow;
	this->Colours.Window = Colour::DarkGrey;
}

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif

void
DarkModernLookNFeel::onWindowCreated(Window& wnd) const {
	
	BOOL constexpr
	static enable = TRUE;

	if (!wnd.parent() && win::platform() >= win::Platform::Windows11)
		if (!::DwmSetWindowAttribute(wnd.handle(), DWMWA_USE_IMMERSIVE_DARK_MODE, &enable, sizeof(enable)))
			clog << Failure{"DwmSetWindowAttribute() failed: {}", win::LastError{}.str()};
}
