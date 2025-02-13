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
#include "controls/Control.h"
#include "forms/WindowClass.h"
#include "com/SharedPtr.h"
#pragma comment (lib, "Strmiids.lib")
#pragma comment (lib, "Quartz.lib")
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Name Imports o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Forward Declarations o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Macro Definitions o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Constants & Enumerations o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Class Declarations o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::forms
{
	class AnimationControl : public Control 
	{
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Types & Constants o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	private:
		using type = AnimationControl;
		
		using SharedGraphBuilder = com::shared_ptr<::IGraphBuilder>;
		using SharedMediaControl = com::shared_ptr<::IMediaControl>;
		using SharedMediaEventEx = com::shared_ptr<::IMediaEventEx>;
		using SharedMediaSeeking = com::shared_ptr<::IMediaSeeking>;
		using SharedMediaPosition = com::shared_ptr<::IMediaPosition>;
		using SharedFilter = com::shared_ptr<::IBaseFilter>;
		struct vmr7 {
			using SharedWindowlessControl = com::shared_ptr<::IVMRWindowlessControl>;
			using SharedFilterConfig = com::shared_ptr<::IVMRFilterConfig>;
		};
		struct vmr9 {
			using SharedWindowlessControl = com::shared_ptr<::IVMRWindowlessControl9>;
			using SharedFilterConfig = com::shared_ptr<::IVMRFilterConfig9>;
		};

		enum class GraphState { Stopped, Running };

	protected:
		class AnimationNotificationDictionary : public forms::MessageDictionary {
			using base = forms::MessageDictionary;
		public:
			AnimationNotificationDictionary() : base({
	#define MakeMessageName(msg)  { msg, #msg }
				MakeMessageName(NM_CLICK)
	#undef MakeMessageName
				})
			{}
		};
		
		class AnimationWindowClass : public forms::WindowClass {
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Types & Constants o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
		public:
			using const_reference = AnimationWindowClass const&;
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Representation o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
		public:
			::WNDPROC	OriginalWndProc;
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-o Construction & Destruction o=~-~=~-~=~-~=~-~=~-~=~-~=~o
		public:
			AnimationWindowClass() : forms::WindowClass{win::ResourceId{ANIMATE_CLASS}}  {
				this->Name = win::ResourceId{L"Custom.ANIMATION"};
				this->OriginalWndProc = std::exchange(this->WndProc, Window::defaultMessageHandler);
				this->Style |= ClassStyle::GlobalClass;
				this->registér();
			}
		};

		//! @brief  Sent by graph when events are available
		LRESULT constexpr
		static UM_GRAPHNOTIFY = WM_USER + 1;

	public:
		using WindowClass = AnimationWindowClass;

		//! @brief  User-friendly way of specifying playback speed
		class PlaybackSpeed {
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Representation o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
		private:
			double  Speed = 1.0;
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-o Construction & Destruction o=~-~=~-~=~-~=~-~=~-~=~-~=~o
		public:
			constexpr explicit
			PlaybackSpeed(double s) noexcept : Speed{s}
			{}
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Copy & Move Semantics o-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
		public:
			satisfies(PlaybackSpeed,
				constexpr IsRegular noexcept,
				constexpr IsSortable noexcept
			);
			// o~-~=~-~=~-~=~-~=~-~=~-~=~o Observer Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~o
		public:
			PlaybackSpeed constexpr
			half() const noexcept {
				return PlaybackSpeed{this->Speed / 2};
			}

			PlaybackSpeed constexpr
			quarter() const noexcept {
				return PlaybackSpeed{this->Speed / 4};
			}

			PlaybackSpeed constexpr
			doublé() const noexcept {
				return PlaybackSpeed{this->Speed * 2};
			}

			constexpr implicit
			operator double() const noexcept {
				return this->Speed;
			}
		};

		PlaybackSpeed const
		static doublé;

		PlaybackSpeed const
		static half;

		PlaybackSpeed const
		static normal;
		
		PlaybackSpeed const
		static quarter;

		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Representation o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	private:
		SharedGraphBuilder            GraphBuilder;
		SharedFilter                  Renderer;
		SharedMediaControl            Controller;
		SharedMediaSeeking            Seeking;
		SharedMediaPosition           Position;
		SharedMediaEventEx            Events;
		vmr9::SharedWindowlessControl Window;
		GraphState                    Playback = GraphState::Stopped;
		bool                          LoopForever = false;
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Construction & Destruction o=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		implicit
		AnimationControl(uint16_t id) 
		  : Control{id}
		{}
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Copy & Move Semantics o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o

		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Static Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o

		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~o Observer Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		bool
		virtual ownerDraw() const noexcept override {
			return false;
		}
		
		bool
		playing() const noexcept {
			return this->Window && this->Playback == GraphState::Running;
		}
		
		WindowRole
		virtual role() const noexcept override {
			return WindowRole::Animation;
		}

		AnimationWindowClass::const_reference
		virtual wndcls() const override {
			AnimationWindowClass const
			static wc;

			return wc;
		}
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Mutator Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		void
		play(filesystem::path filename, std::optional<PlaybackSpeed> speed = nullopt, std::optional<unsigned> playbackCount = nullopt)
		{
			Invariant(this->exists());

			// Query background colour first (throws if transparent)
			auto const backgroundColour = forms::to_colour(this->LookNFeel->window());

			// Stop and tear-down if running
			if (this->playing()) {
				win::ThrowingHResult hr = this->Controller->Stop();
				this->Playback = GraphState::Stopped;
				hr = this->Events->SetNotifyWindow(NULL, NULL, NULL);
				this->releaseAll();
			}
			
			// Construct filter graph and VMR-v9 renderer
			this->GraphBuilder = com::make_shared<CLSID_FilterGraph, IGraphBuilder>(com::ClassContext::InProcServer);
			this->Renderer = com::make_shared<CLSID_VideoMixingRenderer9, IBaseFilter>(com::ClassContext::InProcServer);

			// Configure windowless rendering
			win::ThrowingHResult hr = this->GraphBuilder->AddFilter(this->Renderer, L"VMR-9");
			scoped {
				vmr9::SharedFilterConfig config{this->Renderer};
				hr = config->SetRenderingMode(VMRMode_Windowless);
				this->Window = vmr9::SharedWindowlessControl{this->Renderer};
				hr = this->Window->SetVideoClippingWindow(this->handle());
				hr = this->Window->SetBorderColor(std::to_underlying(backgroundColour));
			}

			this->Controller = SharedMediaControl{this->GraphBuilder};
			this->Events = SharedMediaEventEx{this->GraphBuilder};
			this->Seeking = SharedMediaSeeking{this->GraphBuilder};
			this->Position = SharedMediaPosition{this->GraphBuilder};

			hr = this->Events->SetNotifyWindow(reinterpret_cast<OAHWND>(this->handle()), type::UM_GRAPHNOTIFY, win::Unused<LONG_PTR>);
			hr = this->Window->SetVideoPosition(nullptr, this->clientRect());

			this->LoopForever = (playbackCount == nullopt);
			hr = this->GraphBuilder->RenderFile(filename.native().c_str(), win::Reserved<wchar_t const*>);

#ifdef RETURNS_EINVALIDARG_IN_ALL_CASES
			hr = this->Seeking->SetRate(speed.value_or(normal));
#endif
			hr = this->Controller->Run();
			this->Playback = GraphState::Running;

			this->invalidate(true);
			this->update();
		}
		
		void
		pause() {
			if (this->Playback == GraphState::Running)
			{
				win::ThrowingHResult hr = this->Controller->Pause();
				this->Playback = GraphState::Stopped;
			}
		}
		
		void
		resume() {
			if (this->Playback == GraphState::Stopped)
			{
				win::ThrowingHResult hr = this->Controller->Run();
				this->Playback = GraphState::Running;
			}
		}

		void
		seek(intptr_t frame) {
			win::ThrowingHResult hr = this->Seeking->SetPositions(&frame, AM_SEEKING_AbsolutePositioning, NULL, AM_SEEKING_NoPositioning);
		}
		
		void
		stop() {
			if (this->Playback == GraphState::Running)
			{
				win::ThrowingHResult hr = this->Controller->Stop();
				this->Playback = GraphState::Stopped;
			}
		}

	protected:
		gsl::czstring
		virtual notificationName(::UINT notification) override {
			AnimationNotificationDictionary const  static names;
			return names.at(notification);
		}

		Response 
		virtual onPaint(PaintWindowEventArgs args) override {
			if (this->Window) {
				Invariant(args.Graphics.handle() != nullptr);
				this->Window->RepaintVideo(this->handle(), args.Graphics.handle());
			}
			else
				args.Graphics.fillRect(args.Area, forms::Brush{this->LookNFeel->window()}.handle());
			return 0;
		}
		
		::LRESULT 
		virtual onRouteUnhandled(::UINT message, ::WPARAM wParam, ::LPARAM lParam) override {
			return this->subclassedWndProc(message, wParam, lParam);
		}
		
		Response 
		virtual onUser(UserEventArgs args) {
			if (args.Message == type::UM_GRAPHNOTIFY) {
				this->filterGraph_EventAvailable();
				return 0;
			}
			return Unhandled;
		}

	private:
		void
		filterGraph_EventAvailable() {
			// Protected against delayed arrival
			if (!this->Events)
				return;
			
			// Process all queued events
			LONG code;
			std::pair<::LONG_PTR,::LONG_PTR> params;
			chrono::milliseconds constexpr timeout{100};
			while (win::HResult{this->Events->GetEvent(&code, &params.first, &params.second, win::Long{timeout.count()})})
			{
				// Free memory associated with callback, since we're not using it
				win::ThrowingHResult hr = this->Events->FreeEventParams(code, params.first, params.second);

				// If this is the end of the clip, reset to beginning
				switch (code) {
				case EC_COMPLETE:
					if (this->LoopForever)
						this->seek(0);
					else
						this->pause();
					break;
				}
			}
		}
		
		void
		releaseAll() {
			this->Events.reset();
			this->Position.reset();
			this->Seeking.reset();
			this->Controller.reset();
			this->Renderer.reset();
			this->Window.reset();
			this->GraphBuilder.reset();
		}
		
#ifdef CAUSED_ACCESS_VIOLATION_IN_DDRAW_DLL
		void render(filesystem::path filename)
		{
			 SharedFilterGraph2 = com::shared_ptr<IFilterGraph2>;

		    // Get the IFilterGraph2 interface from the Filter GraphBuilder Manager.
			SharedFilterGraph2 graph{this->GraphBuilder};
			SharedFilter sourceFilter;
			hr = this->GraphBuilder->AddSourceFilter(filename.native().c_str(), L"SOURCE", std::out_ptr(sourceFilter, adopt));

			SharedFilter audioFilter = com::make_shared<CLSID_DSoundRender, ::IBaseFilter>(com::ClassContext::InProcServer);
			hr = this->GraphBuilder->AddFilter(audioFilter, L"Audio Renderer");

			
			using SharedPin = com::shared_ptr<IPin>;
			using SharedPinEnumerator = com::shared_ptr<IEnumPins>;
			
			SharedPinEnumerator pinEnumerator;
			hr = sourceFilter->EnumPins(std::out_ptr(pinEnumerator, adopt));
			SharedPin pin;
			bool anySucceeded{};
			while (com::Boolean(hr = pinEnumerator->Next(1, std::out_ptr(pin, adopt), nullptr))) {
				win::HResult hr2 = graph->RenderEx(pin, AM_RENDEREX_RENDERTOEXISTINGRENDERERS, nullptr);
				anySucceeded |= (bool)hr2;
				//pin.reset();
			}

		    // Try to remove any unconnected filters.
			using SharedFilterEnumerator = com::shared_ptr<IEnumFilters>;
			SharedFilterEnumerator filterEnumerator;
			hr = this->GraphBuilder->EnumFilters(std::out_ptr(filterEnumerator,adopt));
			SharedFilter filter;
			while (com::Boolean{hr = filterEnumerator->Next(1, std::out_ptr(filter,adopt), nullptr)}) {
				hr = filter->EnumPins(std::out_ptr(pinEnumerator,adopt));
				
				bool connected{};
				while (!connected && com::Boolean{hr = pinEnumerator->Next(1, std::out_ptr(pin,adopt), nullptr)}) {
					SharedPin tmp;
					win::HResult hr2 = pin->ConnectedTo(std::out_ptr(tmp,adopt));
					connected = (hr2 || (hr2 != VFW_E_NOT_CONNECTED));
					//pin.reset();
				}

				if (connected) {
					//filter.reset();
					continue;
				}

				while (com::Boolean{hr = pinEnumerator->Next(1, std::out_ptr(pin,adopt), nullptr)}) {
					hr = pin->Disconnect();
					//pin.reset();
				}
				this->GraphBuilder->RemoveFilter(filter);
				//filter.reset();
				hr = filterEnumerator->Reset();
			}

			//audioFilter.detach();
			sourceFilter.detach();
		}
#endif
	};

	AnimationControl::PlaybackSpeed constexpr
	inline AnimationControl::doublé{2.0};

	AnimationControl::PlaybackSpeed constexpr
	inline AnimationControl::half{0.5};
	
	AnimationControl::PlaybackSpeed constexpr
	inline AnimationControl::normal{1.0};

	AnimationControl::PlaybackSpeed constexpr
	inline AnimationControl::quarter{0.25};
}	// namespace core::forms
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Non-member Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Global Functions o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=-o End of File o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o