#pragma once
#include<iostream>
#include<graphics.h>
#include<functional>
using namespace std;

class Button
{
public:
	Button() = default;
	virtual ~Button() = default;

	virtual void set_xy(int x1, int y1, int x2, int y2)
	{
		x_1 = x1; x_2 = x2;
		y_1 = y1; y_2 = y2;
	}

	virtual bool get_if_hovering()
	{
		return is_hovering;
	}
	virtual bool get_if_holding()
	{
		return is_holding;
	}

	virtual void set_callback(function<void()> callback)
	{
		this->callback = callback;
	}

	virtual void on_input(const ExMessage& msg)
	{
		if (msg.x >= x_1 && msg.x <= x_2 && msg.y >= y_1 && msg.y <= y_2)
		{
			is_hovering = 1;
			if (msg.message == WM_LBUTTONDOWN)
			{
				is_holding = 1;
			}
			
			if (msg.message == WM_LBUTTONUP&&is_holding)
			{
				is_holding = 0;
				if (callback)callback();
			}

		}
		else
		{
			is_hovering = 0;
			is_holding = 0;
		}
		
	}
	virtual void on_draw()
	{
		setlinecolor(BLACK);
		setfillcolor(DARKGRAY);
		fillrectangle(x_1, y_1, x_2, y_2);

		if (is_hovering)
		{
			setfillcolor(LIGHTGRAY);
			fillrectangle(x_1, y_1, x_2, y_2);
		}
		if (is_holding)
		{
			setfillcolor(WHITE);
			fillrectangle(x_1, y_1, x_2, y_2);
		}
		settextstyle(text_scale, 0, "ËÎÌו");
		outtextxy((x_1 + x_2) / 2 - (text.size()) / 4 * text_scale, (y_1 + y_2) / 2 - text_scale/2,text.c_str());
		
	}
	virtual void set_text(string s)
	{
		text = s;
	}

	virtual void set_text_scale(int v)
	{
		text_scale = v;
	}
private:
	int x_1, y_1;
	int x_2, y_2;

	bool is_hovering = 0;
	bool is_holding = 0;
	function<void()> callback;
	string text;
	int text_scale;
};