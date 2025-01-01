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
#include "graphics/Colours.h"
#include "graphics/Font.h"
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Name Imports o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Forward Declarations o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Macro Definitions o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Constants & Enumerations o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Class Declarations o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::forms
{
	namespace detail {
		template <typename T, typename... U>
		concept NotConvertibleTo = (!std::constructible_from<U, T> && ...);
	}

	//! @brief	Display element of each owner-draw item
	class RichText 
	{
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Types & Constants o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	private:
		using type = RichText;
		// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Representation o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
	public:
		std::wstring               Text;
		std::optional<AnyColour>   Colour;
		std::optional<forms::Font> Font;
		// o~-~=~-~=~-~=~-~=~-~=~-~=~-o Construction & Destruction o=~-~=~-~=~-~=~-~=~-~=~-~=~o
	public:
		template <detail::NotConvertibleTo<forms::Font,AnyColour>... Params>
		RichText(std::string_view text, CodePage encoding, Params&&... args)
		  : Text{type::format(text, encoding, std::forward<Params>(args)...)}
		{}
		
		template <detail::NotConvertibleTo<forms::Font>... Params>
		RichText(std::string_view text, CodePage encoding, std::optional<AnyColour> colour, Params&&... args)
		  : Text{type::format(text, encoding, std::forward<Params>(args)...)},
		    Colour{colour}
		{}
		
		template <nstd::Anything... Params>
		RichText(std::string_view           text, 
		         CodePage                   encoding,
		         std::optional<AnyColour>   colour,
		         std::optional<forms::Font> font,
		         Params&&...                args) 
		  : Text{type::format(text, encoding, std::forward<Params>(args)...)},
		    Colour{colour},
		    Font{font}
		{}

		template <detail::NotConvertibleTo<forms::Font,AnyColour>... Params>
		implicit
		RichText(std::wstring_view text, Params&&... args)
		  : Text{type::format(text, std::forward<Params>(args)...)}
		{}
		
		template <detail::NotConvertibleTo<forms::Font>... Params>
		RichText(std::wstring_view text, std::optional<AnyColour> colour, Params&&... args)
		  : Text{type::format(text, std::forward<Params>(args)...)},
		    Colour{colour}
		{}
		
		template <nstd::Anything... Params>
		RichText(std::wstring_view          text,
		         std::optional<AnyColour>   colour,
		         std::optional<forms::Font> font,
		         Params&&...                args) 
		  : Text{type::format(text, std::forward<Params>(args)...)},
		    Colour{colour},
		    Font{font}
		{}
		// o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Copy & Move Semantics o-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
		satisfies(RichText,
			IsSemiRegular,
			NotEqualityComparable,
			NotSortable
		);
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Static Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	private:
		std::wstring
		static format(std::string_view text, CodePage encoding) {
			return toUnicode(text, encoding);
		}

		template <nstd::Anything... Params>
			requires nstd::AtLeastOneType<Params...>
		std::wstring
		static format(std::string_view text, CodePage encoding, Params&&... args) {
			return toUnicode(std::vformat(text, std::make_format_args(args...)), encoding);
		}

		std::wstring
		static format(std::wstring_view text) {
			return std::wstring{text};
		}

		std::wstring
		static format(std::wstring_view text, nstd::AtLeastOneType auto&&... args) {
			return std::vformat(text, std::make_wformat_args(args...));
		}
	};
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Non-member Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Global Functions o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=-~o Test Code o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::forms::testing 
{
	//! @test  Verify @c forms::RichText constructor #1 doesn't cause ambiguous overload error after adding varg support
	static_assert(std::constructible_from<RichText, std::wstring_view>);
	
	//! @test  Verify @c forms::RichText constructor #2 doesn't cause ambiguous overload error after adding varg support
	static_assert(std::constructible_from<RichText, std::wstring_view, AnyColour>);
	
	//! @test  Verify @c forms::RichText constructor #3 doesn't cause ambiguous overload error after adding varg support
	static_assert(std::constructible_from<RichText, std::wstring_view, AnyColour, Font>);
	
	//! @test  Verify @c forms::RichText constructor #4 doesn't cause ambiguous overload error after adding varg support
	static_assert(std::constructible_from<RichText, std::string_view, CodePage>);
	
	//! @test  Verify @c forms::RichText constructor #5 doesn't cause ambiguous overload error after adding varg support
	static_assert(std::constructible_from<RichText, std::string_view, CodePage, AnyColour>);
	
	//! @test  Verify @c forms::RichText constructor #6 doesn't cause ambiguous overload error after adding varg support
	static_assert(std::constructible_from<RichText, std::string_view, CodePage, AnyColour, Font>);
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=-o End of File o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o