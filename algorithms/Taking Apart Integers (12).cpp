/*
题目描述:
一个正整数n（n <= 50）可以有多种拆分，使其拆分的一系列正整数之和为n。给出n，请输出所有的拆分方法。注意，对于一个拆分，我们将这一系列数字从大到小排序组成一个“类字符串”。在把这些拆分按照字典序从大到小输出，如样例所示。

输入描述:
第一行一个正整数，表示n。

输出描述:
所有可行的拆分方案，详见样例。

样例输入:
6

样例输出:
6
5 1
4 2
4 1 1
3 3 
3 2 1
3 1 1 1
2 2 2
2 2 1 1
2 1 1 1 1
1 1 1 1 1 1
*/

#include <iostream>
#include <vector>

// Print the current stack of separated numbers
// (We use recursion with a data stack here)
void print(const std::vector<int>& stack)
{
	for (std::size_t i = 1; i < stack.size(); ++i) // i = 1 to skip the first stack element since it's for utility use
	{
		std::cout << stack[i] << " ";
	}
	std::cout << "\n";
}

// Take apart the current number
void takeApart(std::vector<int>& stack, int n)
{
	if (n <= 0) // Is a complete number set formed?
	{
		print(stack); // Print
		return;
	}
	for (int i = 0; i < n; ++i) // Repeat for every number combination up the the number cap (n)
	{
		if (n - i > stack.back()) // Don't print number combinations that aren't in descending order
		{
			continue;
		}
		stack.push_back(n - i); // Add current number to stack
		takeApart(stack, i); // i is the remainder of the number at current
		stack.pop_back(); // Remove current number from stack
	}
}

// Take apart with built in stack setup
void takeApart(int n)
{
	std::vector<int> stack;
	
	// Add the initial number to act as the largest number
	// This is used to prevent number combinations of a non-descending order, but we need the largest number as a catalyst
	stack.push_back(n);
	
	takeApart(stack, n); // Start the recursion
}

int main()
{
	// Recieve input
	int n;
	std::cin >> n;
	
	// Do the stuff
	takeApart(n);
	
	return 0;
}
