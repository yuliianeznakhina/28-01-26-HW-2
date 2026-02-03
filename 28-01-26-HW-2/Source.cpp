#include <atomic>
#include <thread>
#include <iostream>
#include <fstream>
#include <mutex>
using namespace std;

mutex m;

ifstream input("input.txt");
ofstream report("report.txt");
atomic<int> lineCount{ 0 };
atomic<int> turn{ 0 };

bool CheckWord(string in)
{
	string s;
	ifstream forbidden("forbidden.txt");
	if (forbidden.is_open())
	{
		while (!forbidden.eof())
		{
			forbidden >> s;
			for (int i = 0; i < s.length(); i++)
			{
				s[i] = tolower(s[i]);
			}
			for (int i = 0; i < in.length(); i++)
			{
				in[i] = tolower(in[i]);
			}
			if (in.compare(s) == 0)
			{
				return true;
			}
		}
	}
	forbidden.close();
	return false;
}

void SearchWords()
{
	m.lock();
	string in;
	char line[300] = {};
	int lineCount = 0;
	int wordCount = 0;
	if (input.is_open())
	{
		while (!input.eof()) {
			//input.getline(line, 300);
			//lineCount++;
			input >> in;
			cout << in;
			//wordCount++;
			//if (CheckWord(in))
			//{
			//	/*report << in << "\n";*/
			//	cout << in << "\n";
			//}
		}
		input.close();
	}
	m.unlock();
}

void SearchLines()
{
	
	char line[300] = {};
	if (input.is_open())
	{
		while (!input.eof()) {
			input.getline(line, 300);
			lineCount++;
			int words = 0;
			for (int i = 0; i < 300; i++)
			{
				if (line[i] == ' ' || line[i] == '\n')
				{
					words++;
				}
			}
			words++;
			cout << line << endl;
			cout << words << endl;
		}
		input.close();
	}

}

int main()
{
	setlocale(LC_CTYPE, "ukr");
	//thread t1(SearchForbidden);
	//

	//t1.join();
	SearchLines();

}