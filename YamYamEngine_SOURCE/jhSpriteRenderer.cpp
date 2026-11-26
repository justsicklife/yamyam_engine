#include "jhSpriteRenderer.h"
#include "jhTransform.h"
#include "jhGameObject.h"
#include "jhTexture.h"
#include "jhRenderer.h"
#include "jhCamera.h"

namespace jh {

	SpriteRenderer::SpriteRenderer() 
		: 
		Component(enums::eComponentType::SpriteRenderer),
		mSize(Vector2::One),
		mTexture(nullptr)
	{
	}
	SpriteRenderer::~SpriteRenderer()
	{
	}
	void SpriteRenderer::Initialize()
	{
	}
	void SpriteRenderer::Update()
	{
	}
	void SpriteRenderer::LateUpdate()
	{
	}

	void SpriteRenderer::Render(HDC hdc)
	{
		
		// 텍스쳐 세팅 해주세요 !
		if (mTexture == nullptr) {
			assert(false);
		}



		Transform* tr = GetOwner()->GetComponent<Transform>();
		
		Vector2 pos = tr->GetPosition();

		float rot = tr->GetRotation();
		Vector2 scale = tr->GetScale();

		pos = renderer::mainCamera->CaluatePosition(pos);

		if (mTexture->GetTextureType()
			== graphcis::Texture::eTextureType::Bmp) {

			if (mTexture->IsAlpha()) {

				BLENDFUNCTION func = {};
				func.BlendOp = AC_SRC_OVER;
				func.BlendFlags = 0;
				func.AlphaFormat = AC_SRC_ALPHA;
				func.SourceConstantAlpha = 255;

				AlphaBlend(hdc
					, pos.x
					, pos.y
					, mTexture->GetWidth() * mSize.x * scale.x
					, mTexture->GetHeight() * mSize.y * scale.y
					, mTexture->GetHdc()
					, 0, 0
					,mTexture->GetWidth()
					,mTexture->GetHeight()
					, func);
			}
			else {
				TransparentBlt(
					hdc,
					pos.x,
					pos.y,
					mTexture->GetWidth() * mSize.x * scale.x,
					mTexture->GetHeight() * mSize.y * scale.y,
					mTexture->GetHdc(),
					0, 0,
					mTexture->GetWidth(),
					mTexture->GetHeight(),
					RGB(255, 0, 255)
				);
			}
		} 
		else if (mTexture->GetTextureType()
			== graphcis::Texture::eTextureType::Png) {
			// 내가 원하는 픽셀을 투명화 시킬때
			Gdiplus::ImageAttributes imgAtt = {};

			// 투명화 시킬 픽셀의 색 범위
			imgAtt.SetColorKey(Gdiplus::Color(100, 100, 100), Gdiplus::Color(255, 255, 255));

			Gdiplus::Graphics graphics(hdc);
			
			graphics.RotateTransform(rot);

			graphics.DrawImage(mTexture->GetImage(),
				Gdiplus::Rect
				(
					pos.x, pos.y
					, mTexture->GetWidth() * mSize.x * scale.x
					, mTexture->GetHeight() * mSize.y * scale.y
				)
				, 0, 0
				, mTexture->GetWidth()
				, mTexture->GetHeight()
				, Gdiplus::UnitPixel
				, nullptr
			);
		}

	}
	
}