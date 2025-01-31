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
#include "library/core.Forms.h"
#include "com/Method.h"
#include "com/Property.h"
#include "com/BasicString.h"
#include "com/SharedPtr.h"
#include "com/Variant.h"
#include "forms/AccessibleDecorator.h"
#include "forms/AccessibilityFlags.h"
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Name Imports o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Forward Declarations o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Macro Definitions o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Constants & Enumerations o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Class Declarations o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::forms
{
	class AccessibleWindow
	{
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Types & Constants o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	private:
		using type = AccessibleWindow;

		//! @brief  Provides shared-ownership and simplified interface over an ::IAccessible object
		class AccessibleAdapter 
		{
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Types & Constants o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
		private:
			using type = AccessibleAdapter;

			using interface_type = ::IAccessible;

			auto constexpr
			inline static boolean = adapt<1, com::Boolean>;
		
			auto constexpr
			inline static dispatch = adapt<1, com::SharedDispatch, meta::adopt_t>;
		
			auto constexpr
			inline static string = adapt<1, com::bstring, meta::adopt_t>;
		
			auto constexpr
			inline static variant = adapt<1, com::variant>;
			
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Representation o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
		private:
			com::shared_ptr<interface_type>  Object;

		public:
			com::ReadOnlyProperty<&interface_type::get_accFocus>      accFocus{*this->Object, "accFocus"};
			com::ReadOnlyProperty<&interface_type::get_accSelection>  accSelection{*this->Object, "accSelection"};
			com::ReadOnlyProperty<&interface_type::get_accParent>     accParent{*this->Object, "accParent"};
			com::ReadOnlyProperty<&interface_type::get_accChildCount> accChildCount{*this->Object, "accChildCount"};
		
			com::Method<&interface_type::get_accChild,1,dispatch>     accChild{*this->Object, "accChild"};
			com::Method<&interface_type::get_accName,1,string>        accName{*this->Object, "accName"};
			com::Method<&interface_type::get_accValue,1,string>       accValue{*this->Object, "accValue"};
			com::Method<&interface_type::get_accDescription,1,string> accDescription{*this->Object, "accDescription"};
			com::Method<&interface_type::get_accRole,1,variant>       accRole{*this->Object, "accRole"};
			com::Method<&interface_type::get_accState,1,variant>      accState{*this->Object, "accState"};
			com::Method<&interface_type::get_accHelp,1,string>        accHelp{*this->Object, "accHelp"};
			com::Method<&interface_type::get_accHelpTopic,1>          accHelpTopic{*this->Object, "accHelpTopic"};
			com::Method<&interface_type::get_accKeyboardShortcut,1>   accKeyboardShortcut{*this->Object, "accKeyboardShortcut"};
			com::Method<&interface_type::get_accDefaultAction,1>      accDefaultAction{*this->Object, "accDefaultAction"};
			com::Method<&interface_type::accSelect>                   accSelect{*this->Object, "accSelect"};
			com::Method<&interface_type::accLocation>                 accLocation{*this->Object, "accLocation"};
			com::Method<&interface_type::accNavigate,1,variant>       accNavigate{*this->Object, "accNavigate"};
			com::Method<&interface_type::accHitTest,1>                accHitTest{*this->Object, "accHitTest"};
			com::Method<&interface_type::accDoDefaultAction>          accDoDefaultAction{*this->Object, "accDoDefaultAction"};
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-o Construction & Destruction o=~-~=~-~=~-~=~-~=~-~=~-~=~o
		public:
			explicit
			AccessibleAdapter(com::shared_ptr<interface_type> ptr) 
			  : Object{ThrowIfEmpty(ptr)}
			{}
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Copy & Move Semantics o-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
		public:
			satisfies(AccessibleAdapter,
				NotDefaultConstructible,
				IsCopyConstructible noexcept,
				IsMoveConstructible noexcept,
				IsAssignable noexcept,
				NotEqualityComparable,
				NotSortable
			);
			// o~-~=~-~=~-~=~-~=~-~=~-~=~o Observer Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~o
		public:
			com::shared_ptr<interface_type> 
			ptr() const {
				return this->Object;
			}
		};
	
		auto constexpr
		inline static accessibleChildren = com::function<1>(::AccessibleChildren, nameof(AccessibleChildren));
		
		auto constexpr
		inline static windowFromAccessibleObject = com::function<1>(::WindowFromAccessibleObject, nameof(WindowFromAccessibleObject));

		auto constexpr
		inline static accessibleObjectFromWindow = com::function<1 /*,adapt<1, IAccessible*>*/>(::AccessibleObjectFromWindow, nameof(AccessibleObjectFromWindow));
		
		//! @brief  Forward-only iterator navigating over the virtual children of any accessible window
		class ChildElementIterator : public boost::iterator_facade<ChildElementIterator, AccessibleWindow, boost::forward_traversal_tag> 
		{
			friend class boost::iterator_core_access;
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Types & Constants o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
		private:
			using type = ChildElementIterator;

			int32_t constexpr
			static npos = -1;
			
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Representation o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
		private:
			AccessibleAdapter                          Owner;
			int32_t mutable                            Index;
			std::vector<com::variant>                  Children;
			std::shared_ptr<AccessibleWindow> mutable  Value;
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-o Construction & Destruction o=~-~=~-~=~-~=~-~=~-~=~-~=~o
		public:
			ChildElementIterator(AccessibleAdapter owner) noexcept
			  : Owner{owner}, 
				Index{type::npos}
			{}

			ChildElementIterator(AccessibleAdapter owner, int32_t initialIdx)
			  : Owner{owner}, 
				Index{initialIdx},
				Children{(size_t)owner.accChildCount}
			{
				if (this->Children.empty())
					this->Index = type::npos;
				else {
					auto const n = accessibleChildren(owner.ptr(), initialIdx, win::DWord{Children.size()}, this->Children[0]);
					Invariant(this->Children.size() == n);
				}
			}
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Copy & Move Semantics o-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
		public:
			satisfies(ChildElementIterator,
				IsCopyable,
				IsMovable noexcept
			);
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Static Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

			// o~-~=~-~=~-~=~-~=~-~=~-~=~o Observer Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~o
		public:
			int32_t
			index() const noexcept {
				return this->Index;
			}

		private:
			bool
			equal(const type& r) const noexcept {
				return this->Owner.ptr() == r.Owner.ptr()
					&& this->Index == r.Index;
			}

			reference
			dereference() const { 
				if (this->Value)
					return *this->Value;
			
				Invariant(this->Index != type::npos);
				Invariant(this->Index < this->Children.size());

				com::variant const idx = this->Children[this->Index];
				com::SharedDispatch disp;
				if (!holds_alternative<::IDispatch>(idx))
					disp = com::SharedDispatch{this->Owner.accChild(idx), adopt};
				else
					disp = idx;

				if (disp)
					this->Value = std::make_shared<AccessibleWindow>(SharedAccessible{disp});
				else 
					this->Value = std::make_shared<AccessibleWindow>(this->Owner.ptr(), idx);

				return *this->Value;
			}
			
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-o Mutator Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~o
		private:
			void
			increment() noexcept {
				if (this->Index == type::npos)
					return;

				this->Value.reset();
				++this->Index;

				if (this->Index == this->Children.size()) {
					this->Children.clear();
					this->Index = type::npos;
				}
			}
		};
		
	public:
		//! @brief  Defines the 7 stock children present on many windows in the accessibility hierarchy
		//! @see  https://learn.microsoft.com/en-us/windows/win32/winauto/screening-out-unnecessary-objects
		enum StockElement
		{
			SysMenu,
			TitleBar,
			Menu,
			Control,  // Only this one has useful/distinct properties
			VScroll,
			HScroll,
			SizeGrip
		};

	private:
		//! @brief  Virtual collection of accessible children
		class ChildElementCollection
		{
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Types & Constants o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
		private:
			using type = ChildElementCollection;

		public:
			using iterator = ChildElementIterator;
			using const_iterator = ChildElementIterator;
			using value_type = AccessibleWindow;
			using reference = AccessibleWindow&;
			using pointer = AccessibleWindow*;
			using size_type = size_t;
			using difference_type = ptrdiff_t;
			
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Representation o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
		private:
			AccessibleWindow*  Parent;
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-o Construction & Destruction o=~-~=~-~=~-~=~-~=~-~=~-~=~o
		public:
			explicit
			ChildElementCollection(AccessibleWindow& parent) noexcept
				: Parent{&parent}
			{}
			// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Copy & Move Semantics o-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

			// o~-~=~-~=~-~=~-~=~-~=~-~=~o Observer Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~o
		public:
			const_iterator
			begin() const {
				if (this->Parent->simple())
					return this->end();

				return const_iterator{this->Parent->Object, 0};
			}

			const_iterator
			end() const {
				return const_iterator{this->Parent->Object};
			}
		
			size_t
			size() const {
				// In the case of ComboBoxes with ListItem children, calling IAccessible::accChildCount()
				//  on our parent returns a different number of children than ::AccessibleChildren() so we
				//  rely on ::AccessibleChildren() here instead
				return std::distance(this->begin(), this->end());
			}

			bool
			stock() const {
				return (*this).size() == 7 
			        && (*this)[TitleBar].role() == WindowRole::TitleBar
			        && (*this)[SizeGrip].role() == WindowRole::Grip;
			}

			AccessibleWindow
			operator[](size_t idx) const {
				ThrowIfOutOfRange(idx, 0, this->size());
#ifdef DIAGNOSING_ISSUE_WITH_LISTITEM_CHILDREN
				cdebugger << "Access[] idx=" << idx << " size=" << this->size() << std::endl;
				auto const actualChildren = std::distance(this->begin(), this->end());
				Invariant(actualChildren == this->size());
#endif

				auto p = this->begin();
				std::advance(p, idx);
				return *p;
			}
		};
		
		com::variant const 
		inline static Self{(long)CHILDID_SELF};

		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Representation o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	private:
		AccessibleAdapter             Object;
		std::optional<com::variant>   Index = nullopt;

	public:
		ChildElementCollection  Children;
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Construction & Destruction o=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		explicit
		AccessibleWindow(SharedAccessible acc) 
		  : Object{ThrowIfEmpty(acc)},
			Children{*this}
		{}

		AccessibleWindow(SharedAccessible parent, com::variant idx) 
		  : Object{ThrowIfEmpty(parent)},
			Index{(long)idx},
			Children{*this}
		{}
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Copy & Move Semantics o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		satisfies(AccessibleWindow,
			NotDefaultConstructible,
			//IsCopyable = custom,
			//IsMovable noexcept = custom,
			NotEqualityComparable
		);

		AccessibleWindow(type const& r)
		  : Object{r.Object},
		    Index{r.Index},
		    Children{*this}
		{
		}
		
		AccessibleWindow(type&& r) noexcept
		  : Object{std::move(r.Object)},
		    Index{std::move(r.Index)},
		    Children{*this}
		{
		}

		type&
		operator=(type const& r) {
			type tmp{r};
			this->swap(tmp);
			return *this;
		}
		
		type&
		operator=(type&& r) noexcept {
			r.swap(*this);
			return *this;
		}
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Static Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		std::experimental::generator<AccessibleWindow>
		static enumerateFrom(AccessibleWindow wnd) {
			co_yield wnd;

#ifdef DIAGNOSING_ISSUE_WITH_LISTITEM_CHILDREN
			scoped {
				auto const w = wnd.window();
				auto const n = wnd.name();
				auto const v = wnd.value();
				cdebugger << "Examining: " 
				          << " id=" << (long)wnd.index()
				          << " name='" << (n.c_str() ? n.c_str() : L"null") << L"'"
				          << " value='" << (v.c_str() ? v.c_str() : L"null") << L"'"
				          << " role='" << core::to_string(wnd.role()) << L"'"
				          << " simple='" << std::boolalpha << wnd.simple() << L"'"
				          << " text='" << w.text() << L"'"
				          << " class='" << to_string(w.wndcls().Name) << L"'"
				          << std::endl;
			}
#endif

			if (wnd.Children.stock())
				for (AccessibleWindow child : type::enumerateFrom(wnd.Children[Control]))
					co_yield child;
			
			else for (AccessibleWindow child : wnd.Children)
				for (AccessibleWindow descendant : type::enumerateFrom(child))
					co_yield descendant;
		}

		template <typename AnyWindow>
			requires
				requires (AnyWindow a) { 
					{ a.handle() } -> std::same_as<::HWND>;
				}
		AccessibleWindow
		static fromWindow(AnyWindow& w) {
			void* obj = accessibleObjectFromWindow(w.handle(), std::to_underlying(forms::ObjectId::Client), IID_IAccessible);
			return AccessibleWindow{
				SharedAccessible{adopt, static_cast<IAccessible*>(obj)}
			};
		}
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~o Observer Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		forms::Rect
		area() const {
			forms::Point pt;
			forms::Size sz;
			this->Object.accLocation(&pt.X, &pt.Y, &sz.Width, &sz.Height, this->index());
			return forms::Rect{pt, sz};
		}
	
		AccessibleWindow
		control() const {
			Invariant(this->Children.stock());
			return this->Children[Control];
		}
	
		com::bstring
		description() const {
			return this->Object.accDescription(this->index());
		}

		std::optional<AccessibleWindow>
		focus() const {
			if (com::variant obj{this->Object.accFocus}; obj.empty())
				return nullopt;
			else if (holds_alternative<::IDispatch>(obj))
				return AccessibleWindow{SharedAccessible(com::SharedDispatch(obj))};
			else if (obj == AccessibleWindow::Self)
				return *this;
			else
				return AccessibleWindow{this->Object.ptr(), obj};
		}
	
		com::bstring
		help() const 
		try {
			return this->Object.accHelp(this->index());
		}
		catch (std::system_error const& e) {
			if (e.code().value() == DISP_E_MEMBERNOTFOUND)
				return {};
			throw;
		}

		com::bstring
		name() const {
			return this->Object.accName(this->index());
		}
	
		std::optional<AccessibleWindow>
		next() const {
			if (com::variant obj{this->Object.accNavigate(NAVDIR_NEXT, AccessibleWindow::Self)}; obj.empty())
				return nullopt;
			else if (holds_alternative<::IDispatch>(obj))
				return AccessibleWindow{SharedAccessible(com::SharedDispatch(obj))};
			else if (obj == AccessibleWindow::Self)
				return *this;
			else
				return AccessibleWindow{this->Object.ptr(), obj};
		}

		forms::WindowRole
		role() const {
			return (forms::WindowRole)this->Object.accRole(this->index());
		}
	
		std::optional<AccessibleWindow>
		selected() const {
			if (com::variant obj{this->Object.accSelection}; obj.empty())
				return nullopt;
			else if (holds_alternative<::IDispatch>(obj))
				return AccessibleWindow{SharedAccessible{com::SharedDispatch{obj}}};
			else if (obj == AccessibleWindow::Self)
				return *this;
			else
				return AccessibleWindow{this->Object.ptr(), obj};
		}

		bool
		simple() const {
			return this->Index != nullopt;
		}

		nstd::bitset<forms::WindowState>
		state() const {
			return (forms::WindowState)this->Object.accState(this->index());
		}
		
		com::bstring
		value() const
		try {
			return this->Object.accValue(this->index());
		}
		catch (std::system_error const& e) {
			if (e.code().value() == DISP_E_MEMBERNOTFOUND)
				return {};
			throw;
		}
	
		UnmanagedWindow
		window() const {
			return UnmanagedWindow{windowFromAccessibleObject(this->Object.ptr())};
		}

	private:
		com::variant
		index() const {
			return this->Index.value_or(AccessibleWindow::Self);
		}
		
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Mutator Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		void
		swap(type& r) noexcept {
			std::swap(this->Object, r.Object);
			std::swap(this->Index, r.Index);
			std::swap(this->Children, r.Children);
		}
	};
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Non-member Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Global Functions o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=-o End of File o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o