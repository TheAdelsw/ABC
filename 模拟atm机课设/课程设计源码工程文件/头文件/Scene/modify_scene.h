#pragma once
#include"guidance_scene.h"

class ModifyScene :public GuidanceScene
{
public:

	ModifyScene() = default;
	~ModifyScene() = default;


	void on_enter()
	{
		cout << "进入改密界面\n";
		button_back = new Button();
		button_confirm = new Button();
		inputbox_currentpsw = new InPutBox();
		inputbox_newpsw1 = new InPutBox();
		inputbox_newpsw2 = new InPutBox();
		timer_alert = new Timer();

		button_back->set_text("返回");
		button_back->set_text_scale(50);
		button_back->set_xy(40, 620, 180, 680);
		button_back->set_callback([]()
			{
				onload_scene->For_LoadScene(
					"返回中",
					"返回成功",
					"返回失败",
					SceneType::Modify,
					SceneType::Guidance,
					1
				);
				scene_manager->switch_to(SceneType::OnLoad);
			});
		button_confirm->set_text("确认");
		button_confirm->set_text_scale(50);
		button_confirm->set_xy(540, 600, 740, 660);
		button_confirm->set_callback([&]()
			{
				if (inputbox_newpsw1->get_text()->size() < 6 || inputbox_newpsw2->get_text()->size() < 6)
				{
					is_alert_visible = 1;
					timer_alert->restart();
				}
				else
				{

					bool judge = (*(inputbox_currentpsw->get_text()) == *(userdata->get_password())
						&& *(inputbox_newpsw1->get_text()) == *(inputbox_newpsw2->get_text()));

					onload_scene->For_LoadScene(
						"改密中",
						"更改成功",
						"更改失败",
						SceneType::Modify,
						SceneType::Guidance,
						judge
					);
					if (judge)
					{
						userdata->update_data(UserData::UpdateType::PassWord, *(inputbox_newpsw1->get_text()));
					}

					scene_manager->switch_to(SceneType::OnLoad);
				}

			});

		timer_alert->set_one_shot(1);
		timer_alert->set_wait_time(1000);
		timer_alert->set_callback([&]()
			{
				is_alert_visible = 0;
			});
		
		inputbox_currentpsw->set_is_visible(0);
		inputbox_currentpsw->set_is_password(1);
		inputbox_currentpsw->set_maxlength(6);
		inputbox_currentpsw->set_text_scale(50);
		inputbox_currentpsw->set_xy(440, 250, 840, 300);

		inputbox_newpsw1->set_is_visible(0);
		inputbox_newpsw1->set_is_password(1);
		inputbox_newpsw1->set_maxlength(6);
		inputbox_newpsw1->set_text_scale(50);
		inputbox_newpsw1->set_xy(440, 350, 840, 400);


		inputbox_newpsw2->set_is_visible(0);
		inputbox_newpsw2->set_is_password(1);
		inputbox_newpsw2->set_maxlength(6);
		inputbox_newpsw2->set_text_scale(50);
		inputbox_newpsw2->set_xy(440, 450, 840, 500);


	}

	void on_exit()
	{
		delete button_back;
		delete button_confirm;
		delete inputbox_currentpsw;
		delete inputbox_newpsw1;
		delete inputbox_newpsw2;
		delete timer_alert;
		cout << "退出改密界面\n";
	}

	void on_update(int delta)
	{
		timer_alert->on_update(delta);
	}

	void on_input(const ExMessage& msg)
	{
		button_back->on_input(msg);
		button_confirm->on_input(msg);
		inputbox_currentpsw->on_input(msg);
		inputbox_newpsw1->on_input(msg);
		inputbox_newpsw2->on_input(msg);
	}

	void on_draw()
	{
		setbkcolor(BLUE);
		setfillcolor(RGB(240, 233, 211));
		fillrectangle(20, 20, 1260, 700);
		settextcolor(BLACK);

		button_back->on_draw();
		button_confirm->on_draw();

		inputbox_currentpsw->on_draw();
		inputbox_newpsw1->on_draw();
		inputbox_newpsw2->on_draw();
		
		settextstyle(70, 0, "黑体");
		outtextxy(500, 60, "更改密码");
		settextstyle(35, 0, "黑体");
		outtextxy(500, 150, "密码应为六位数字");
		settextstyle(50, 0, "宋体");
		outtextxy(220, 250, "当前密码:");
		outtextxy(270, 350, "新密码:");
		outtextxy(220, 450, "再次确认:");
		if (is_alert_visible)
		{
			settextcolor(RED);
			settextstyle(30, 0, "宋体");
			outtextxy(550, 200, alert.c_str());
		}
	}



private:
	Button* button_back = nullptr;
	Button* button_confirm = nullptr;
	InPutBox* inputbox_currentpsw = nullptr;
	InPutBox* inputbox_newpsw1 = nullptr;
	InPutBox* inputbox_newpsw2 = nullptr;
	string alert = "请规范输入密码";
	bool is_alert_visible = 0;
	Timer* timer_alert = nullptr;
};