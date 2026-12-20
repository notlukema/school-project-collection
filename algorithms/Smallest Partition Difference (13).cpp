/*
题目描述:
给定n和L，以及n个整数a[i]。
要求把a[i]分成连续的若干段。对于每一段，假设其和为S，则其代价为(S-L)^2。
整个划分方案的代价定义为每一段代价之和。
求所有划分方案中的最小代价。

输入描述:
第一行两个正整数n和L。
第二行n个整数a[i]。

输出描述:
一个非负整数表示最小代价。

样例输入:
样例输出

注释:
数据规模】
60%的数据，n<=100，L<=1000;
100%的数据，n<=3000，L<=2^20-1，|a[i]|<=100000。
*/

#include <iostream>

// Today I finalled delved into dynamic programming because this assignment has reached that phase
// Previously, I was running off of pure generic programming experience, which was already pretty amazing

// By turning a[i] into a sum of previous elements, we can simplify the formula into:
// dp[i] = min{0<=j<i} (dp[j] + (a[i] - a[j] - L)^2)
// Where dp[i] represents the lowest possible cost for the contiguous sum combinations up to i
// (Basically, the same formula applied to a smaller portion of the array, up until we do the full array)

// We need this because the squares might exceed the integer limit
using ll = long long;

int main()
{
	// Recieve inputs
	int n, L;
	std::cin >> n >> L;
	
	int* a = new int[n + 1];
	a[0] = 0; // Base case 0
	for (int i = 0; i < n; ++i)
	{
		// a[i] is a sum of all previous a[j] (0<j<i) values plus the corresponding input value
		int v;
		std::cin >> v;
		a[i + 1] = a[i] + v;
	}
	
	// We apply the formula here
	ll* dp = new ll[n + 1];
	dp[0] = 0; // Base case 0 (for zero numbers to sum)
	for (int i = 1; i <= n; ++i) // For every dp[i]
	{
		ll min = -1;
		for (int j = 0; j < i; ++j) // Find the minimum of every sum combination using previous minimums
		{
			ll d = a[i] - a[j] - L;
			ll v = dp[j] + d * d;
			if (v < min || min < 0) // Smaller cost?
			{
				min = v;
			}
		}
		dp[i] = min; // Set the minimum
	}
	
	// Print our minimum for the entire array
	std::cout << dp[n];
	
	// Cleanup
	delete[] a;
	delete[] dp;
	return 0;
}
