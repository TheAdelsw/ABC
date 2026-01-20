#pragma once
#include<iostream>
#include<graphics.h>
using namespace std;

class InPutBox
{
public:
	InPutBox() = default;
	~InPutBox() = default;
	
	void set_xy(int x1, int y1, int x2, int y2)
	{
		x_1 = x1; x_2 = x2;
		y_1 = y1; y_2 = y2;
	}
	void set_text_scale(int v)
	{
		text_scale = v;
	}
	void set_is_selected(bool v)
	{
		is_Selected = v;
	}
	void set_is_visible(bool v)
	{
		is_text_visible = v;
	}
	void set_is_password(bool v)
	{
		is_Password = v;
	}
	void set_maxlength(int v)
	{
		maxlength = v;
	}

	string* print_text()
	{
		if(is_text_visible)
			return &text;
		else
			return &hide_text;
	}
	string* get_text()
	{
		return &text;
	}
	void add_text(char v)
	{
		if (!is_Selected)return;
		if (text.size() >= maxlength)return;

		text = text + v;
		hide_text = hide_text + '*';
	}
	void del_text()
	{
		if (!is_Selected)return;
		if (text.size() == 0)return;

		text.erase(text.end()-1);
		hide_text.erase(hide_text.end() - 1);
	}

	void update_if_in_box(int x, int y)
	{
		is_Selected=(x >= x_1 && x <= x_2 && y >= y_1 && y <= y_2);
	}
	bool get_if_selected()
	{
		return is_Selected;
	}

	void on_input(const ExMessage& msg)
	{
		if (msg.message == WM_LBUTTONDOWN)
		{
			update_if_in_box(msg.x, msg.y);
			cout << "按下一次\n";
		}

		if (msg.message == WM_KEYDOWN)
		{
			if (msg.vkcode <= '9' && msg.vkcode >= '0')
			{
				add_text(msg.vkcode);
			}
			if (msg.vkcode >= VK_NUMPAD0 && msg.vkcode <= VK_NUMPAD9)
			{
				add_text(msg.vkcode - 48);
			}
			if (msg.vkcode == VK_BACK)
			{
				del_text();
			}
		}

	}
	void on_draw()
	{
		setlinecolor(BLACK);
		setfillcolor(WHITE);
		fillrectangle(x_1, y_1, x_2, y_2);
		

		if (is_Selected)
		{
			setfillcolor(RGB(150, 150, 150));
			fillrectangle(x_1, y_1, x_2, y_2);
		}
		settextstyle(text_scale, 0, "宋体");
		outtextxy(x_1, y_1,(*print_text()).c_str());
	}
private:
	bool is_Selected = 0;
	bool is_Password = 0;
	bool is_text_visible = 1;
	int maxlength;
	int text_scale;

	string text = "";
	string hide_text = "";
private:
	int x_1, x_2, y_1, y_2;
	int w, h;
};