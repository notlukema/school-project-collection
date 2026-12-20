/*
题目描述:
有N种类型的短棒，第i种短棒长度为a_i，武力值为b_i，数量无限。这些短棒可以多个粘到一起成为长一些的棒。普通情况下，长度为A的棒和长度为B的棒组成一个长度为A+B的棒，此时
长度为A+B的棒的武力值 = 长度为A的棒的武力值 + 长度为B的棒的武力值
但是，如果A与B的长度相等，则其武力值还要再增加233（因为这样它比较像双节棍，然后忍不住哼哼哈兮，引得大家233）。也就是说，若用两个长度为K的棒，组成一个长度为2K的棒，此时，
长度为2K的棒的武力值 = 长度为K的棒的武力值*2 + 233。
现在，已知需要一根长M的棒，且要求武力值最大化。那么请问这根棒最大的武力值是多少？

输入描述:
第一行输入两个数N，M。 
第二行为N个整数a_i，表示每种短棒的长度。 
第三行为N个整数b_i，表示每种短棒的武力值。
输入数据保证有解。
(0 < N, M, a_i ≤ 1000)
(a_i ≤ M) 
(0 < b_i ≤ 10000)

输出描述:
输出一个整数，表示长M的棒的最大武力值。

样例输入:
3 10
1 2 3
1000 3000 6000

样例输出:
19233

注释:
以下为几种可能的组成方案: 

((2 2) (2 2)) (2) = ((3000*2+233)*2+233) + 3000 = 15699 
((2 2) (2)) (2 2) = ((3000*2+233) + 3000) + (3000*2+233) = 15466 
((2 2) 1) (1 (2 2)) = ((3000*2+233)+1000)*2+233 = 14699 
(2 3) (2 3) = (3000+6000)*2+233 = 18233 
(1 3) (3 3) = (1000+6000)+(6000*2+233) = 19233

容易发现，拼接的顺序，对于最后的武力值也有影响。
*/

#include <iostream>

// We recursively find the best case for every length until we reach the target length
// This is conceptually similar to a binary tree
// But we only calculate based on maximums of lengths, not every possibility

// This works because only the best case can build the best case of a longer length
// (No recursive functions this time)

int main()
{
	// Recieve inputs
	int n, m;
	std::cin >> n >> m;
	
	int* a = new int[n];
	int* b = new int[n];
	for (int i = 0; i < n; ++i)
	{
		std::cin >> a[i];
	}
	for (int i = 0; i < n; ++i)
	{
		std::cin >> b[i];
	}
	
	// Find each the maximum step-by-step 
	int* mpower = new int[m]; // mpower = "Maximum power"
	for (int i = 0; i < m; ++i)
	{
		int max = 0;
		for (int j = 0; j < i; ++j) // Test the combination of each earlier maximum length
		{
			int v = mpower[j] + mpower[i - j - 1] + (2 * j == i - 1 ? 233 : 0); // Power combination plus 233 if it's a double
			if (v > max)
			{
				max = v; // Set maximum (no std::max)
			}
		}
		
		// Also test for the corresponding base lengths
		// We do not need to test for base length combinations because the maximum length combinations earlier already consider the base lengths
		for (int j = 0; j < n; ++j)
		{
			if (a[j] == i + 1) // Corresponding length?
			{
				if (b[j] > max)
				{
					max = b[j]; // Set maximum
				}
			}
		}
		
		// Set maximum of this length
		mpower[i] = max;
	}
	
	// Print maximum of target length
	std::cout << mpower[m - 1];
	
	// Cleanup
	delete[] a;
	delete[] b;
	delete[] mpower;
	return 0;
}
