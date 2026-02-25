#include<iostream>
#include<thread>
#include<chrono>
#include<conio.h>
using namespace std;
bool GameOver;
const int width = 20, height = 20;
int x, y, fruitx, fruity, score;
int tailx[100], taily[100];
int ntail;
enum edir { STOP = 0, LEFT, RIGHT, UP, DOWN};
edir dir;
void setup()
{
	GameOver = false;
	dir = STOP;
	x = width / 2;
	y = height / 2;
	fruitx = rand() % width;
	fruity = rand() % height;
	score = 0;
}
void draw()
{
	system("cls");
	for (int i = 0;i < width+2;i++)
		cout << "#";
	cout << endl;
	for (int i = 0;i < height;i++)
	{
		for (int j = 0;j < width;j++)
		{
			if (j == 0)
				cout << "#";
			if (i == y && j == x)
				cout << "O";
			else if (i == fruity && j == fruitx)
				cout << "F";
			else
			{
				bool print = false;
				for (int k = 0;k<ntail;k++)
				{
					if (tailx[k] == j && taily[k] == i)
					{
						cout << "o";
						print = true;
					}
				}
				if(!print)
					cout << " ";
			}
			if (j == width-1)
				cout << "#";	
		}
		cout << endl;
	}
	for (int i = 0;i < width+2;i++)
		cout << "#";
	cout << endl;
	cout <<score<< endl;
}
void input()
{
	if (_kbhit())
	{
		switch (_getch())
		{
		case 'w':
			dir = UP;
			break;
		case 'a':
			dir = LEFT;
			break;
		case 's':
			dir = DOWN;
			break;
		case 'd':
			dir = RIGHT;
			break;
		case 'x':
			GameOver=true;
			break;
		default:
			break;
		}
	}
}
void logic()
{
	tailx[0] = x;
	taily[0] = y;
	int prevx = tailx[0], prevy = taily[0], prev2x, prev2y;
	for (int i = 1;i < ntail;i++)
	{
		prev2x = tailx[i];
		prev2y = taily[i];
		tailx[i] = prevx;
		taily[i] = prevy;
		prevx = prev2x;
		prevy = prev2y;
	}
	switch (dir)
	{
	case LEFT:
		x--;
		break;
	case RIGHT:
		x++;
		break;
	case UP:
		y--;
		break;
	case DOWN:
		y++;
		break;
	default:
		break;
	}
	if (x > width || x < 0 || y < 0 || y > height)
		GameOver = true;
	for (int i = 0;i < ntail;i++)
		if (tailx[i] == x && taily[i] == y)
			GameOver = true;
	if (x == fruitx && y == fruity)
	{
		score += 10;
		ntail++;
		fruitx = rand() % width;
		fruity = rand() % height;
	}
}