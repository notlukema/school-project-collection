/*
题目描述:
一个漂亮的蛇形矩阵通常是长这样的：

14135509_wS0Z.png

上图是一个7阶的蛇形矩阵。现在给定矩阵的阶数，你能给出蛇形矩阵长什么样吗？

输入描述:
一个正整数N,表示矩阵的阶数， 1<= N <= 20

输出描述:
对应阶数的蛇形矩阵

样例输入:
3

样例输出:
1 3 4
2 5 8
6 7 9
*/

#include <iostream>

int main()
{
	// Recieve inputs
	int n;
	std::cin >> n;
	
	// 1D array mimicking a 2D array
	int* arr = new int[n * n] {};
	
	// I don't know any fancy math formulas here so I'll just use a more direct method
	// As the name suggests, I will be using an artificial "snake" here
	
	// Snake starting position and movement directions
	int x = 0;
	int y = 0;
	int dx = -1;
	int dy = 1;
	
	// Loop until the snake has reached the end
	int i = 1;
	while (x < n || y < n)
	{
		// Mark current spot of the snake
		arr[x + y * n] = i;
		++i;
		
		// Test if snake is on a border
		bool l = x == 0;
		bool r = x == n - 1;
		bool t = y == 0;
		bool b = y == n - 1;
		if (r && b) // At the end?
		{
			break;
		}
		
		// Just a bunch of bouncing calculations for when the snake hits a border
		if (l && !(l && b && dx == -1))
		{
			if (dx == 0)
			{
				dy = -dy;
			}
			++dx;
		}
		else if (b)
		{
			dx = 1;
			--dy;
		}
		else if (r && !(r && t && dy == 0))
		{
			dy = 1;
			--dx;
		}
		else if (t)
		{
			if (dy == 0)
			{
				dx = -dx;
			}
			++dy;
		}
		
		// Move snake
		x += dx;
		y += dy;
	}
	
	// Print the matrix
	for (int r = 0; r < n; ++r)
	{
		for (int c = 0; c < n; ++c)
		{
			std::cout << arr[r * n + c] << ' ';
		}
		std::cout << '\n';
	}
	
	// Cleanup and end
	delete[] arr;
	return 0;
}
