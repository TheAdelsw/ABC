#pragma once
#include"Scene.h"

extern UserData* userdata;
extern SceneManager* scene_manager;
//extern Scene* onload_scene;

class GuidanceScene :public Scene
{
public:
	
	GuidanceScene() = default;
	~GuidanceScene() = default;
		


	void on_enter()
	{
		cout << "成功进入导航界面\n";
		//userdata->Print_UserData();

		button_modifypsw = new Button();
		button_withdraw = new Button();
		button_inquire = new Button();
		button_lock = new Button();
		button_back = new Button();

		button_modifypsw->set_text_scale(80);
		button_modifypsw->set_text("改密");
		button_modifypsw->set_xy(1000, 40, 1240, 220);

		button_inquire->set_text_scale(80);
		button_inquire->set_text("查询");
		button_inquire->set_xy(40, 40, 280, 220);

		button_withdraw->set_text_scale(80);
		button_withdraw->set_text("取款");
		button_withdraw->set_xy(520, 40, 760, 220);

		button_lock->set_text_scale(80);
		button_lock->set_text("锁卡");
		button_lock->set_xy(40, 400, 280, 580);

		button_back->set_text_scale(80);
		button_back->set_text("退出");
		button_back->set_xy(520, 400, 760, 580);


		button_inquire->set_callback([]()
			{
				onload_scene->For_LoadScene(
					"查询中",
					"查询成功", 
					"查询失败",
					SceneType::Guidance,
					SceneType::Inquire,
					1
				);
				scene_manager->switch_to(SceneType::OnLoad);

			});

		button_withdraw->set_callback([]()
			{
				onload_scene->For_LoadScene(
					"操作中",
					"载入成功",
					"载入失败",
					SceneType::Guidance,
					SceneType::Withdraw,
					1
				);
				scene_manager->switch_to(SceneType::OnLoad);
			});
		button_modifypsw->set_callback([]()
			{
				onload_scene->For_LoadScene(
					"操作中",
					"载入成功",
					"载入失败",
					SceneType::Guidance,
					SceneType::Modify,
					1
				);
				scene_manager->switch_to(SceneType::OnLoad);
			});
		button_lock->set_callback([]()
			{
				onload_scene->For_LoadScene(
					"操作中",
					"载入成功",
					"载入失败",
					SceneType::Guidance,
					SceneType::Lock,
					1
				);
				scene_manager->switch_to(SceneType::OnLoad);
			});
		button_back->set_callback([]()
			{
				onload_scene->For_LoadScene(
					"退出中",
					"退出成功",
					"载入失败",
					SceneType::Guidance,
					SceneType::Login,
					1
				);
				login_scene->For_LoginScene();
				scene_manager->switch_to(SceneType::OnLoad);

			});

	}

	void on_exit()
	{
		delete button_withdraw;
		delete button_inquire;
		delete button_modifypsw;
		delete button_lock;
		delete button_back;
		cout << "退出导航界面\n";
	}

	void on_update(int delta)
	{
		//cout << "正在导航界面\n";
	}

	void on_input(const ExMessage& msg)
	{
		button_modifypsw->on_input(msg);
		button_inquire->on_input(msg);
		button_withdraw->on_input(msg);
		button_lock->on_input(msg);
		button_back->on_input(msg);
	}

	void on_draw()
	{
		setbkcolor(BLUE);
		setfillcolor(RGB(240,233,211));
		fillrectangle(20, 20, 1260, 700);

		button_modifypsw->on_draw();
		button_inquire->on_draw();
		button_withdraw->on_draw();
		button_lock->on_draw();
		button_back->on_draw();
	}



private:
	Button* button_withdraw = nullptr;
	Button* button_inquire = nullptr;
	Button* button_modifypsw = nullptr;
	Button* button_lock = nullptr;
	Button* button_back = nullptr;


};