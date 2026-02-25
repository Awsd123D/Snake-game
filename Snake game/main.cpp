#include<iostream>
#include "snake.h"
using namespace std;
int main()
{
	setup();
	//draw();
	while (!GameOver)
	{
		draw();
		input();
		logic();
		this_thread::sleep_for(chrono::milliseconds(100));
	}
	return 0;
}