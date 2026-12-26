#include "jhPlayScene.h"
#include "jhGameObject.h"
#include "jhPlayer.h"
#include "jhTransform.h"
#include "jhSpriteRenderer.h"
#include "jhInput.h"
#include "jhSceneManager.h"
#include "jhObject.h"
#include "jhTexture.h"
#include "jhResources.h"
#include "jhPlayerScript.h"
#include "jhCamera.h"
#include "jhRenderer.h"
#include "jhAnimator.h"
#include "jhCat.h"
#include "jhCatScript.h"
#include "jhBoxCollider2D.h"

namespace jh {

	PlayScene::PlayScene() : mPlayer(nullptr) {

	}

	PlayScene::~PlayScene() {

	}

	void PlayScene::Initialize() {
		{
			// main Camera
			GameObject* camera = object::Instantiate<GameObject>(enums::eLayerType::None,Vector2(344.0f,442.0f));
			Camera* cameraComp = camera->AddComponent<Camera>();
			renderer::mainCamera = cameraComp;

			mPlayer = object::Instantiate<Player>
				(enums::eLayerType::Player);

			mPlayer->GetComponent<Transform>()->SetScale(Vector2(1.0f, 1.0f));
			mPlayer->GetComponent<Transform>()->SetPosition(Vector2(360.0f,200.0f));
		 	BoxCollider2D*  collider = mPlayer->AddComponent<BoxCollider2D>();

			collider->SetOffset(Vector2(-50.0f, -50.0f));

			PlayerScript* plScript = mPlayer->AddComponent<PlayerScript>();

			Transform* playerTr = mPlayer->GetComponent<Transform>();

			graphcis::Texture* playerTexture = Resources::Find<graphcis::Texture>(L"Player");

			Animator* playerAnimator = mPlayer->AddComponent<Animator>();

			playerAnimator->CreateAnimation(
				L"Idle",
				playerTexture,
				Vector2(2000.0f, 250.0f), Vector2(250.0f, 250.0f), Vector2::Zero, 1, 0.1f
			);

			playerAnimator->CreateAnimation(
				L"FrontGiveWater",
				playerTexture,
				Vector2(0.0f, 2000.0f), Vector2(250.0f, 250.0f), Vector2::Zero, 12, 0.1f
			);

			playerAnimator->GetCompleteEvent(L"FrontGiveWater") = std::bind(&PlayerScript::AttackEffect, plScript);

			playerAnimator->PlayAnimation(L"Idle", false);
				
			GameObject* cat = object::Instantiate<GameObject>(enums::eLayerType::Animal);

			cat->AddComponent<CatScript>();

			BoxCollider2D* boxCatCollider = cat->AddComponent<BoxCollider2D>();

			boxCatCollider->SetOffset(Vector2(-50.0f, -50.0f));

			Animator* catAnimator = cat->AddComponent<Animator>();

			catAnimator->CreateAnimationByFolder(L"MushroomIdle", L"..\\Resources\\Mushroom", Vector2::Zero, 0.1f);

			catAnimator->PlayAnimation(L"MushroomIdle", true);

			cat->GetComponent<Transform>()->SetPosition(Vector2(200.0f, 200.0f));
			cat->GetComponent<Transform>()->SetScale(Vector2(1.0f, 1.0f));

			Scene::Initialize();
		}
	}

	void PlayScene::Update()
	{
		Scene::Update();
	}
	
	void PlayScene::LateUpdate() {
		Scene::LateUpdate();

		if (Input::GetKeyDown(eKeyCode::N)) {
			SceneManager::LoadScene(L"TitleScene");
		}
 	}

	void PlayScene::Render(HDC hdc) {
		Scene::Render(hdc);
	}

	void PlayScene::OnEnter()
	{
		
	}

	void PlayScene::OnExit()
	{
		//Transform* tr
		//	= mPlayer->GetComponent<Transform>();
		//tr->SetPosition(Vector2(0, 0));
	}
		
}


//25Ка