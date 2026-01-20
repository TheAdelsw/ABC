#pragma once
#include"guidance_scene.h"

extern Scene* onload_scene;

class InquireScene :public GuidanceScene
{
public:

	InquireScene() = default;
	~InquireScene() = default;

	void on_enter()
	{
		cout << "进入查询界面\n";

		button_back = new Button();
		button_back->set_text("返回");
		button_back->set_text_scale(50);
		button_back->set_xy(40, 620, 180, 680);
		button_back->set_callback([]()
			{
				onload_scene->For_LoadScene(
					"返回中",
					"返回成功",
					"返回失败",
					SceneType::Inquire,
					SceneType::Guidance,
					1
				);
				scene_manager->switch_to(SceneType::OnLoad);
			});
	}

	void on_exit()
	{
		delete button_back;
		cout << "退出查询界面\n";
	}

	void on_update(int delta) {}

	void on_input(const ExMessage& msg)
	{
		button_back->on_input(msg);
	}

	void on_draw()
	{
		setbkcolor(BLUE);
		setfillcolor(RGB(240, 233, 211));
		fillrectangle(20, 20, 1260, 700);
		button_back->on_draw();
		settextstyle(70, 0, "黑体");
		outtextxy(500, 60, "个人信息");

		settextstyle(50, 0, "宋体");
		outtextxy(200, 210, ("姓名:"+*userdata->get_name()).c_str());
		outtextxy(200, 280, ("卡号:" + *userdata->get_cardnum()).c_str());
		outtextxy(200, 350, ("资金:" + *userdata->get_money()).c_str());
		string ss = ((*userdata->get_status()) == "1") ? "正常" : "已锁";
		outtextxy(200, 420, ("卡状态:" + ss).c_str());

	}



private:
	Button* button_back = nullptr;
	
};