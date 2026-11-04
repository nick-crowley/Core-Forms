/* o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o */ /*!
* @copyright	Copyright (c) 2024, Nick Crowley. All rights reserved.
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
#include "controls/RadioButtonControl.h"
#include "lookNfeel/LookNFeelProvider.h"
#include "graphics/BoundedValue.h"
#include "graphics/FontBuilder.h"
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Name Imports o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Forward Declarations o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Macro Definitions o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Constants & Enumerations o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Class Declarations o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::forms
{
	//! @brief  Accessible radio button which changes its background colour to represent it's state
	class IlluminatedRadioButtonControl : public RadioButtonControl
	{
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Types & Constants o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	private:
		using base = RadioButtonControl;
		using type = IlluminatedRadioButtonControl;

		using ColourCollection = std::vector<Colour>;
		using BoundedColourIterator = BoundedValue<ColourCollection::const_iterator>;

		uintptr_t constexpr
		static HighlightTick = 42;
		
		uintptr_t constexpr
		static PulsingTick = 43;
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Representation o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	private:
		std::optional<Bitmap>        Image;
		std::optional<Bitmap>        IlluminatedOverlay;
		std::optional<Colour>        IlluminationColour;
		std::optional<Bitmap>        DisabledOverlay;
		Colour                       DisabledColour = to_colour(this->LookNFeel->secondary());
		std::optional<Bitmap>        SelectedOverlay;
		Colour                       SelectedColour = Colour::Gold;
		forms::Font                  AttentionFont;
		forms::Font                  SelectedFont;
		DeviceContext                MemorySurface;
		ColourCollection             HighlightSpectrum;
		BoundedColourIterator        CurrentHighlight;
		nstd::Coroutine<Percentage>  CurrentPulse;
		bool                         IsMouseOver = false;
		bool                         IsPulsing = false;
		bool                         NeedsAttention = false;
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Construction & Destruction o=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		implicit
		IlluminatedRadioButtonControl(uint16_t id, ControlIdentRange group)
		  : base{id,group},
			AttentionFont{FontBuilder{}.withName(L"Eras Bold ITC").withSize(PointSize{18}).withWeight(FontWeight::Bold)},
			SelectedFont{FontBuilder{}.fromParagraphWith(this->LookNFeel, nullopt, FontWeight::Bold)},
		    MemorySurface{DeviceContext::create(DeviceContext::ScreenDC.handle())}
		{
			this->FontChanged += {*this, &type::this_FontChanged};
			this->MouseMove += {*this, &type::this_MouseMove};
			this->MouseLeave += {*this, &type::this_MouseLeave};
			this->Tick += {*this, &type::this_Tick};
		}
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Copy & Move Semantics o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o

		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Static Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	private:
		std::experimental::generator<Colour>
		static makeColourSequence(Colour from, Colour to, int steps) {
			for (float n = .0f; n <= 99.9f; n += 100.f / steps)
				co_yield interpolate(from, to, Percentage{n});
			co_yield interpolate(from, to, Percentage::Max);
		}
		
		// Spurious C4033 warning
		//  "Flowing off the end of a coroutine results in undefined behavior when promise type 
		//    'nstd::detail::Promise<nstd::Coroutine<core::forms::Percentage,core::meta::use_default_t{}>>' 
		//    does not declare 'return_void'"
#pragma warning (disable : 4033)
		nstd::Coroutine<Percentage>
		static makePulseSequence(int steps) {
			for (double n = 0; true; n += std::numbers::pi_v<double> / steps)
				co_yield Percentage{100 * std::abs(std::sin(n))};

			std::unreachable();
		}
#pragma warning (default : 4033)
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~o Observer Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		Size
		idealSize() const {
			DeviceContext graphics = this->clientDC();
			graphics.setFont(this->SelectedFont);
			final_act(&) noexcept {
				graphics.restore();
			};

			Rect const clientArea = this->clientRect();
			Border const edgeBorder{SystemMetric::cxEdge, SystemMetric::cyEdge};
			Rect const imageArea = (clientArea - 1.5f * edgeBorder).square();
			auto const rightExtent = imageArea.Right + graphics.measureText(this->text()).Width + (3 * 1.5f * SystemMetric::cxEdge);
			return Size{rightExtent, clientArea.Bottom};
		}
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Mutator Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		void
		attention(bool enabled) {
			if (this->NeedsAttention == enabled)
				return;

			this->NeedsAttention = enabled;
			this->invalidate();
		}

		void
		colour(std::optional<Colour> c) {
			Invariant(this->Image != nullopt);
			PostCondition(this->IlluminationColour.has_value() == this->IlluminatedOverlay.has_value());
			if (this->IlluminationColour = c; this->IlluminationColour.has_value())
				this->IlluminatedOverlay = Bitmap::createOverlay(this->MemorySurface.handle(), *this->Image, *this->IlluminationColour);
			else 
				this->IlluminatedOverlay.reset();
			this->invalidate();
		}

		void
		image(Bitmap bmp) {
			this->Image = bmp;
			this->DisabledOverlay = Bitmap::createOverlay(this->MemorySurface.handle(), *this->Image, this->DisabledColour);
			this->SelectedOverlay = Bitmap::createOverlay(this->MemorySurface.handle(), *this->Image, this->SelectedColour);
			this->invalidate();
		}

		void
		pulse(bool enable) {
			if (enable == this->IsPulsing)
				return;
			else if (enable && !this->IsPulsing) {
				this->CurrentPulse = type::makePulseSequence(20);
				this->Timers.add(type::PulsingTick, chrono::milliseconds{50});
			}
			else if (!enable)
				this->Timers.remove(type::PulsingTick);

			this->IsPulsing = enable;
			this->invalidate();
		}

	protected:
		Response 
		virtual onCreate(CreateWindowEventArgs args) override {
			auto const window = to_colour(this->LookNFeel->window());
			auto const highlight = to_colour(this->LookNFeel->highlight());
			this->HighlightSpectrum = ColourCollection{std::from_range, type::makeColourSequence(window, highlight, 6)};
			this->CurrentHighlight = BoundedColourIterator{this->HighlightSpectrum.cbegin(), std::prev(this->HighlightSpectrum.cend())};
			return 0;
		}

		Response 
		virtual onOwnerDraw(OwnerDrawEventArgs args) override {
			if (args.Ident != this->ident())
				return Unhandled;

			// Query state
			if (this->checked())
				args.Item.State |= OwnerDrawState::Checked;
			bool const isChecked = args.Item.State.test(OwnerDrawState::Checked);
			bool const isDisabled = args.Item.State.test(OwnerDrawState::Disabled);
			bool const isFocused = args.Item.State.test(OwnerDrawState::Focus);

			// Cleanup
			final_act(&) noexcept {
				args.Graphics.restore();
			};

			// Background [and selection rectangle]
			Size const  cornerRounding{8, 8};
			Brush const background{**this->CurrentHighlight};
			Pen const   selected{to_colour(this->LookNFeel->tertiary()), 2};
			args.Graphics.setPen(isChecked && !isDisabled ? selected : (Pen const&)StockPen::Hollow);
			args.Graphics.setBrush(background);
			args.Graphics.drawRoundRect(args.Item.Area, cornerRounding);

			// Focus rectangle
			Border const edgeBorder{SystemMetric::cxEdge, SystemMetric::cyEdge};
			if (isFocused && !isDisabled) {
				Pen const dotted{this->LookNFeel->primary(), 1, PenStyle::Dot};
				args.Graphics.setPen(dotted);
				args.Graphics.setBrush(StockBrush::Hollow);
				args.Graphics.drawRoundRect(args.Item.Area - 1.5f * edgeBorder, cornerRounding);
			}

			// Text
			Rect const clientArea = this->clientRect();
			Rect const imageArea = (clientArea - 1.5f * edgeBorder).square();
			Rect const textArea = Rect{imageArea.Right, clientArea.Top, clientArea.Right, clientArea.Bottom} - 1.5f * edgeBorder;
			AnyColour const textColour = isDisabled               ? this->DisabledColour 
			                           : this->IlluminationColour ? *this->IlluminationColour 
			                           :                            this->textColour();
			forms::Font const textFont = isChecked ? this->SelectedFont : this->font();
			args.Graphics.setFont(textFont);
			args.Graphics.textColour(textColour);
			args.Graphics.drawText(this->text(), textArea, DrawTextFlags::VCentre|DrawTextFlags::SingleLine);

			// [optional] Graphic (potentially oscillating opacity)
			if (!this->Image)
				return TRUE;
			this->MemorySurface.setBitmap(*this->Image);
			auto const opacity = this->IsPulsing && !isDisabled ? this->CurrentPulse() : Percentage{100};
			args.Graphics.blendBitmap(this->MemorySurface.handle(), this->Image->area(), imageArea, opacity);
			
			// Illumination (same)
			if (this->IlluminationColour || isDisabled) {
				auto& img = isDisabled ? this->DisabledOverlay : this->IlluminatedOverlay;
				Invariant(img.has_value());
				this->MemorySurface.setBitmap(*img);
				auto const lumens = this->IsPulsing && !isDisabled ? opacity * Percentage{60} : Percentage{60};
				args.Graphics.blendBitmap(this->MemorySurface.handle(), img->area(), imageArea, lumens);
			}

			// Attention
			if (this->NeedsAttention && !isDisabled) {
				args.Graphics.setFont(this->AttentionFont);
				args.Graphics.textColour(Colour::Red, transparent);
				args.Graphics.drawText(L"!", textArea, DrawTextFlags::SimpleCentre);
			}
			return TRUE;
		}

	private:
		void
		this_FontChanged(Window& sender, SetWindowFontEventArgs args) {
			auto newFont = args.NewFont ? args.NewFont : this->font().handle();
			this->SelectedFont = FontBuilder{}.fromExisting(newFont).withWeight(FontWeight::Bold);
		}

		void
		this_MouseLeave(Window& sender, MouseEventArgs args) {
			this->IsMouseOver = false;
			this->Timers.add(type::HighlightTick, chrono::milliseconds{50});
		}
		
		void
		this_MouseMove(Window& sender, MouseEventArgs args) {
			if (!this->IsMouseOver) {
				this->IsMouseOver = true;
				this->requestMouseEvents(MouseTracking::Leave);
				this->Timers.add(type::HighlightTick, chrono::milliseconds{50});
			}
		}

		void
		this_Tick(Window& sender, TimerEventArgs args) {
			if (args.Ident == type::HighlightTick)
			{
				this->IsMouseOver ? ++this->CurrentHighlight : --this->CurrentHighlight;
				this->invalidate();

				if (this->CurrentHighlight.atBounds())
					this->Timers.remove(type::HighlightTick);
			}
			else if (args.Ident == type::PulsingTick)
			{
				this->invalidate();
			}
		}
	};
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Non-member Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Global Functions o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=-o End of File o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

