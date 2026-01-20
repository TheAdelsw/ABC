#pragma once
#include"guidance_scene.h"

class WithdrawScene :public GuidanceScene
{
public:

	WithdrawScene() = default;
	~WithdrawScene() = default;
	

	void on_enter()
	{
		cout << "进入取款界面\n";
		inputbox_withdraw_num = new InPutBox();
		button_back = new Button();
		button_confirm = new Button();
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
					SceneType::Withdraw,
					SceneType::Guidance,
					1
				);
				scene_manager->switch_to(SceneType::OnLoad);
			});
		timer_alert->set_one_shot(1);
		timer_alert->set_wait_time(1000);
		timer_alert->set_callback([&]()
			{
				is_alert_visible = 0;
			});
		button_confirm->set_text("取款");
		button_confirm->set_text_scale(50);
		button_confirm->set_xy(570, 550, 710, 620);
		button_confirm->set_callback([&]()
			{
				if (inputbox_withdraw_num->get_text()->size() == 0)
				{
					is_alert_visible = 1;
					timer_alert->restart();
				}
				else
				{
					int havemoney = stoi(*userdata->get_money());
					int withdrawmoney = stoi(*(inputbox_withdraw_num->get_text()));
					bool judge = (havemoney >= withdrawmoney && withdrawmoney <= max_withdraw && *userdata->get_status() == "1");

					onload_scene->For_LoadScene(
						"取款中",
						"取款成功",
						"取款失败",
						SceneType::Withdraw,
						SceneType::Withdraw,
						judge
					);

					if (judge)
					{
						string newmoney = to_string(havemoney - withdrawmoney);
						userdata->update_data(UserData::UpdateType::Money, newmoney);
					}

					scene_manager->switch_to(SceneType::OnLoad);
				}

			});


		inputbox_withdraw_num->set_is_visible(1);
		inputbox_withdraw_num->set_is_password(0);
		inputbox_withdraw_num->set_maxlength(4);
		inputbox_withdraw_num->set_text_scale(50);
		inputbox_withdraw_num->set_xy(565, 400, 715, 450);


	}

	void on_exit()
	{
		delete button_back;
		delete button_confirm;
		delete inputbox_withdraw_num;
		delete timer_alert;
		cout << "退出取款界面\n";
	}

	void on_update(int delta)
	{
		timer_alert->on_update(delta);
	}

	void on_input(const ExMessage& msg)
	{
		button_back->on_input(msg);
		button_confirm->on_input(msg);
		inputbox_withdraw_num->on_input(msg);
	}

	void on_draw()
	{
		setbkcolor(BLUE);
		setfillcolor(RGB(240, 233, 211));
		fillrectangle(20, 20, 1260, 700);
		button_back->on_draw();
		button_confirm->on_draw();
		settextstyle(70, 0, "黑体");
		outtextxy(500, 60, "取款系统");
		settextstyle(35, 0, "黑体");
		outtextxy(640-((19+to_string(max_withdraw).size())/4*35), 140, ("单次最大取款金额为:" + to_string(max_withdraw)).c_str());
		settextcolor(RED);
		if (is_alert_visible)
		{
			outtextxy(540, 200, "输入为空");
		}
		settextcolor(BLACK);
		settextstyle(50, 0, "宋体");
		outtextxy(200, 250, ("资金:" + *userdata->get_money()).c_str());
		string ss = ((*userdata->get_status()) == "1") ? "正常" : "已锁";
		outtextxy(200, 310, ("状态:" + ss).c_str());
		
		inputbox_withdraw_num->on_draw();

	}



private:
	Button* button_back = nullptr;
	Button* button_confirm = nullptr;
	int max_withdraw = 1000;
	InPutBox* inputbox_withdraw_num = nullptr;

	bool is_alert_visible = 0;
	Timer* timer_alert = nullptr;
};