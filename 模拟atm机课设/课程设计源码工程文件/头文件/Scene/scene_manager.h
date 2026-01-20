#pragma once
#include"Scene.h"
#include"scene_type.h"

extern Scene* login_scene;
extern Scene* guidance_scene;
extern Scene* onload_scene;
extern Scene* inquire_scene;
extern Scene* withdraw_scene;
extern Scene* modify_scene;
extern Scene* lock_scene;

class SceneManager
{
public:
	SceneManager() = default;
	~SceneManager() = default;

	void set_current_scene(Scene* scene)
	{
		current_scene = scene;
		current_scene->on_enter();
	}
	void switch_to(SceneType type)
	{
		current_scene->on_exit();
		switch (type)
		{
		case SceneType::Login:
			current_scene = login_scene;
			break;

		case SceneType::OnLoad:
			current_scene = onload_scene;
			break;

		case SceneType::Guidance:
			current_scene = guidance_scene;
			break;
		
		case SceneType::Inquire:
			current_scene = inquire_scene;
			break;
		
		case SceneType::Modify:
			current_scene = modify_scene;
			break;

		case SceneType::Withdraw:
			current_scene = withdraw_scene;
			break;

		case SceneType::Lock:
			current_scene = lock_scene;
			break;

		default:
			break;
		}
		current_scene->on_enter();
	}

	void on_update(int delta)
	{
		current_scene->on_update(delta);
	}

	void on_draw()
	{
		current_scene->on_draw();
	}

	void on_input(const ExMessage& msg)
	{
		current_scene->on_input(msg);
	}

private:
	Scene* current_scene = nullptr;

};