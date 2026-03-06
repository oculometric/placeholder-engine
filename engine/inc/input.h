#pragma once

namespace PEngine
{
class Input
{
public:
	Input(const Input& obj) = delete; //deletes the copy constructor
	static Input* GetInstance();
	static bool Init();
	static void Destroy();
	Input() = default;

};
}