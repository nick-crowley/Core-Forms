#include "library/core.forms.h"
#include "dialogs/Dialog.h"
#include "com/Apartments.h"
#include "win/StructuredExceptionSentry.h"
#include "Resource.h"
using namespace core;

class DevPictureControl : public forms::PictureControl
{
public:
	implicit
	DevPictureControl(uint16_t id) : forms::PictureControl{id}
	{}

	forms::Response
	virtual onOwnerDraw(forms::OwnerDrawEventArgs args) override {
		if (args.Ident != this->ident())
			return Unhandled;

		args.Graphics.fillRect(args.Item.Area, forms::Brush{forms::Colour::Black}.handle());

		if (auto img = this->image(); img)
		{
			auto memory = forms::DeviceContext::create(args.Graphics.handle());
			memory.setBitmap(*img);
			args.Graphics.blendBitmap(memory.handle(), img->area(), this->clientRect(), forms::Percentage{100});

			// Should be 40% blue
			auto overlay = forms::Bitmap::createOverlay(memory.handle(), *img, forms::Colour::Blue);
			memory.setBitmap(overlay);
			args.Graphics.blendBitmap(memory.handle(), overlay.area(), this->clientRect(), forms::Percentage{60});
		}

		return Unhandled;
	}
};

// Define primitive form capable of running "IDD_BASICFORM"
class BasicForm : public forms::Dialog
{
	using base = forms::Dialog;
	
private:
	// Define which controls we want to be managed by Core-Forms. These will be subclassed at
	//  display-time whereas controls not listed here will have standard Window classes and their 
	//  default system-provided appearance and behaviour.
	forms::ButtonControl OkBtn = IDOK;
	forms::ButtonControl CancelBtn = IDCANCEL;
	DevPictureControl DevPicture = IDC_PICTURE;
	forms::ButtonControl PrevBtn = IDC_PREV;
	forms::LabelControl  Label1 = IDC_LABEL;
	forms::LabelControl  Label2 = IDC_LABEL2;
	forms::ButtonControl NextBtn = IDC_NEXT;

public:
	BasicForm() : base{win::ResourceId{IDD_BASICFORM}, 
		// Providing controls to a base-class via its constructor involves passing objects whose 
		//  memory has not been initialized. Only their address is valid and any attempt to use
		//  them results in undefined behaviour so we use an @c EarlyBoundControlCollection to save
		//  their addresses until the dialog is displayed, at which point, they are "bound" to
		//  controls in the dialog resource.
		forms::EarlyBoundControlCollection{&this->OkBtn, &this->CancelBtn, &this->DevPicture, &this->PrevBtn, &this->NextBtn, &this->Label1, &this->Label2}}
	{
		// Event listeners are attached using the same syntax as C#. Global functions and lambda
		//  functions are supported as well as class methods.
		this->OkBtn.Clicked += {*this, &BasicForm::Button_Clicked};
		this->CancelBtn.Clicked += {*this, &BasicForm::Button_Clicked};
		this->NextBtn.Clicked += {*this, &BasicForm::NextBtn_Clicked};
		this->PrevBtn.Clicked += {*this, &BasicForm::PrevBtn_Clicked};
	}

private:
	forms::Response
	virtual onInitDialog(forms::InitDialogEventArgs args)
	{
		this->DevPicture.image(forms::Bitmap::load(LR"(C:\Users\ncrowley\source\hackathon\appMessageHost\bin\Debug\gfx\PasswordFactor32.bmp)"));
		this->Label2.reposition(this->Label1.wndRect(*this));
		this->Label2.hide();
		return 0;
	}

	void
	Button_Clicked(Window& sender) {
		this->endModal(sender.ident());
	}

	void
	NextBtn_Clicked(Window& sender) {
		::AnimateWindow(this->Label1.handle(), 100, AW_SLIDE|AW_HOR_POSITIVE|AW_HIDE);
		::AnimateWindow(this->Label1.handle(), 100, AW_SLIDE|AW_HOR_POSITIVE);
		
	}

	void
	PrevBtn_Clicked(Window& sender) {
		::AnimateWindow(this->Label1.handle(), 200, AW_SLIDE|AW_HOR_NEGATIVE|AW_HIDE);
		::AnimateWindow(this->Label1.handle(), 200, AW_SLIDE|AW_HOR_NEGATIVE);
	}
};

// Entry point
int16_t run() 
try 
{
	// @c core::LogStream supports writing to any std::ostream, eg. file on disc. Alternatively we
	//  can also use std::cout and view the output in the console.
	clog.attach(std::cout);

	// Boilerplate logging entries containing standard system information are provided for diagnostic 
	//  purposes. If program name and version meta-data is provided, this is also emitted here.
	startupBanner();

	// Setup
	forms::setLookNFeel(forms::VisualStyle::Modern, forms::ColourScheme::Dark);
	com::detail::SharedApartment unnamed;
	win::StructuredExceptionSentry unnamed;

	// Display modal dialog
	BasicForm mainDlg;
	std::ignore = mainDlg.showModal();
	return 0;
}
catch (std::exception const& e)
{
	// @c core::LogStream natively supports @c std::exception derived types
	clog << e;
	return -1;
}

// Entry point
int main()
{
	// Define program meta-data
	meta::Settings<program_name> = "Basic Core.Forms Application";
	meta::Settings<program_version> = "Demo";

	return run();
}
