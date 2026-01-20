#pragma once
#include<iostream>
#include<string>
#include<vector>
#include<sstream>
#include<fstream>

#include<graphics.h>


using namespace std;

class UserData
{
public:
	enum class UpdateType
	{
		Money,
		PassWord,
		Status
	};


public:
	UserData() = default;
	virtual ~UserData() = default;

	virtual void Load_Data()
	{
		ifstream iFile;
		Datalines.clear();
		iFile.open("Userdata\\accounter_data.txt");
		if (!iFile)
		{
			cout << "读取用户信息失败\n";
			return;
		}
		else { cout << "成功读取用户信息\n"; }
		
		string line;
		while (getline(iFile, line))
		{
			Datalines.push_back(line);
		}

		iFile.close();
	}

	virtual void Login_Judge(string cardnum, string password)
	{

		for (int i = 0; i < Datalines.size(); i++)
		{
			is_find_user = 0;
			is_right_password = 0;

			stringstream ss(Datalines[i]);
			ss >> UserName >> CardNum >> PassWord >> Money >> UserStatus;
			//cout << CardNum << "\n";
			cout << "Login此时dataline=" << Datalines[i] << "  此时卡号= " << CardNum << "\n";
			if (CardNum == cardnum)is_find_user = 1;
			if (PassWord == password)is_right_password = 1;

			if (is_find_user && is_right_password)return;
			
		}
		return;
	}
	virtual bool get_if_login()
	{
		return is_find_user && is_right_password;
	}
	/*virtual void Modify_PassWord(string CardNum, string ModifiedPSW)
	{


	}*/
	
	virtual void save_data()
	{
		ofstream oFile;
		oFile.open("Userdata\\accounter_data.txt");
		if (!oFile)
		{
			cout << "打开用户信息失败\n";
			return;
		}
		else { cout << "成功打开用户信息\n"; }

		for (string& line : Datalines)
		{
			stringstream ss(line);
			string name, cardnum, password, money, userstatus;
			ss >> name >> cardnum >> password >> money >> userstatus;
			cout << "Save此时dataline=" << line << "   此时卡号= " << cardnum << "\n";
			if (cardnum == CardNum)
			{
				line = UserName + " " + CardNum + " " + PassWord + " " + Money + " " + UserStatus;
			}

			oFile << line << "\n";
		}

		oFile.close();
	}


	virtual void update_data(UpdateType type,string newdata)
	{
		switch (type)
		{
		case UpdateType::Money:
			Money = newdata;
			break;
		case UpdateType::PassWord:
			PassWord = newdata;
			break;
		case UpdateType::Status:
			UserStatus = newdata;
			break;
		default:
			break;
		}
		save_data();
	}

	string get_data()
	{
		string line = UserName + " " + CardNum + " " + PassWord + " " + Money + " " + UserStatus;
		return line;
	}
	string* get_name()
	{
		return &UserName;
	}
	string* get_cardnum()
	{
		return &CardNum;
	}
	string* get_password()
	{
		return &PassWord;
	}
	string* get_money()
	{
		return &Money;
	}
	string* get_status()
	{
		return &UserStatus;
	}

private:

	vector<string> Datalines;

	bool is_find_user = 0;
	bool is_right_password = 0;

	string UserName="Adnimister";
	string CardNum="0000";
	string PassWord="0000";
	string Money = "0";
	int UserMoney=0;
	string UserStatus = "1";

};