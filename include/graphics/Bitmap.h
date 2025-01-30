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
#include "graphics/Colours.h"
#include "graphics/Rectangle.h"
#include "filesystem/MemoryStream.h"
#include "filesystem/BinaryReader.h"
#include "filesystem/BinaryWriter.h"
#include "filesystem/FileStream.h"
#include "system/SharedHandle.h"
#include "win/Module.h"
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Name Imports o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Forward Declarations o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Macro Definitions o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Constants & Enumerations o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Class Declarations o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o
namespace core::forms
{
	class Bitmap
	{
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Types & Constants o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o

		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Representation o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	private:
		SharedBitmap  Handle;
		Size          Dimensions;
		ColourDepth   Depth;
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Construction & Destruction o=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		explicit
		Bitmap(SharedBitmap bmp, Size dimensions, ColourDepth depth) 
		  : Handle{std::move(ThrowIfEmpty(bmp))},
			Dimensions{dimensions},
			Depth{depth}
		{
		}
		
		explicit
		Bitmap(SharedBitmap bmp)
		  : Handle{std::move(ThrowIfEmpty(bmp))},
			Depth{ColourDepth::bpp1}
		{
			if (::BITMAP info{}; !::GetObjectW(*this->Handle, sizeof(info), &info))
				win::LastError{}.throwAlways("GetObject() failed");
			else {
				this->Dimensions = {info.bmWidth,info.bmHeight};
				this->Depth = static_cast<ColourDepth>(info.bmBitsPixel);
			}
		}
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o Copy & Move Semantics o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		satisfies(Bitmap,
			NotDefaultConstructible,
			IsCopyable noexcept,
			IsMovable noexcept,
			IsEqualityComparable,
			NotSortable
		);
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=o Static Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		Bitmap
		static create(::HDC compatible, Size dimensions) {
			return Bitmap{
				SharedBitmap{::CreateCompatibleBitmap(compatible, dimensions.Width, dimensions.Height)}
			};
		}
		
		Bitmap
		static createOverlay(::HDC required, Bitmap source, Colour solid) {
			//NB: source mustn't be selected into required

			//! @hack  ::GetDIBBits() is returning 8-bytes more than expected. Colour table is not expected
			struct BITMAPINFO_Padded : BITMAPINFO {
				std::byte dummy[8];
			};
			
			auto const dimensions = source.size();
			size_t const numPixels = dimensions.Width * dimensions.Height;
			size_t const pixelSize = sizeof(::RGBQUAD);
			BITMAPINFO_Padded info{sizeof(info.bmiHeader)};
			if (!::GetDIBits(required, *source.handle(), 0, dimensions.Height, nullptr, &info, DIB_RGB_COLORS))
				win::LastError{}.throwAlways("GetDIBits(nullptr) failed");
			ThrowIf(source, info.bmiHeader.biBitCount != 32);
			
			// Extract pixel data
			auto& imageHeader = info.bmiHeader;
			std::vector<std::byte> inputPixels{numPixels * pixelSize};
			if (!::GetDIBits(required, *source.handle(), 0, dimensions.Height, inputPixels.data(), &info, DIB_RGB_COLORS))
				win::LastError{}.throwAlways("GetDIBits() failed");

			// ::CreateBitmap() expects a bottom-up DIB
			std::vector<std::byte>   outputPixels{numPixels * pixelSize};
			filesystem::MemoryStream outputStream{std::span{outputPixels}};
			filesystem::BinaryWriter output{outputStream};
			
			// Seek to the first/last line
			bool const bottomUpDib = imageHeader.biHeight > 0;
			std::ptrdiff_t const lineLength = imageHeader.biWidth * pixelSize;
			filesystem::MemoryStream inputStream{std::span{inputPixels}};
			filesystem::BinaryReader input{inputStream};
			if (bottomUpDib)
				inputStream.seek(filesystem::Origin::Current, std::abs(imageHeader.biHeight) * lineLength);

			for (size_t idxLine = 0; idxLine < std::abs(imageHeader.biHeight); ++idxLine) {
				if (bottomUpDib)
					inputStream.seek(filesystem::Origin::Current, -lineLength);

				// Change colour of every pixel with non-zero alpha
				for (size_t x = 0; x < imageHeader.biWidth; ++x) {
					auto quad = input.read<::RGBQUAD>();
					if (quad.rgbReserved) {
						quad.rgbRed = forms::getRed(solid) * quad.rgbReserved / 0xff;
						quad.rgbBlue = forms::getBlue(solid) * quad.rgbReserved / 0xff;
						quad.rgbGreen = forms::getGreen(solid) * quad.rgbReserved / 0xff;
					}
					output.write(quad);
				}

				if (bottomUpDib)
					inputStream.seek(filesystem::Origin::Current, -lineLength);
			}

			// Create device-dependent bitmap
			if (SharedBitmap newBitmap{::CreateBitmap(dimensions.Width, dimensions.Height, 1, std::to_underlying(ColourDepth::bpp32), outputPixels.data())}; !newBitmap)
				win::LastError{}.throwAlways("CreateBitmap() failed");
			else
				return Bitmap{newBitmap, dimensions, ColourDepth::bpp32};
		}
		
