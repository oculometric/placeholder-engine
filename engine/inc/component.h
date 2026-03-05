#pragma once
#include "componentbase.h"

namespace PEngine
{	

	template <typename T>
	class Component : public ComponentBase
	{
	public:
		T* create();
		void Start() override;
		void Update() override;
	};
}