#pragma once
#include<iostream>
#include<graphics.h>
#include"user_data.h"
#include"inputbox.h"
#include"button.h"
#include"timer.h"
#include"scene_type.h"
//#include"scene_manager.h"

using namespace std;

class Scene
{
public:
	Scene() = default;
	virtual ~Scene() = default;

	virtual void on_enter(){}

	virtual void on_exit(){}

	virtual void on_update(int delta){}

	virtual void on_input(const ExMessage& msg){}

	virtual void on_draw(){}

	virtual void For_LoadScene
	(	
		string defaulttoken,
		string succeedtoken,
		string failtoken,
		SceneType nowscene,
		SceneType toscene,
		bool checkflag
	) {};
	virtual void For_LoginScene(){}

private:


};