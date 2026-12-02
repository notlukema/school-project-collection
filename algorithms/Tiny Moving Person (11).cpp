/*题目描述:
小A想写一个游戏。在一个N*N的格子地图里，有一个小人，以'H'标识。小A希望其根据用户的输入（上(w)，下(s)，左(a)，右(d)），移动这个小人。

注意：若一个操作，会使得小人离开N*N的格子地图，则该操作为非法操作。程序应当忽略所有的非法操作。

输入描述:
输入一个N，表示矩阵的大小。(N <= 20)
之后N行，每行N个字符，由'H' 和 '_'组成，表示局面的情况。每个字符之间用空格隔开。（保证有且只有一个H）
之后一行，输入一个字符串P，由'w','s','a','d'组成，表示用户的操作序列。（P的长度小于1000）

输出描述:
输出每步操作后的局面情况。遇到非法操作时，忽略该操作的影响，并输出操作前的局面。
每个局面内每行的字符'H'、'_'要用一个空格隔开。

每两个局面之间，用空行隔开。

样例输入:
5
_ _ _ _ _
_ _ _ _ _
_ _ _ H _
_ _ _ _ _
_ _ _ _ _
wsad

样例输出:
_ _ _ _ _
_ _ _ H _
_ _ _ _ _
_ _ _ _ _
_ _ _ _ _

_ _ _ _ _
_ _ _ _ _
_ _ _ H _
_ _ _ _ _
_ _ _ _ _

_ _ _ _ _
_ _ _ _ _
_ _ H _ _
_ _ _ _ _
_ _ _ _ _

_ _ _ _ _
_ _ _ _ _
_ _ _ H _
_ _ _ _ _
_ _ _ _ _
*/

#include <iostream>
#include <string>

// Print current state based on the person's position
void print(int n, int px, int py)
{
	for(int y = 0; y < n; ++y)
	{
		for (int x = 0; x < n; x++)
		{
			std::cout << ((px == x && py == y) ? "H " : "_ ");
		}
		std::cout << "\n";
	}
}

int main()
{
	// Recieve input
	int n;
	std::cin >> n;
	int x = 0, y = 0;
	for (int i = 0; i < n * n; ++i)
	{
		char c;
		std::cin >> c;
		
		// This would override all previous Hs,
		// But technically there should only be one H per input
		if (c == 'H')
		{
			x = i % n;
			y = i / n;
		}
	}
	
	// Get the string of commands
	std::string cmd;
	std::cin >> cmd;
	for (char c : cmd)
	{
		// Operate each character
		switch (c)
		{
		case 'w':
			--y;
			if (y < 0) // No min/max today
			{
				y = 0;
			}
			break;
		case 'a':
			--x;
			if (x < 0)
			{
				x = 0;
			}
			break;
		case 's':
			++y;
			if (y >= n)
			{
				y = n - 1;
			}
			break;
		case 'd':
			++x;
			if (x >= n)
			{
				x = n - 1;
			}
		}
		print(n, x, y); // Print current state
		std::cout << "\n";
	}
	
	return 0;
}
