#pragma once

namespace jh::enums {

	enum class eComponentType 
	{
		Transform,
		Collider,
		Script,
		SpriteRenderer,
		Animator,
		Camera,
		End,
	};

	enum class eLayerType {
		None,
		BackGround,
		// Tree
		// character
		Animal,
		Player,
		Particle,
		Effect,
		Max = 16,
	};

	enum class eResourceType {
		Textrue,
		AudioClip,
		Animation,
		Prefab,
		End,
	};
}