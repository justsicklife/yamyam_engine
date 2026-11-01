#pragma once
#include "CommonInclude.h"
#include "jhGameObject.h"

namespace jh {
	class Application {
	public:
		Application();
		~Application();

		void Initialize(HWND hwnd,UINT widht,UINT height);
		void Run();

		void Update();

		void LateUpdate();

		void Render();
		

		// 게임이 종료되면 다없앰
		void Release();

		// 게임 중간에 없어지는것들 관리
		void Destory();

		HWND GetHwnd() {
			return mHwnd;
		}

		HDC GetHdc() {
			return mHdc;
		}

		UINT GetWidth() {
			return mWidth;
		}

		UINT GetHeight() {
			return mHeight;
		}

	private:
		void clearRenderTarget();
		void copyRenderTarget(HDC source, HDC dest);
		void adjustWindowRect(HWND hwnd, UINT width, UINT height);
		void createBuffer(UINT width, UINT height);
		void initializeEtc();
		
	private :
		HWND mHwnd;
		HDC mHdc;

		HDC mBackHdc;
		HBITMAP mBackBitmap;

		UINT mWidth;
		UINT mHeight;
	};
}