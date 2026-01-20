#include<iostream>
#include<graphics.h>
#include<Windows.h>

#include"scene_manager.h"
#include"Scene.h"
#include"login_scene.h"
#include"on_load_scene.h"
#include"guidance_scene.h"
#include"inquire_scene.h"
#include"withdraw_scene.h"
#include"modify_scene.h"
#include"lock_scene.h"


#include"user_data.h"

using namespace std;

const int FPS = 120;

SceneManager* scene_manager = nullptr;
Scene* login_scene = nullptr;
Scene* guidance_scene = nullptr;
Scene* onload_scene = nullptr;
Scene* inquire_scene = nullptr;
Scene* withdraw_scene = nullptr;
Scene* modify_scene = nullptr;
Scene* lock_scene = nullptr;


ExMessage msg;

UserData* userdata = nullptr;

IMAGE login_window;


void load_source()
{
	loadimage(&login_window, "src/Login_Window.png");
}


int main()
{
	load_source();
	

	scene_manager = new SceneManager();
	login_scene = new LoginScene();
	onload_scene = new OnLoadScene();
	guidance_scene = new GuidanceScene();
	inquire_scene = new InquireScene();
	withdraw_scene = new WithdrawScene();
	modify_scene = new ModifyScene();
	lock_scene = new LockScene();

	userdata = new UserData();

	scene_manager->set_current_scene(login_scene);


	initgraph(1280, 720);
	setbkcolor(WHITE);
	settextcolor(BLACK);
	settextstyle(50, 0, "ËÎÌו");
	setbkmode(TRANSPARENT);
	cleardevice();
	BeginBatchDraw();

	while (true)
	{
		DWORD frame_start_time = GetTickCount();


		while (peekmessage(&msg))
		{
			scene_manager->on_input(msg);
		}
		//scene_manager->switch_to(SceneType::Lock);
		static DWORD last_tick_time = GetTickCount();
		DWORD current_tick_time = GetTickCount();
		DWORD delta_tick_time = current_tick_time - last_tick_time;
		scene_manager->on_update(delta_tick_time);
		last_tick_time = current_tick_time;

		cleardevice();

		scene_manager->on_draw();

		FlushBatchDraw();



		DWORD frame_end_time = GetTickCount();
		DWORD frame_delta_time = frame_end_time - frame_start_time;
		if (frame_delta_time < 1000 / FPS)Sleep(1000 / FPS - frame_delta_time);

	}



	EndBatchDraw();


	return 0;

}