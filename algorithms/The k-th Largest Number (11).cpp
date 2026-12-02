/*
题目描述:
给定一个数组，进行q次询问，每次求第k大元素（重复元素也记入）。

输入描述:
第一行两个正整数n和q，代表数组大小和询问次数（1 <= n, q <= 100）
第二行n个整数，代表数组元素（在int范围内）
第三行q个整数，代表k（1 <= k <= n）

输出描述:
一行q个整数代表答案，用空格隔开。

样例输入:
5 2
4 1 7 5 7
2 3

样例输出:
7 5
*/

#include <iostream>

// No std::sort today
// Very simple c array sorter from largest to smallest
void sort(int* arr, int size)
{
	// Insertion sort
	for (int i = 1; i < size; ++i)
	{
		// Push smaller values to the right and "insert"
		int j = i;
		while (j > 0 && arr[j - 1] < arr[j])
		{
			int t = arr[j];
			arr[j] = arr[j - 1];
			arr[j - 1] = t;
			--j;
		}
	}
}

int main()
{
	// Recieve inputs
	int n, q;
	std::cin >> n >> q;
	
	int* arr = new int[n];
	int* want = new int[q];
	
	for (int i = 0; i < n; ++i) // Array
	{
		std::cin >> arr[i];
	}
	for (int i = 0; i < q; ++i) // Values to find
	{
		std::cin >> want[i];
	}
	
	// Easy sort
	sort(arr, n);
	
	// Print wanted values
	for (int i = 0; i < q; ++i)
	{
		// Sorted means the i-th member of the array is equal to the (k+1)th largest value
		std::cout << arr[want[i] - 1] << " ";
	}
	
	// Cleanup
	delete[] arr;
	delete[] want;
	
	return 0;
}