		Bitmap
		static load(std::wstring_view path) 
		{
			ThrowIfEmpty(path);
			return Bitmap::load(filesystem::FileStream::readAllBytes(path));
		}
		
		Bitmap
		static load(win::Module source, win::ResourceId name, Size dimensions, ColourDepth depth) 
		{
			if (auto const bitmap = (::HBITMAP)::LoadImageW(source.handle(), name, 
														    IMAGE_BITMAP, 
														    dimensions.Width, dimensions.Height, 
														    NULL); !bitmap)
				win::LastError{}.throwAlways("LoadImage({}) failed", to_string(name));
			else 
				return Bitmap{SharedBitmap{bitmap}, dimensions, depth};
		}

		Bitmap
		static load(std::span<std::byte const> bytes) {
			::WORD constexpr  static MagicNumber = MAKEWORD('B','M');

			// Read file header
			filesystem::MemoryStream inputStream{bytes};
			filesystem::BinaryReader input{inputStream};
			::BITMAPFILEHEADER const fileHeader = input.read<::BITMAPFILEHEADER>();
			ThrowIfNot(bytes, fileHeader.bfType == MagicNumber);
			ThrowIfNot(bytes, fileHeader.bfSize == bytes.size());

			// Read uncompressed 24/32-bit image header
			::BITMAPINFOHEADER const imageHeader = input.read<::BITMAPINFOHEADER>();
			ThrowIf(bytes, imageHeader.biBitCount < 24);
			ThrowIfNot(bytes, imageHeader.biCompression == BI_BITFIELDS || imageHeader.biCompression == BI_RGB);
			ThrowIfNot(bytes, imageHeader.biSize == sizeof(::BITMAPINFOHEADER)
			               || imageHeader.biSize == sizeof(::BITMAPV4HEADER)
			               || imageHeader.biSize == sizeof(::BITMAPV5HEADER));
			
			// Setup a memory stream for manipulating the pixel-data
			size_t const pixelDataLength = fileHeader.bfSize - fileHeader.bfOffBits;
			size_t const pixelSize = imageHeader.biBitCount / 8;
			size_t const numPixels = pixelDataLength / pixelSize;
			std::vector<std::byte> pixelData{pixelDataLength};
			filesystem::MemoryStream outputStream{std::span{pixelData}};
			filesystem::BinaryWriter output{outputStream};
			
			// Seek to the first/last line
			inputStream.seek(filesystem::Origin::Begin, fileHeader.bfOffBits);
			bool const bottomUpDib = imageHeader.biHeight > 0;
			std::ptrdiff_t const lineLength = imageHeader.biWidth * pixelSize;
			if (bottomUpDib)
				inputStream.seek(filesystem::Origin::Current, std::abs(imageHeader.biHeight) * lineLength);

			for (size_t idxLine = 0; idxLine < std::abs(imageHeader.biHeight); ++idxLine) {
				if (bottomUpDib)
					inputStream.seek(filesystem::Origin::Current, -lineLength);

				// [32-bit] Pre-multiply alpha
				if (imageHeader.biBitCount == 32) 
					for (size_t x = 0; x < imageHeader.biWidth; ++x) {
						auto rgb = input.read<::RGBQUAD>();
						rgb.rgbRed = rgb.rgbRed*rgb.rgbReserved / 0xff;
						rgb.rgbBlue = rgb.rgbBlue*rgb.rgbReserved / 0xff;
						rgb.rgbGreen = rgb.rgbGreen*rgb.rgbReserved / 0xff;
						output.write(rgb);
					}
				// [24-bit] Just copy the pixel data
				else for (size_t x = 0; x < imageHeader.biWidth; ++x)
					output.write<::RGBTRIPLE>(input.read<::RGBTRIPLE>(numPixels));

				if (bottomUpDib)
					inputStream.seek(filesystem::Origin::Current, -lineLength);
			}

			// Create device-dependent bitmap
			auto const depth = static_cast<ColourDepth>(imageHeader.biBitCount);
			Size const dimensions{std::abs(imageHeader.biWidth), std::abs(imageHeader.biHeight)};
			if (SharedBitmap handle{::CreateBitmap(dimensions.Width, dimensions.Height, 1, std::to_underlying(depth), pixelData.data())}; !handle)
				win::LastError{}.throwAlways("CreateBitmap() failed");
			else
				return Bitmap{handle, dimensions, depth};
		}
		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~o Observer Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	public:
		Rect
		area() const
		{
			return Rect{this->Dimensions};
		}

		ColourDepth
		depth() const
		{
			return this->Depth;
		}

		SharedBitmap
		handle() const
		{
			return this->Handle;
		}
	
		Size
		size() const
		{
			return this->Dimensions;
		}

		// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Mutator Methods & Operators o~-~=~-~=~-~=~-~=~-~=~-~=~-~o
	};
}
// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-o Non-member Methods o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~o Global Functions o~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o

// o~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=-o End of File o-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~-~=~o