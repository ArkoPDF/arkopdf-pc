


#include "WinOcrEngine.h"

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Globalization.h>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Media.Ocr.h>
#include <winrt/Windows.Storage.Streams.h>

#include <algorithm>
#include <vector>

namespace ocr {

namespace {

void EnsureApartment()
{
	
	
	try {
		winrt::init_apartment(winrt::apartment_type::multi_threaded);
	} catch (winrt::hresult_error const&) {
	} catch (...) {
	}
}

std::wstring HrMessage(winrt::hresult_error const& e)
{
	wchar_t buf[64] = {};
	swprintf_s(buf, L"0x%08X ", (unsigned)e.code().value);
	return std::wstring(buf) + e.message().c_str();
}

} 

struct Engine::Impl
{
	winrt::Windows::Media::Ocr::OcrEngine engine{ nullptr };
	std::wstring tag;
};

OcrEngineInfo Probe()
{
	OcrEngineInfo info;
	EnsureApartment();
	try {
		using winrt::Windows::Media::Ocr::OcrEngine;
		info.maxImageDimension = OcrEngine::MaxImageDimension();
		auto langs = OcrEngine::AvailableRecognizerLanguages();
		for (uint32_t i = 0; i < langs.Size(); ++i) {
			auto l = langs.GetAt(i);
			OcrLanguage ol;
			ol.tag = l.LanguageTag().c_str();
			ol.display = l.DisplayName().c_str();
			ol.native = l.NativeName().c_str();
			info.languages.push_back(ol);
		}
		info.supported = !info.languages.empty();
	} catch (...) {
		info.supported = false;
	}
	return info;
}

bool IsLanguageAvailable(const std::wstring& tag)
{
	if (tag.empty())
		return false;
	EnsureApartment();
	try {
		using winrt::Windows::Globalization::Language;
		using winrt::Windows::Media::Ocr::OcrEngine;
		auto engine = OcrEngine::TryCreateFromLanguage(Language(tag.c_str()));
		return engine != nullptr;
	} catch (...) {
		return false;
	}
}

std::wstring DescribeLanguage(const std::wstring& tag)
{
	if (tag.empty())
		return std::wstring();
	EnsureApartment();
	try {
		winrt::Windows::Globalization::Language lang(tag.c_str());
		return lang.DisplayName().c_str();
	} catch (...) {
		return std::wstring();
	}
}

Engine::Engine() : m_impl(new Impl())
{
}

Engine::~Engine()
{
	delete m_impl;
}

bool Engine::Create(const std::wstring& tag, std::wstring& err)
{
	EnsureApartment();
	try {
		using winrt::Windows::Media::Ocr::OcrEngine;
		if (tag.empty()) {
			m_impl->engine = OcrEngine::TryCreateFromUserProfileLanguages();
		} else {
			winrt::Windows::Globalization::Language lang(tag.c_str());
			m_impl->engine = OcrEngine::TryCreateFromLanguage(lang);
		}
		if (!m_impl->engine) {
			err = L"no OCR engine for '";
			err += tag.empty() ? L"(user profile)" : tag.c_str();
			err += L"'";
			return false;
		}
		m_impl->tag = m_impl->engine.RecognizerLanguage().LanguageTag().c_str();
		return true;
	} catch (winrt::hresult_error const& e) {
		err = L"OCR engine init failed: " + HrMessage(e);
		return false;
	} catch (...) {
		err = L"OCR engine init failed";
		return false;
	}
}

bool Engine::IsValid() const
{
	return m_impl && m_impl->engine;
}

std::wstring Engine::LanguageTag() const
{
	return m_impl ? m_impl->tag : std::wstring();
}

bool Engine::Recognize(const uint8_t* pixels, int width, int height, int pitch,
                       OcrPageResult& out, std::wstring& err)
{
	out.lines.clear();
	if (!pixels || width <= 0 || height <= 0 || pitch < width * 4) {
		err = L"invalid bitmap";
		return false;
	}
	if (!IsValid()) {
		err = L"engine not created";
		return false;
	}

	try {
		using winrt::Windows::Graphics::Imaging::BitmapAlphaMode;
		using winrt::Windows::Graphics::Imaging::BitmapPixelFormat;
		using winrt::Windows::Graphics::Imaging::SoftwareBitmap;
		using winrt::Windows::Storage::Streams::Buffer;

		const uint32_t rowBytes = (uint32_t)width * 4;
		const uint32_t total = rowBytes * (uint32_t)height;
		Buffer buffer(total);
		buffer.Length(total);
		uint8_t* dst = buffer.data();
		for (int y = 0; y < height; ++y)
			memcpy(dst + (size_t)y * rowBytes, pixels + (size_t)y * pitch, rowBytes);

		auto bmp = SoftwareBitmap::CreateCopyFromBuffer(
			buffer, BitmapPixelFormat::Bgra8, width, height, BitmapAlphaMode::Ignore);

		auto result = m_impl->engine.RecognizeAsync(bmp).get();
		auto lines = result.Lines();
		for (uint32_t i = 0; i < lines.Size(); ++i) {
			auto line = lines.GetAt(i);
			OcrLine ol;
			ol.text = line.Text().c_str();

			float l = 1e9f, t = 1e9f, r = -1e9f, b = -1e9f;
			auto words = line.Words();
			for (uint32_t j = 0; j < words.Size(); ++j) {
				auto word = words.GetAt(j);
				auto box = word.BoundingRect();
				OcrWord ow;
				ow.text = word.Text().c_str();
				ow.x = box.X;
				ow.y = box.Y;
				ow.w = box.Width;
				ow.h = box.Height;
				ol.words.push_back(ow);

				l = std::min(l, ow.x);
				t = std::min(t, ow.y);
				r = std::max(r, ow.x + ow.w);
				b = std::max(b, ow.y + ow.h);
			}
			if (r < l) {
				l = t = r = b = 0.f;
			}
			ol.x = l;
			ol.y = t;
			ol.w = r - l;
			ol.h = b - t;
			out.lines.push_back(ol);
		}
		return true;
	} catch (winrt::hresult_error const& e) {
		err = L"OCR failed: " + HrMessage(e);
		return false;
	} catch (...) {
		err = L"OCR failed";
		return false;
	}
}

} 
