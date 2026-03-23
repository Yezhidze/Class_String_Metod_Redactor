#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
using namespace std;

class String
{
private:

	char* text;
	int lenght;
	int max_lenght;

public:
	String(const char* p_text)
	{
		if (p_text == nullptr)
		{
			text = new char[1];
			text[0] = '\0';
			lenght = 0;
			max_lenght = 1;
		}
		else
		{
			lenght = strlen(p_text);
			max_lenght = lenght + 1;
			text = new char[max_lenght];
			strcpy(text, p_text);
		}
	}

	String(const String& other)
	{
		lenght = other.lenght;
		max_lenght = other.max_lenght;
		text = new char[max_lenght];
		strcpy(text, other.text);
	}

	String() :lenght(0), max_lenght(0)
	{
		text = new char[1];
		text[0] = '\0';
		max_lenght = 1;
	}
	~String()
	{
		delete[] text;
		text = nullptr;
	}

	char* gettext() const { return text; }
	int getlenght() const { return lenght; }
	int getmax_lenght() const { return max_lenght; }

	void clear()
	{
		delete[] text;
		text = new char[1];
		text[0] = '\0';
		lenght = 0;
		max_lenght = 1;
	}
	String& assing(const char* str)
	{
		if (str == nullptr)
		{
			clear();
			return *this;
		}
		int new_length = strlen(str);
		if (new_length + 1 > max_lenght)
		{
			delete[] text;
			max_lenght = new_length + 1;
			text = new char[max_lenght];
		}
		strcpy(text, str);
		lenght = new_length;
		return *this;


	};

	friend ostream& operator<<(ostream& os, const String& str)
	{
		os << str.text;
		return os;
	}

	friend istream& operator>>(istream& is, String& str)
	{
		char bufer[256];
		is >> bufer;
		str.assing(bufer);
		return is;
	}

	void push_back(char ch)
	{
		if (lenght + 2 > max_lenght)
		{
			reserve(max_lenght * 2);
		}
		text[lenght] = ch;
		text[lenght + 1] = '\0';
		lenght++;
	}
	void pop_back()
	{
		if (lenght > 0)
		{
			text[lenght - 1] = '\0';
			lenght--;
		}
	}


	void reserve(int new_maxlenght)
	{
		if (new_maxlenght > max_lenght)
		{
			char* new_text = new char[new_maxlenght];
			strcpy(new_text, text);
			delete[] text;
			text = new_text;
			max_lenght = new_maxlenght;
		}
	}


	void print()
	{
		cout << text << endl;
	}


};

//ostream& operator<<(ostream& os, const String& str)
//{
//	os << str.gettext();
//	return os;
//}


int main()
{
	setlocale(LC_ALL, "ru");
	String text1("Я молодец ");
	text1.assing("я не молодец");
	String text2{ text1 };
	text1.print();
	String text3{ text2 };
	text2.push_back('g');
	text2.print();
	text3.pop_back();
	text3.print();











	return 0;
}

