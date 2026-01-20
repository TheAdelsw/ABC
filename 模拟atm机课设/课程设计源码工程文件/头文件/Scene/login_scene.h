#pragma once
#include"Scene.h"
#include"graphics.h"
#include"on_load_scene.h"

extern SceneManager* scene_manager;
extern Scene* onload_scene;
extern UserData* userdata;
extern IMAGE login_window;

class LoginScene :public Scene
{
public:

	LoginScene() = default;
	~LoginScene() = default;


	void on_enter()
	{
		userdata->Load_Data();
		input_maxtime--;
		if (input_maxtime < 3)
		{
			left_time_visible = 1;
			left_time_timer->restart();
		}
		if (input_maxtime == 0)
		{
			exit(0);
		}
		cout << "成功进入登录界面\n";
		CardNum_box = new InPutBox();
		PassWord_box = new InPutBox();

		CardNum_box->set_is_visible(1);
		CardNum_box->set_is_password(0);
		CardNum_box->set_maxlength(20);
		CardNum_box->set_text_scale(50);
		CardNum_box->set_xy(340, 300, 940, 350);

		PassWord_box->set_is_visible(0);
		PassWord_box->set_is_password(1);
		PassWord_box->set_maxlength(6);
		PassWord_box->set_text_scale(50);
		PassWord_box->set_xy(340, 400, 940, 450);

		button_confirm = new Button();
		button_exit = new Button();

		alert_timer = new Timer();
		left_time_timer = new Timer();

		alert_timer->set_one_shot(1);
		alert_timer->set_wait_time(1000);
		alert_timer->set_callback([&]()
			{
				alert_visible = 0;
			});

		left_time_timer->set_one_shot(1);
		left_time_timer->set_wait_time(2000);
		left_time_timer->set_callback([&]()
			{
				left_time_visible = 0;
			});

		button_confirm->set_text("确定");
		button_confirm->set_text_scale(30);
		button_confirm->set_xy(720, 550, 800, 590);
		button_confirm->set_callback([&]()
			{
				if((CardNum_box->get_text())->size()>0&&(PassWord_box->get_text())->size()>0)
				scene_manager->switch_to(SceneType::OnLoad);
				else
				{
					alert_visible = 1;
					alert_timer->restart();
				}
			});
		

		button_exit->set_text("退出");
		button_exit->set_text_scale(30);
		button_exit->set_xy(480, 550, 560, 590);
		button_exit->set_callback([]()
			{
				exit(0);
			});
	}

	void on_exit()
	{
		cout << "退出登录界面\n";
		
		userdata->Login_Judge(*(CardNum_box->get_text()), *(PassWord_box->get_text()));
		onload_scene->For_LoadScene(
			"登陆中",
			"登录成功",
			"登录失败",
			SceneType::Login,
			SceneType::Guidance,
			userdata->get_if_login()
		);

		delete CardNum_box;
		delete PassWord_box;
		delete button_confirm;
		delete button_exit;
		delete alert_timer;
		delete left_time_timer;
		
	}

	void on_update(int delta)
	{
		//cout << "正在登录界面\n";
		//userdata->Login_Judge("1","1");
		alert_timer->on_update(delta);
		left_time_timer->on_update(delta);
	}

	void on_input(const ExMessage& msg)
	{
		
		
		CardNum_box->on_input(msg);
		PassWord_box->on_input(msg);

		button_confirm->on_input(msg);
		button_exit->on_input(msg);
		if (msg.message == WM_KEYDOWN)
		{
			
			if (msg.vkcode == VK_TAB)
			{
				if (CardNum_box->get_if_selected())
				{
					CardNum_box->set_is_selected(0);
					PassWord_box->set_is_selected(1);
				}else
				if (PassWord_box->get_if_selected())
				{
					PassWord_box->set_is_selected(0);
					CardNum_box->set_is_selected(1);
				}
			}
			
		}
	}

	void on_draw()
	{
		putimage(0, 0, &login_window);
		settextcolor(BLACK);
		settextstyle(50, 0, "宋体");
		setbkmode(TRANSPARENT);
		outtextxy(540, 100, "自助银行");
		outtextxy(541, 101, "自助银行");
		outtextxy(542, 102, "自助银行");
		outtextxy(220, 300, "卡号:");
		outtextxy(220, 400, "密码:");
		CardNum_box->on_draw();
		PassWord_box->on_draw();
		button_confirm->on_draw();
		button_exit->on_draw();
		if (alert_visible)
		{
			settextcolor(RED);
			settextstyle(30, 0, "宋体");
			outtextxy(490, 200, alert.c_str());
		}
		if (left_time_visible)
		{
			settextcolor(RED);
			settextstyle(30, 0, "宋体");
			outtextxy(490, 250, ("你还可以尝试"+to_string(input_maxtime)+"次").c_str());
		}
	}
	
	void set_input_maxtime(int v)
	{
		input_maxtime = v;
	}

	void For_LoginScene()
	{
		input_maxtime = 4;
	}
	
private:
	int input_maxtime = 4;
	InPutBox* CardNum_box=nullptr;
	InPutBox* PassWord_box=nullptr;

	Button* button_exit = nullptr;
	Button* button_confirm = nullptr;
	string alert = "请规范输入卡号与密码";
	bool alert_visible = 0;
	Timer* alert_timer = nullptr;

	bool left_time_visible = 0;
	Timer* left_time_timer = nullptr;
};