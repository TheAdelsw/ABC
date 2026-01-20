#pragma once
#include"guidance_scene.h"

class LockScene :public GuidanceScene
{
public:

	LockScene() = default;
	~LockScene() = default;

	void on_enter()
	{
		cout << "进入锁卡界面\n";
		button_back = new Button();
		button_lockcard = new Button();
		button_loosecard = new Button();
		button_back->set_text("返回");
		button_back->set_text_scale(50);
		button_back->set_xy(40, 620, 180, 680);
		button_back->set_callback([]()
			{
				onload_scene->For_LoadScene(
					"返回中",
					"返回成功",
					"返回失败",
					SceneType::Lock,
					SceneType::Guidance,
					1
				);
				scene_manager->switch_to(SceneType::OnLoad);
			});
		button_lockcard->set_text("锁卡");
		button_lockcard->set_text_scale(50);
		button_lockcard->set_xy(850, 250, 970, 320);
		button_lockcard->set_callback([]()
			{
				bool judge = (*userdata->get_status() == "1");
				cout << "此时judge:" << judge << " status= "<< *userdata->get_status()<<"\n";
				onload_scene->For_LoadScene(
					"锁卡中",
					"锁卡成功",
					"已经是锁卡状态",
					SceneType::Lock,
					SceneType::Lock,
					judge
				);
				if (judge)
				{
					userdata->update_data(UserData::UpdateType::Status, "0");
				}
				
				scene_manager->switch_to(SceneType::OnLoad);

			});

		button_loosecard->set_text("解卡");
		button_loosecard->set_text_scale(50);
		button_loosecard->set_xy(850, 470, 970, 540);
		button_loosecard->set_callback([]()
			{
				bool judge = (*userdata->get_status() == "0");

				onload_scene->For_LoadScene(
					"解卡中",
					"解卡成功",
					"已经是正常状态",
					SceneType::Lock,
					SceneType::Lock,
					judge
				);
				if (judge)
				{
					userdata->update_data(UserData::UpdateType::Status, "1");
				}
				
				scene_manager->switch_to(SceneType::OnLoad);

			});

	}

	void on_exit()
	{
		delete button_back;
		delete button_lockcard;
		delete button_loosecard;
		cout << "退出锁卡界面\n";
	}

	void on_update(int delta) {}

	void on_input(const ExMessage& msg)
	{
		button_back->on_input(msg);
		button_lockcard->on_input(msg);
		button_loosecard->on_input(msg);
	}

	void on_draw()
	{
		setbkcolor(BLUE);
		setfillcolor(RGB(240, 233, 211));
		fillrectangle(20, 20, 1260, 700);
		button_back->on_draw();
		button_lockcard->on_draw();
		button_loosecard->on_draw();

		settextstyle(50, 0, "宋体");
		string ss = ((*userdata->get_status()) == "1") ? "正常" : "已锁";
		outtextxy(200, 310, ("卡状态:" + ss).c_str());

	}



private:
	Button* button_back = nullptr;
	Button* button_lockcard = nullptr;
	Button* button_loosecard = nullptr;

};