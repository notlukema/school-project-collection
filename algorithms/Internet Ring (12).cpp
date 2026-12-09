/*
题目描述:
本题首先需要输入一批操作命令来构建一个环形网络，例如图1展示了执行样例输入各操作命令后环形网络的构建情况，然后输入一个指定网络节点的标识，请问从网络接入点到指定的网络节点中间所经过的网络节点列表，以及总的网络传输延迟？
一个环形网络包含多个网络节点，相邻的网络节点之间只能按顺时针方向进行单向的信号传输。每个网络节点具有两个属性，一是每个节点具有唯一的“网络标识”，由6个小写字母组成；二是信号经过每个节点时，会有一定的“传输延迟”，由一个正整数表示。初始时环形网络为空。
对于一个环形网络，我们定义了如下5种操作命令：
1)      添加（Append）：如果网络为空，添加一个节点并将其作为接入点；否则在当前接入点所在的网络节点“逆时针”方向添加一个相邻的节点，并保持接入点位置不变。如命令“Append 1 nameaa”表示添加一个传输延迟为1，网络标识为“nameaa”的节点。
2)      剔除（Eliminate）：以接入点所在的网络节点为1开始朝顺时针方向计数，每计到第m个节点就将其从当前网络中剔除，然后由下一个节点重新计数，直至剔除出n个网络节点为止（n小于网络中节点的数量）。若剔除的网络节点为接入点，则将顺时针方向的下一个网络节点设为接入点。如“Eliminate m n”表示剔除计数为m的n个网络节点。
3)      移动（Move）：将接入点朝顺时针或者逆时针方向移动r个节点，r是一个正整数。如“Move 0 3”表示将接入点按顺时针方向移动3个节点。其中第一个数字“0”表示移动方向，0表示顺时针方向（1表示逆时针方向）；第二个数字“3”表示移动的节点数目。
4)      排序（Sort）：将环形网络中网络节点按传输延迟由小到大排序，若传输延迟相同，则按节点网络标识的字典序排列。新的接入点仍指向排序前的网络节点。
5)      删除（Delete）：从环形网络中删除一个指定网络标识的节点。当指定网络标识的节点不存在时，则不执行任何操作；当删除的节点为接入点时，则将接入点顺时针方向第一个节点作为新的接入点；当删除网络中剩余的最后一个节点时，则把接入点置空。如“Delete namebb”表示删除环形网络中网络标识为“namebb”的网络节点。
注意：所有网络节点的网络标识都不相同，但网络传输延迟可以相同。

输入描述:
第一行一个整数T，表示命令数量。( 1 <= T <= 1000)
接下来的T行，每行输入一个命令。
最后一行输入一个网络标识id，表示需要查询的网络节点。

输出描述:
输出一行或者多行。如果最终环形网络为空或指定查询网络标识对应的节点不在环形网络中，则输出“-1”；如果查询的节点就是接入点，则输出“0”；否则按序输出接入点到指定网络标识节点之间经过网络节点的网络标识列表（每行输出一条），以及总的传输延迟。

样例输入:
8
Append 1 nameaa
Append 3 bbbbbb
Append 5 aabbcc
Append 4 abcdef
Sort
Eliminate 2 1
Move 0 1
Delete nameaa
aabbcc

样例输出:
abcdef
4

注释:
对于50%的数据，没有sort操作
Snipaste_2019-01-14_21-04-25.jpg
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// Helper datastructure
struct server
{
	int delay;
	std::string name;
	
	// Constructor
	server(int delay, std::string name) : delay(delay), name(name)
	{}
};

// Used for diagnostics and debugging
void print(int current, std::vector<server>& servers)
{
	std::cout << "\n\n" << current << "\n";
	for (server& s : servers)
	{
		std::cout << "[" << s.name << ", " << s.delay << "]\n";
	}
	std::cout << "\n\n";
}

int main()
{
	// Recieve input
	int n;
	std::cin >> n;
	
	// Initialize
	int current = 0;
	std::vector<server> servers;
	
	// Parse every command
	for (int i = 0; i < n; ++i)
	{
		// Get command name
		std::string cmd;
		std::cin >> cmd;
		if (cmd == "Append")
		{
			int delay;
			std::string name;
			std::cin >> delay >> name;
			if (servers.empty()) // What if the list is empty?
			{
				servers.push_back(server(delay, name));
				current = 0;
			}
			else
			{
				// Place in front of current server
				servers.insert(servers.begin() + current, server(delay, name));
				++current;
			}
			continue;
		}
		if (cmd == "Eliminate")
		{
			int m, n;
			std::cin >> m >> n;
			// Starting from the current server...
			int pointer = current;
			for (int j = 0; j < n; ++j) // Repeat n times
			{
				// Jump to next server to erase
				pointer = (pointer + m - 1) % (int)servers.size();
				servers.erase(servers.begin() + pointer); // Erase
				if (pointer < current) // Correct current server pointer if needed
				{
					--current;
				}
				// Refresh pointers to servers
				pointer %= (int)servers.size();
				current %= (int)servers.size();
			}
			continue;
		}
		if (cmd == "Move")
		{
			int n, r;
			std::cin >> n >> r;
			current = (current - (n * 2 - 1) * r) % (int)servers.size(); // Simplest command (move pointer)
			continue;
		}
		if (cmd == "Sort")
		{
			// Don't apply to empty lists
			if (servers.empty())
			{
				continue;
			}
			// Save the current server's name in order to locate the new pointer after sorting
			std::string name = servers[current].name;
			std::sort(servers.begin(), servers.end(), [](server& a, server& b) { // Sort
				return a.delay == b.delay ? a.name < b.name : a.delay < b.delay;
			});
			// Find the new pointer of the current server
			for (unsigned int i = 0; i < servers.size(); ++i)
			{
				if (servers[i].name == name)
				{
					current = i;
					break;
				}
			}
			continue;
		}
		if (cmd == "Delete")
		{
			std::string name;
			std::cin >> name;
			for (unsigned int i = 0; i < servers.size(); ++i)
			{
				if (servers[i].name == name) // Locate server with corresponding name
				{
					// Remove and correct current server pointer
					servers.erase(servers.begin() + i);
					if ((int)i < current)
					{
						--current;
					}
					if (servers.empty())
					{
						current = 0;
					}
					else
					{
						current %= (int)servers.size();
					}
					break;
				}
			}
			continue;
		}
	}
	
	// Recieve input 2
	std::string name;
	std::cin >> name;
	
	// Search for corresponding name
	std::vector<std::string> names;
	int total = 0;
	for (unsigned int i = 0; i < servers.size(); ++i)
	{
		int j = (current + i) % servers.size(); // Loop every element with the current server as a base
		if (servers[j].name == name) // Data print if target server is found
		{
			for (std::string& na : names)
			{
				std::cout << na << "\n";
			}
			std::cout << total;
			return 0; // Return to not print the "-1"
		}
		else
		{
			// Record servers on the pathway to the target server
			names.push_back(servers[j].name);
			total += servers[j].delay;
		}
	}
	
	// Server not found?
	std::cout << "-1";
	
	return 0;
}
