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
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Name Imports o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Forward Declarations o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::forms
{
	class EarlyBoundControlCollection;
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Macro Definitions o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Constants & Enumerations o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Class Declarations o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::forms::detail
{
	template <typename T>
	concept ControlOrCollectionPointer = nstd::ObjectPointer<T>
	                                  && nstd::ConvertibleToAnyOf<T, forms::Control const*, EarlyBoundControlCollection const*>;

	template <typename T>
	concept PointerHasAllControls = nstd::ObjectPointer<T>
	                             && meta::HasAllControls<std::remove_const_t<std::remove_pointer_t<T>>>;

	template <typename T>
	concept CompatiblePointer = nstd::ObjectPointer<T> && (ControlOrCollectionPointer<T> || PointerHasAllControls<T>);
}

namespace core::forms
{
	//! @brief	Storage for controls which may not yet be initialized (eg. fields of _derived_ classes)
	//! 
	//! @remarks Fields are passed to their base class prior to their constructors being executed so
	//!  they cannot be used immediately (but their addresses can be stored safely)
	class EarlyBoundControlCollection
	{
		// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Types & Constants o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
	private:
		using type = EarlyBoundControlCollection;

		using ControlAddressCollection = std::vector<Control*>;

		struct impl
		{
			auto constexpr
			static flatten(Control const* c) {
				return views::single(const_cast<Control*>(c));
			}
			
			auto constexpr
			static flatten(EarlyBoundControlCollection const* c) {
				return views::all(*c);
			}
					
			template <meta::HasAllControls Collection>
			auto constexpr
			static flatten(Collection const* c) {
				return views::all(const_cast<Collection*>(c)->allControls());
			}
		};

	public:
		using const_iterator = ControlAddressCollection::const_iterator;
		using iterator = ControlAddressCollection::iterator;
		using value_type = ControlAddressCollection::value_type;
		using reference = ControlAddressCollection::reference;
		using const_reference = ControlAddressCollection::const_reference;
		using size_type = ControlAddressCollection::size_type;
		// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Representation o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
	private:
		ControlAddressCollection  Controls;
		// o~-~=~-~=~-~=~-~=~-~=~-~=~-o Construction & Destruction o=~-~=~-~=~-~=~-~=~-~=~-~=~o
	public:
		template <detail::CompatiblePointer... Pointer>
			requires nstd::AtLeastOneType<Pointer...>
		implicit constexpr
		EarlyBoundControlCollection(Pointer... controlsOrContainers)
			: Controls(std::from_range, type::flatten(std::forward<Pointer>(controlsOrContainers)...))
		{}
		// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Copy & Move Semantics o-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
	public:
		satisfies(EarlyBoundControlCollection,
			constexpr IsSemiRegular
		);
		// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Static Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
	protected:
		template <detail::CompatiblePointer... Pointer>
			requires nstd::AtLeastOneType<Pointer...>
		std::vector<Control*> constexpr
		static flatten(Pointer... controlsOrContainers)
		{
			std::vector<Control*> controls;
			(controls.append_range(impl::flatten(controlsOrContainers)), ...);
#ifdef VerifyEarlyBoundCollectionAtRuntime
			Invariant(ranges::none_of(controls, nstd::equal_to_v<nullptr>));
#endif
			return controls;
		}
		// o~-~=~-~=~-~=~-~=~-~=~-~=~o Observer Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~o
	public:
		const_iterator constexpr
		begin() const noexcept {
			return this->Controls.begin(); 
		}

		const_iterator constexpr
		end() const noexcept {
			return this->Controls.end(); 
		}

		size_type constexpr
		size() const noexcept {
			return this->Controls.size();  
		}

		ControlDictionary
		to_dictionary() const {
			return ControlDictionary{this->Controls};
		}
		// o~-~=~-~=~-~=~-~=~-~=~-~=~-o Mutator Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~o
	};

}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Non-member Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Global Functions o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=-~o Test Code o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::forms::testing
{
	struct EarlyBoundControlCollectionSpy : EarlyBoundControlCollection
	{
		nstd::return_t<Control*> constexpr
		static one = nullptr,
		       two = nullptr,
		       three = nullptr,
		       four = nullptr;

#ifndef VerifyEarlyBoundCollectionAtRuntime
		//! @test  Verify @c Dialog::EarlyBoundControlCollection::flatten() flattens individual elements into correctly sized array
		static_assert(EarlyBoundControlCollection::flatten(one) == std::vector{one});
		static_assert(EarlyBoundControlCollection::flatten(one, two) == std::vector{one, two});
		static_assert(EarlyBoundControlCollection::flatten(one, two, three) == std::vector{one, two, three});
		
		//! @test  Verify @c Dialog::EarlyBoundControlCollection can be default-constructed
		static_assert(EarlyBoundControlCollection{}.size() == 0);

		//! @test  Verify @c Dialog::EarlyBoundControlCollection doesn't confuse a single-item range for a standard constructor
		static_assert(EarlyBoundControlCollection{one}.size() == 1);  // NB: not sure how this tests that
		
		//! @test  Verify @c Dialog::EarlyBoundControlCollection::size() returns number of controls provided at construction
		static_assert(EarlyBoundControlCollection{one}.size() == 1);
		static_assert(EarlyBoundControlCollection{one, two}.size() == 2);
		static_assert(EarlyBoundControlCollection{one, two, three}.size() == 3);
		
		//! @test  Verify @c Dialog::EarlyBoundControlCollection::begin() returns first control provided at construction
		static_assert(*EarlyBoundControlCollection{one, two}.begin() == one);
		
		//! @test  Verify @c Dialog::EarlyBoundControlCollection::begin()++ returns second control provided at construction
		static_assert(*std::next(EarlyBoundControlCollection{one, two}.begin()) == two);

		//! @test  Verify @c Dialog::EarlyBoundControlCollection move-constructor transfers all elements
		static_assert(EarlyBoundControlCollection{
			EarlyBoundControlCollection{one, two}
		}.size() == 2);

		//! @test  Verify @c Dialog::EarlyBoundControlCollection copy-constructor copies all elements
		static_assert(EarlyBoundControlCollection{
			(EarlyBoundControlCollection const&)EarlyBoundControlCollection{one, two}
		}.size() == 2);
#endif

#if C2131_ExpressionDidNotEvaluateToAConstant
		EarlyBoundControlCollection constexpr
		static containerOfOne{one}, containerOfTwo{one, two}, containerOfThree{one, two, three};

		//! @test  Verify @c Dialog::EarlyBoundControlCollection::count() measures a collection of 1 element correctly
		static_assert(EarlyBoundControlCollection::count(&containerOfOne) == 1);

		EarlyBoundControlCollection constexpr
		static containerOfTwo{one, two};

		//! @test  Verify @c Dialog::EarlyBoundControlCollection::count() measures a collection of more than 1 element correctly
		static_assert(EarlyBoundControlCollection::count(&containerOfTwo) == 2);
		
		//! @test  Verify @c Dialog::EarlyBoundControlCollection::count() measures the sum of individual items and collections correctly
		static_assert(EarlyBoundControlCollection::count(one, &containerOfTwo) == 3);
		static_assert(EarlyBoundControlCollection::count(&containerOfTwo, one) == 3);
		
		EarlyBoundControlCollection constexpr
		static containerOfThree{one, two, three};

		//! @test  Verify @c Dialog::EarlyBoundControlCollection can be constructed from a collection and individual items correctly
		static_assert(EarlyBoundControlCollection(&containerOfTwo, three).size() == 3);
		static_assert(EarlyBoundControlCollection(one, &containerOfTwo).size() == 3);

		//! @test  Verify @c Dialog::EarlyBoundControlCollection can be constructed from two collections correctly
		static_assert(EarlyBoundControlCollection(&containerOfOne, &containerOfTwo, four).size() == 4);
#endif
		
#if C2131_ExpressionDidNotEvaluateToAConstant
		//! @test  Verify @c Dialog::EarlyBoundControlCollection::count() measures a collection of 1 element correctly
		struct CompatibleCollectionOfOne
		{
			Control* Fake1 {};

			Dialog::EarlyBoundControlCollection constexpr
			allControls() {
				return EarlyBoundControlCollection{this->Fake1};
			}
		};
		static_assert(meta::HasAllControls<CompatibleCollectionOfOne>);
	
		CompatibleCollectionOfOne constexpr
		static containerOfOne;
		
		static_assert(EarlyBoundControlCollection::count(&containerOfOne) == 1);
			
		//! @test  Verify @c Dialog::EarlyBoundControlCollection::count() measures a collection of more than 1 element correctly
		struct CompatibleCollectionOfTwo
		{
			Control* Fake1 {};
			Control* Fake2 {};

			Dialog::EarlyBoundControlCollection constexpr
			allControls() {
				return EarlyBoundControlCollection{this->Fake1, this->Fake2};
			}
		};
		CompatibleCollectionOfTwo constexpr
		static containerOfTwo;
		
		static_assert(meta::HasAllControls<CompatibleCollectionOfTwo>);
		static_assert(EarlyBoundControlCollection::count(&containerOfTwo) == 2);
#endif
	};
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=-o End of File o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o