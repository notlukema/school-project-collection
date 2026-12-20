/*
题目描述:
强大的kAc建立了强大的帝国，但人民深受其学霸及23文化的压迫，于是勇敢的高达决心反抗。
高达能远程发飞弹打击，他先后对着城市开了n发，第i个飞弹高度为hi。然而kAc帝国也有一门炮可以拦截高达发射的飞弹，虽然拦截成功率为100%，但由于技术问题，这门炮每次只能拦截比上一次高度相同或更高的飞弹（第一次可以拦截任意飞弹）。玛德go负责此次拦截，他刚算好拦截方案又接到了上级的任务：一些给定的飞弹由于杀伤力大必须拦截。玛德go显然已经不屑于解决这种问题了，他显然要做一些更有意义的事情。于是这问题就交给了你，在打掉指定飞弹的前提下打掉最多飞弹。

输入描述:
第一行一个数n，第二行n个数，依次表示飞来的飞弹高度。
第三行一个数m，表示必须拦截的飞弹个数（m可为0，此时不存在第四行），第四行m个数表示这些飞弹的编号（0到n-1），并且保证单调递增，保证存在至少一种打击方案。

输出描述:
一个数表示最多打掉的飞弹。

样例输入:
5
2 4 3 4 5
2
1 3

样例输出:
4

注释:
数据规模和约定
30%的数据n<=10
70%的数据n<=100
100%的数据n<=1000，m<=100
飞弹的高度在int表示范围内
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>

// Classic longest non-decreasing subsequence
int lnds(const std::vector<int>& h, int lower, int upper)
{
	std::vector<int> f;  // f[k] = smallest tail of a non-decreasing subseq of length k+1
	for (int x : h)
	{
		if (x < lower || x > upper)
		{
			continue;
		}
		auto it = std::upper_bound(f.begin(), f.end(), x);  // first f[p] > x
		if (it == f.end())
		{
			f.push_back(x); // x extends the longest subsequence
		}
		else
		{
			*it = x; // x is a better (smaller) tail for that length
		}
	}
	return (int)f.size();
}

// Grab the biggest and smallest numbers
int int_max = std::numeric_limits<int>::max();
int int_min = std::numeric_limits<int>::min();

int main()
{
	// Recieve inputs
	int n;
	std::cin >> n;
	std::vector<int> heights(n);
	for (int i = 0; i < n; ++i)
	{
		std::cin >> heights[i];
	}
	
	int m;
	std::cin >> m;
	int* ids = new int[m];
	for (int i = 0; i < m; ++i)
	{
		std::cin >> ids[i];
	}
	
	// Quite troublesome that the heights are seperated
	int total = 0;
	if (m > 0)
	{
		total += m; // Add the in-between values
		if (ids[0] > 0) // The first section
		{
			std::vector<int> seg(heights.begin(), heights.begin() + ids[0]);
			total += lnds(seg, int_min, heights[ids[0]]);
		}
		for (int i = 1; i < m; ++i) // All in-between sections
		{
			// Skip the in-between value itself
			std::vector<int> seg(heights.begin() + ids[i - 1] + 1, heights.begin() + ids[i]);
			total += lnds(seg, heights[ids[i - 1]], heights[ids[i]]);
		}
		if (ids[m - 1] < n - 1) // Last section
		{
			// Skip the in-between value itself
			std::vector<int> seg(heights.begin() + ids[m - 1] + 1, heights.end());
			total += lnds(seg, heights[ids[m - 1]], int_max);
		}
	}
	else
	{
		total = lnds(heights, int_min, int_max); // No in-betweens
	}
	
	// Print
	std::cout << total;
	
	// Cleanup
	delete[] ids;
	return 0;
}
