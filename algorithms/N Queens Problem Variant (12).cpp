/*
题目描述:
给定一个n*n的棋盘，棋盘中有一些位置有坑，不能放皇后。现在要向棋盘中放入皇后，使得任意两个皇后都不在同一行、同一列或同一条对角线上。问最多能放多少个皇后？

输入描述:
输入的第一行为一个整数n，表示棋盘的大小。
接下来n行，每行n个0或1的整数，如果一个整数为1，表示对应的位置可以放皇后，如果一个整数为0，表示对应的位置不可以放皇后。

输出描述:
输出一个整数，表示最多能放多少个皇后。

样例输入:
4
1 0 0 0
0 1 0 0
0 0 0 1
1 0 0 1

样例输出:
3

注释:
对于20%数据，n=4；
对于90%数据，n<=8；
对于100%数据，n<=13。

本题时间限制1s，内存限制256MB。
*/

#include <iostream>
#include <cstdint>

// A variant of the n-queens problem, we can apply a similar trick here
// We will be searching "every possibility" using rows as a base since queens cannot be placed in the same row to begin with
// Also good thing the data is specified to be <=13 in size so we can apply some tricks

// The caveat here is to also attempt each search without placing a queen in the row
// Otherwise we might unintentionally squeeze out certain possibilities from being tested

// Helper max function to be able to not include <algorithm>
int maxfunc(int a, int b)
{
	return a > b ? a : b;
}

// Recursive search function
// We use uint16_t because it is the smallest data value with more than 13 bits
int search(int r, uint16_t bcols, uint16_t bldiag, uint16_t brdiag, int n, const uint16_t (&board)[13])
{
	if (r >= n) // Out of bounds?
	{
		return 0; // No queens placed
	}
	
	// Try every placeable queen
	int max = 0;
	uint16_t available = board[r] & ~(bcols | bldiag | brdiag); // We use bit masking for more compact data storing
	for (int i = 0; i < n; ++i)
	{
		if (((available >> i) & 1) > 0) // Is this spot available for placing?
		{
			int mask = (1 << i); // Bit mask to mark our current column to prevent future placing
			// One of the benefits to bit masking is that we can apply << and >> to shift the diagonals, which is much easier than incrementing every value in an array
			max = maxfunc(max, 1 + search(r + 1, bcols | mask, (bldiag | mask) << 1, (brdiag | mask) >> 1, n, board)); // Retrieve largest placement count
		}
	}
	
	// Try without placing a queen and return the largest placement count
	return maxfunc(max, search(r + 1, bcols, bldiag << 1, brdiag >> 1, n, board));
}

int main()
{
	// Recieve input
	int n;
	std::cin >> n;
	
	// Build bitwise board
	uint16_t board[13] = { 0 };
	for (int i = 0; i < n * n; ++i)
	{
		int k;
		std::cin >> k;
		if (k > 0)
		{
			board[i / n] |= (1 << (i % n)); // Flip corresponding bit to 1
		}
	}
	
	// Search
	std::cout << search(0, 0, 0, 0, n, board);
	
	return 0;
}
