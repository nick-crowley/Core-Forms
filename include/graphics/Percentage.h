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
	class Percentage
	{
	public:
		Percentage const
		static Min;

		Percentage const
		static Max;
		
	private:
		float constexpr
		inline static MinValue = 0.0f;

		float constexpr
		inline static MaxValue = 100.0f;

	private:
		float   Value;

	public:
		template <nstd::RealNumber T>
		explicit constexpr
		Percentage(T v) : Value{std::clamp(static_cast<float>(v), Percentage::MinValue, Percentage::MaxValue)}
		{
		}
		
		template <nstd::RealNumber T>
		explicit constexpr
		Percentage(T v, meta::unconstrained_t) : Value{static_cast<float>(v)}
		{
		}

		satisfies(Percentage,
			NotDefaultConstructible,
			IsCopyable,
			IsSortable
		);

	public:
		float
		value() const {
			return this->Value;
		}

		template <nstd::RealNumber Result> 
		implicit constexpr
		operator Result() const {
			return static_cast<Result>(this->Value);
		}

		template <nstd::RealNumber Result> 
		Result constexpr
		operator*(Result const rhs) const
		{
			return static_cast<Result>(this->Value * rhs / 100.0f);
		}
		
		template <nstd::RealNumber Result> 
		Result constexpr
		friend operator*(Result const lhs, Percentage const rhs)
		{
			return static_cast<Result>(lhs * rhs.Value / 100.0f);
		}
		
		Percentage constexpr
		operator*(Percentage const rhs) const
		{
			return Percentage(this->Value * rhs.Value / 100.0f);
		}
		
		Percentage constexpr
		operator+(Percentage const rhs) const
		{
			return Percentage(this->Value + rhs.Value);
		}
		
		bool
		operator==(Percentage const& r) const {
			return boost::math::relative_difference(this->Value,r.Value) < 0.01f;
		}

		bool
		operator!=(Percentage const& r) const {
			return boost::math::relative_difference(this->Value,r.Value) >= 0.01f;
		}

	public:
		Percentage constexpr&
		operator++()
		{
			++this->Value;
			return *this;
		}
		
		template <nstd::RealNumber Operand>
		Percentage constexpr&
		operator+=(Operand rhs)
		{
			this->Value += rhs;
			return *this;
		}

		Percentage constexpr&
		operator--()
		{
			--this->Value;
			return *this;
		}
		
		template <nstd::RealNumber Operand>
		Percentage constexpr&
		operator-=(Operand rhs)
		{
			this->Value -= rhs;
			return *this;
		}
	};

	Percentage const
	inline Percentage::Min{Percentage::MinValue};

	Percentage const
	inline Percentage::Max{Percentage::MaxValue};
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Non-member Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Global Functions o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::forms::literals
{
	Percentage consteval
	operator""_px(unsigned long long n) {
		return Percentage{n};
	}

	Percentage consteval
	operator""_px(long double n) {
		return Percentage{n};
	}
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=-o End of File o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o