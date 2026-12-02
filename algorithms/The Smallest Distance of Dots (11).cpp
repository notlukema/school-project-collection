/*
题目描述:
给定一个m×1的矩形（m是正整数），它的四个顶点分别是image.png。
l      在矩形的上横边有p个点，坐标分别为image.png
l      在矩形的下横边有q个点，坐标分别为image.png
其中，image.png均为正整数，且满足：
image.png
任意的image.png可以组成一个点对，请找出所有点对中距离最短的，输出这个最短距离。
提示：

image.png

输入描述:
第一行为3个整数，用空格隔开，分别为m,p,q。
第二行为p个整数，用空格隔开，分别表示为image.png。
第三行为q个整数，用空格隔开，分别表示为image.png。

输出描述:
一个浮点数，表示点对的最短距离，要求按照四舍五入保留2位小数。

样例输入:
样例1输入：
3 1 1
1
1

样例2输入：
8 2 2
1 4
2 7

样例输出:
样例1输出：
1.00

样例2输出：
1.41

注释:
样例1解释：
image.png

样例2解释：
image.png

【数据范围】
1≤m≤1e9，1≤p,q≤1e6，ai,bi均为整数，0≤ai,bi<m
对于30%的数据，1≤p,q≤100
对于60%的数据，1≤p,q≤10000
对于100%的数据，1≤p,q≤1e6
*/

// NOTE:
// This is literally the exact same thing as "Minimum Distance of Points on Lines (Special)"
// Seems there was a reuse of special assignments as normal assignments

#include <iostream>
#include <iomanip>
#include <cmath> // C++ version of math.h

// The instructions provides us with a formula for distance, so let's get that over with first
double distance(double x1, double x2)
{
	// Which point is on y=1 and the other on y=0 is not important, since the distance will be the same regardless
	return std::sqrt((x2 - x1) * (x2 - x1) + 1.0);
}

int main()
{
	// Recieve input first
	int m, p, q;
	std::cin >> m >> p >> q;
	
	// In reality, m has no play in our algorithm here because the inputs already conform to it as a maximum value
	
	// Create arrays (no need to use vectors and stuff here)
	int* parr = new int[p];
	int* qarr = new int[q];
	
	// Receive array input
	for (int i = 0; i < p; i++)
	{
		std::cin >> parr[i];
	}
	for (int i = 0; i < q; i++)
	{
		std::cin >> qarr[i];
	}
	
	// Since we will be dealing with a massive amount of points, we cannot test each point individually with every other point
	// (Speed is critical here)
	// Instead, we will rely on the fact that y is constant, meaning we only need to test the distance between x coordinates
	
	// In practice, only the two points to the immediate left and right are the closest to any single point
	// Which means we only need to test these distances to find our overall smallest distance
	// Which also means that we are able to encompass all possibilities of having the smallest distance by progressively stepping through the nearest points to each other
	// (Note that the points are inputted in a constantly increasing manner)
	int pi = 0;
	int qi = 0;
	int mindx = -1; // Negative means empty
	int minp = 0;
	int minq = 0;
	
	// Since we step the point with a smaller x, if any point reaches the end, it means there are no more points that are closer
	while (pi < p && qi < q)
	{
		// Find x distance
		int x1 = parr[pi];
		int x2 = qarr[qi];
		int dx = std::abs(x1 - x2);
		
		// Record if the x distance is smaller
		if (dx < mindx || mindx < 0)
		{
			mindx = dx;
			minp = pi;
			minq = qi;
		}
		
		// Step the point with a smaller x
		if (x1 < x2)
		{
			pi++;
		}
		else
		{
			qi++;
		}
	}
	
	// Due to the nature of the input, we can safely assume there is always a result (mindx does not equal -1)
	// In that case, calculate the true distance and print with two decimals
	double dis = distance(parr[minp], qarr[minq]);
	std::cout << std::fixed << std::setprecision(2) << dis;
	
	// Cleanup despite the program ending
	delete parr;
	delete qarr;
	
	return 0;
}
