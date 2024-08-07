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

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Macro Definitions o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Constants & Enumerations o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Class Declarations o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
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

		template <typename... Elements>
		bool constexpr
		static ControlOrCollectionPointers = (... && (std::is_pointer_v<Elements> 
			    && (nstd::ConvertibleToAnyOf<Elements, forms::Control const*, EarlyBoundControlCollection const*>)  
			        || meta::HasAllControls<std::remove_const_t<std::remove_pointer_t<Elements>>>));

		struct flatten_impl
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
		template <nstd::InputRangeConvertibleTo<Control*> ControlPointerInputRange>
		explicit constexpr
		EarlyBoundControlCollection(ControlPointerInputRange* controls)
			: Controls(std::from_range, *controls)
		{}
			
		explicit constexpr
		EarlyBoundControlCollection(Control* c)
			: Controls(std::from_range, views::single(c))
		{}

		template <typename... Elements>
			requires (sizeof...(Elements) >= 2) && type::ControlOrCollectionPointers<Elements...>
		explicit constexpr
		EarlyBoundControlCollection(Elements... controlsOrContainers)
			: Controls(std::from_range, type::flatten(std::forward<Elements>(controlsOrContainers)...))
		{}
		// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Copy & Move Semantics o-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
	public:
		satisfies(EarlyBoundControlCollection,
			constexpr IsSemiRegular
		);
		// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Static Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
	protected:
		template <typename... Elements>
			requires nstd::AtLeastOneType<Elements...> && ControlOrCollectionPointers<Elements...>
		std::vector<Control*> constexpr
		static flatten(Elements... controlsOrContainers)
		{
			std::vector<Control*> controls;
			(controls.append_range(type::flatten_impl::flatten(controlsOrContainers)) , ...);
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

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=-o End of File o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o