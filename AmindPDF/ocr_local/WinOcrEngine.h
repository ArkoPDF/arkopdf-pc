#pragma once

#include <cstdint>
#include <string>
#include <vector>





namespace ocr {

struct OcrWord
{
	std::wstring text;
	float x = 0.f, y = 0.f, w = 0.f, h = 0.f;   
};

struct OcrLine
{
	std::wstring text;
	float x = 0.f, y = 0.f, w = 0.f, h = 0.f;   
	
	float confidence = 0.f;
	std::vector<OcrWord> words;
};

struct OcrPageResult
{
	std::vector<OcrLine> lines;
};

struct OcrLanguage
{
	std::wstring tag;        
	std::wstring display;    
	std::wstring native;     
};

struct OcrEngineInfo
{
	bool supported = false;
	int maxImageDimension = 0;
	std::vector<OcrLanguage> languages;
};



OcrEngineInfo Probe();




bool IsLanguageAvailable(const std::wstring& tag);



std::wstring DescribeLanguage(const std::wstring& tag);

class Engine
{
public:
	Engine();
	~Engine();
	Engine(const Engine&) = delete;
	Engine& operator=(const Engine&) = delete;

	
	bool Create(const std::wstring& tag, std::wstring& err);
	bool IsValid() const;
	std::wstring LanguageTag() const;

	
	bool Recognize(const uint8_t* pixels, int width, int height, int pitch,
	               OcrPageResult& out, std::wstring& err);

private:
	struct Impl;
	Impl* m_impl = nullptr;
};

} 
