#include "jhTexture.h"
#include "jhApplication.h"
#include "jhResources.h"

// 해당 전역변수가 존재함을 알리는 키워드 extern
extern jh::Application application;

namespace jh::graphcis {

	Texture* Texture::Create(const std::wstring& name,UINT width, UINT height) {
		Texture* image = Resources::Find<Texture>(name);
	
		if (image) 
			return image;

		image = new Texture();
		image->SetName(name);
		image->SetWidth(width);
		image->SetHeight(height);

		HDC hdc = application.GetHdc();
		HWND hwnd = application.GetHwnd();

		// 윈도우 해상도에 맞는 백버퍼(도화지) 생성
		image->mBitmap = CreateCompatibleBitmap(hdc, width, height);

		// 백버퍼를 가르킬 DC 생성
		image->mHdc = CreateCompatibleDC(hdc);

		HBITMAP oldBitmap = (HBITMAP)SelectObject(image->mHdc,image->mBitmap);
		DeleteObject(oldBitmap);

		Resources::Insert(name,image);

		return image;
	}

	Texture::Texture() 
		// 부모 도 초기화 해야지 에러 안남
		:Resource(enums::eResourceType::Textrue)
		,mbAlpha(false)
	{

	}

	Texture::~Texture()
	{
	}

	bool Texture::Load(const std::wstring& path)
	{

		std::wstring ext 
			= path.substr(path.find_last_of(L".") + 1);

		// bmp 일때
		if (ext == L"bmp")
		{
			mType = eTextureType::Bmp;
			mBitmap = (HBITMAP)LoadImageW(
				nullptr, path.c_str(), 
				IMAGE_BITMAP,
				0, 0, LR_LOADFROMFILE | LR_CREATEDIBSECTION);

			if (mBitmap == nullptr) {
				return false;
			}

			BITMAP info = {};
			GetObject(mBitmap, sizeof(BITMAP), &info);

			mWidth = info.bmWidth;
			mHeight = info.bmHeight;

			if (info.bmBitsPixel == 32)
				mbAlpha = true;
			else if (info.bmBitsPixel == 24)
				mbAlpha = false;
			
			HDC mainDC = application.GetHdc();
			// DC 새로 하나 생성
			mHdc = CreateCompatibleDC(mainDC);

			HBITMAP oldBitmap = (HBITMAP)SelectObject(mHdc, mBitmap);

			DeleteObject(oldBitmap);

		}
		// png 일때
		else if (ext == L"png") {
			mType = eTextureType::Png;
			mImage = Gdiplus::Image::FromFile(path.c_str());
			if (mImage == nullptr) {
				return false;
			}
			mWidth = mImage->GetWidth();
			mHeight = mImage->GetHeight();

		}

		return true;
	}

}

