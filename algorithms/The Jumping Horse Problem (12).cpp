/*
题目描述:
马按中国象棋的规则走，中国象棋半张棋盘如图1所示，棋盘大小为n*m。马自左下角 (0, 0) 向右上角 (n, m) 跳。规定只能往右跳，不准往左跳，不能跳出棋盘，即x坐标只能增大。比如下图所示为一种跳行路线。

小明觉得这道题太简单，所以在棋盘上放了K个己方棋子，马不能跳到己方棋子上，并且己方棋子会绊马脚，保证起点和终点上没有棋子，问此时跳马的路径总数。

image.png

输入描述:
第一个三个整数n, m, K (1< n, m<=15, 0<=K<n*m)
接下来K行每行两个整数，分别表示第k个己方棋子的横坐标和纵坐标

输出描述:
只有一个数：总方案数total。

样例输入:
4 4 1
2 1

样例输出:
1

注释:
对于4*4的棋盘原本有两条路线:
(0,0)->(1,2)->(2,0)->(3,2)->(4,4)
(0,0)->(1,2)->(2,4)->(3,2)->(4,4)

第一条线路中从(2, 0)尝试去(3, 2)被(2,1)绊住了
*/

// NOTE: This is Chinese chess so the horse can be blocked by pieces in its immediate pathway

#include <iostream>

// Today, we exhaust all possibilities

// Used to simplify data transfering
struct dataset
{
	int tx, ty, n, m;
};

// Declare to use before defining
// This function tests a single jump possibility with blockage checks
int possibility(int x, int y, int dx, int dy, const dataset& set, int* board);

// The central possibility recursion function
int possibilities(int x, int y, const dataset& set, int* board)
{
	// Combine the only 4 possible rightward-only horse jump possibility tests
	return possibility(x, y, 1, 2, set, board) + possibility(x, y, 1, -2, set, board) + possibility(x, y, 2, 1, set, board) + possibility(x, y, 2, -1, set, board);
}

// Definition
int possibility(int x, int y, int dx, int dy, const dataset& set, int* board)
{
	// We separate this into an individual function mainly because of the repetitive checks that need to be done
	
	// Get landing location
	int tx = x + dx;
	int ty = y + dy;
	if (tx < 0 || tx >= set.n || ty < 0 || ty >= set.m) // Is the spot out of bounds?
	{
		return 0;
	}
	
	if (board[tx + ty * set.n]) // Is the spot blocked?
	{
		return 0;
	}
	
	// Note: the /2 is a good way to test only the long side of the jump
	if (board[x + (dx / 2) + set.n * (y + dy / 2)]) // Is the jumping process blocked?
	{
		return 0;
	}
	
	if (tx == set.tx && ty == set.ty) // At the target destination?
	{
		return 1;
	}
	
	return possibilities(tx, ty, set, board); // Otherwise attempt all jump possibilities again from the new position
}

int main()
{
	// Recieve input
	int n, m, k;
	std::cin >> n >> m >> k;
	
	// Make up for the extra 0
	++n;
	++m;
	
	// Whichever represents x and the other y doesn't really matter
	// As long as you are consistent with your choice, the results are the same
	// However, the instructions seem to imply that n is x and m is y
	
	// 1d array today
	// Integer in place of boolean but they act the same in our case
	int* board = new int[n * m] {};
	
	// Get board layout
	for (int i = 0; i < k; ++i)
	{
		int x, y;
		std::cin >> x >> y;
		board[x + y * n] = 1;
	}
	
	// Test possibilities
	dataset set = { n - 1, m - 1, n, m };
	std::cout << possibilities(0, 0, set, board);
	
	// Cleanup and exit
	delete[] board;
	return 0;
}
