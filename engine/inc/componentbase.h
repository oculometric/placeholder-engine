#pragma once

class ComponentBase
{
public:

	virtual void Destroy() = 0;
	virtual void Free() = 0;

	virtual void Start();
	virtual void Update();
};