#pragma once
#include"Scene.h";


extern UserData* userdata;
extern SceneManager* scene_manager;

class OnLoadScene :public Scene
{
public:
	OnLoadScene() = default;
	~OnLoadScene() = default;
	

	void For_LoadScene(
		string defaulttoken, 
		string succeedtoken, 
		string failtoken,
		SceneType nowscene,
		SceneType toscene,
		bool checkflag
	)
	{
		default_token = defaulttoken;
		succeed_token = succeedtoken;
		fail_token = failtoken;
		now_scene = nowscene;
		to_scene = toscene;
		check_flag = checkflag;
	};



	void on_enter()
	{
		cout << "成功进入正在登录界面\n";
		//userdata->Print_UserData();
		setbkcolor(WHITE);
		token = default_token;
		succeed = new Timer();
		failure = new Timer();
		
		succeed->set_wait_time(500);
		succeed->set_one_shot(1);
		succeed->pause();
		succeed->set_callback([&]()
			{
				scene_manager->switch_to(to_scene);
			});
		failure->pause();
		failure->set_wait_time(500);
		failure->set_one_shot(1);
		failure->set_callback([&]()
			{
				scene_manager->switch_to(now_scene);
				//cout << "jinr\n";
			});


		timer = new Timer();
		timer->set_wait_time(300);
		timer->set_loop_count(4);
		timer->set_one_shot(0);
		timer->set_callback([&]()
			{
				token =token+ " * ";
			});
		if (check_flag)
		{
			timer->set_final_callback([&]()
				{
					succeed->resume();
					token = succeed_token;
					//scene_manager->switch_to(SceneManager::SceneType::Guidance);
				});
		}
		else
		{
			timer->set_final_callback([&]()
				{
					failure->resume();
					token = fail_token;
					//scene_manager->switch_to(SceneManager::SceneType::Guidance);
				});
		}
	}

	void on_exit()
	{
		delete timer;
		delete succeed;
		delete failure;
		cout << "退出正在登录界面\n";
	}

	void on_update(int delta)
	{
		//cout << "正在导航界面\n";
		timer->on_update(delta);
		succeed->on_update(delta);
		failure->on_update(delta);
		//if (userdata->get_if_login())cout << "卡号和密码正确\n";
		//else cout << "卡号和密码错误\n";
	}

	void on_input(const ExMessage& msg)
	{

	}

	void on_draw()
	{
		settextcolor(BLACK);
		settextstyle(text_size, 0, "宋体");
		outtextxy(640 - token.size() / 3 * text_size, 325, token.c_str());
	}
	

private:
	Timer* timer = nullptr;
	Timer* succeed = nullptr;
	Timer* failure = nullptr;
	string token = "";
	string succeed_token = "成功";
	string fail_token = "失败";
	string default_token = "默认";
	SceneType now_scene;
	SceneType to_scene;
	bool check_flag=0;
	int text_size = 70;
};