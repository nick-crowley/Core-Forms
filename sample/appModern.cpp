#include "library/core.forms.h"
#include "dialogs/Dialog.h"
#include "lookNFeel/DarkRetroLookNFeel.h"
#include "Resource.h"
using namespace core;
using namespace forms::literals;

// Define primitive form capable of running "IDD_MODERN"
class ModernUi : public forms::Dialog
{
	using base = forms::Dialog;
	
private:
	forms::LabelControl Heading = IDC_HEADING1;
	forms::LabelControl SubHeading = IDC_HEADING2;
	forms::CheckBoxControl Option = IDC_CHECK1;
	forms::ButtonControl OkBtn = IDOK;
	forms::ButtonControl CancelBtn = IDCANCEL;
	
public:
	ModernUi() 
	  : base{
	      win::ResourceId{IDD_MODERN}, 
	      forms::EarlyBoundControlCollection{&this->OkBtn, &this->CancelBtn, &this->Heading, 
		                                     &this->SubHeading, &this->Option}
	    }
	{
		this->OkBtn.Clicked += {*this, &ModernUi::Button_Clicked};
		this->CancelBtn.Clicked += {*this, &ModernUi::Button_Clicked};

		using enum forms::Side;
		this->OkBtn.anchors(Right|Bottom);
		this->CancelBtn.anchors(Right|Bottom);
	}

protected:
	forms::Response 
	virtual onInitDialog(forms::InitDialogEventArgs args) override {
		this->Heading.font(this->LookNFeel->heading1());
		this->SubHeading.font(this->LookNFeel->heading2());
		return args.SetInitialFocus;
	}

	void
	virtual onLoadDialog(forms::LoadTemplateEventArgs args) override {
		auto const ownerDrawControls = {IDOK,IDCANCEL,IDC_CHECK1};
		for (auto& item : args.Template.Controls)
			if (ranges::any_of(ownerDrawControls, [id=item.Ident](uint32_t arg){ return arg==id; }))
				item.setOwnerDraw();
	}
	
private:
	void
	Button_Clicked(Window& sender)
	{
		this->endModal(sender.ident());
	}
};



// DevTesting sample: Display modal dialog and exit
int16_t
intern run(std::wstring_view const cmdLine)
{
	clog.attach(std::cout);
	startupBanner();

	// Set modern look-n-feel
	forms::lookNFeel = forms::DarkRetroLookNFeel::Instance;
	
	// Display modal dialog
	ModernUi mainDlg;
	std::ignore = mainDlg.showModal();
	return 0;
}

// Entry point
int main() 
try 
{
	// Define program meta-data
	meta::Settings<program_name> = "Core.Forms ModernUi UI Application";
	meta::Settings<program_version> = "Demo";

	return run(L"");
}
catch (std::exception const& e)
{
	clog << e;
	return -1;
}
