#pragma once
#include<iostream>
#include<functional>
using namespace std;

class Timer
{
public:

	Timer() = default;
	~Timer() = default;
	
	void restart()
	{
		shotted = 0;
		pass_time = 0;
	}
	void set_wait_time(int v)
	{
		wait_time = v;
	}

	void set_one_shot(bool flag)
	{
		one_shot = flag;
	}

	void set_callback(function<void()> callback)
	{
		this->callback = callback;
	}
	void set_final_callback(function<void()> finalcallback)
	{
		this->finalcallback = finalcallback;
	}
	void set_loop_count(int v)
	{
		need_loop_count = v;
	}
	void pause()
	{
		is_pause = true;
	}

	void resume()
	{
		is_pause = false;
	}

	void on_update(int delta)
	{
		if (is_pause)return;
		pass_time += delta;
		if (pass_time >= wait_time)
		{
			if ((!one_shot || (one_shot && !shotted)) && callback);
			{
				callback();
				now_loop_count++;
				//cout << "now looptime and need :" << now_loop_count << "  " << need_loop_count << "\n";
			}
			if (now_loop_count >= need_loop_count && finalcallback)
			{
				finalcallback();
			}
			pass_time = 0;
			shotted = 1;
		}

	}

private:

	int pass_time = 0;
	int wait_time = 0;
	int now_loop_count = 0;
	int need_loop_count = 0;
	bool is_pause = 0;
	bool shotted = 0;
	bool one_shot = 0;
	

	function<void()> callback;
	function<void()> finalcallback;
};