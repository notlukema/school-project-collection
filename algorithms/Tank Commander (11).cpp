/*
题目描述:
在硝烟弥漫的战场上，有若干辆坦克正在准备开往前线。你作为坦克指挥官，需要下达指令让坦克处于最佳阵型再前往作战。已知所有坦克呈一字纵队排列。有如下指令描述：

1、ADD name power defense。添加一辆代号为name，攻击力为power，防御力为defense的坦克在队伍最后。如ADD A 500 1000表示添加代号为A，攻击力为500，防御力为1000的坦克在队伍最后。

2、SELECT name。选取队伍中的某辆坦克到队伍的最前面（被选取的坦克一定在队伍中）。如SELECT B表示让队伍中的坦克B在队伍的最前面。

3、LEAVE name。让队伍中的某辆坦克离开队伍（要离开的坦克一定在队伍中）。如LEAVE C表示让坦克C离队。

4、PROMOTE name power defense。让队伍中的某辆坦克升级。如PROMOTE D 1000 2000表示让队伍中的坦克D攻击力升级为1000，防御力升级为2000。

5、ORDER。所有的坦克按攻击力由低到高排序（低的靠前），如果攻击力相同，则按防御力排序，如果防御力也相同，则按坦克代号的字典序排列。

注意：代号是由大写字母组成的字符串，所有坦克的代号是相互不同的。攻击力和防御力均是正整数。
(字典序定义为：用于比较两个字符串的先后排列关系，取决于两个字符串从左到右第一个不同字符的ASCII值的大小关系。如，FILE与FIGHT，从左到右首个不同的字母分别为L和G，而L>G，因此二者的排序关系为FILE>FIGHT。)

输入描述:
输入第一行为指令个数n。之后的n行中每行为一条指令。
坦克代号的字符串长度最大为20。
坦克的攻击力和防御力均为整型范围内的正整数。
1≤n≤1000。

输出描述:
输出最终的坦克序列，每辆坦克一行，每行为代号、攻击力和防御力，用空格隔开。

样例输入:
8
ADD RHINO 500 800
ADD IFV 350 400
ADD GRIZZLY 350 600
ADD APOCALYPSE 800 1600
ORDER
PROMOTE IFV 600 1000
SELECT GRIZZLY
LEAVE RHINO

样例输出:
GRIZZLY 350 600
IFV 600 1000
APOCALYPSE 800 1600

注释:
image.png
*/

#include <iostream>
#include <string>
#include <vector>

// Tank representation
struct Tank
{
	std::string name;
	int power;
	int defense;
	Tank(const std::string& name, int power, int defense) : name(name), power(power), defense(defense) // Base constructor
	{}
};

// Find the corresponding index of the tank with a certain name
int find(const std::vector<Tank>& tanks, std::string name)
{
	for (size_t i = 0; i < tanks.size(); ++i)
	{
		if (tanks[i].name == name) // Same name?
		{
			return i;
		}
	}
	return -1;
}

// If tank A ranks higher than tank B
bool greaterThan(Tank& a, Tank& b) // Could mark as inline
{
	return (a.power == b.power) ? a.defense > b.defense : a.power > b.power; // Test against power; if same power, test against defense
}

int main()
{
	// Recieve input
	int n;
	std::cin >> n;
	
	// Initialize array
	std::vector<Tank> tanks;
	
	for (int i = 0; i < n; ++i)
	{
		// Get next command
		std::string cmd;
		std::cin >> cmd;
		if (cmd == "ADD")
		{
			// Get parameters
			std::string name;
			int power, defense;
			std::cin >> name >> power >> defense;
			tanks.push_back(Tank(name, power, defense)); // Add new tank
		}
		if (cmd == "SELECT")
		{
			// Get parameter (name)
			std::string name;
			std::cin >> name;
			int i = find(tanks, name); // Find tank
			if (i < 1) // Not found?
			{
				// Note: i == 0 means it's already at the front so also skip
				continue;
			}
			
			// Move tank to front
			Tank t = tanks[i];
			tanks.erase(tanks.begin() + i);
			tanks.insert(tanks.begin(), t);
		}
		if (cmd == "LEAVE")
		{
			// Get parameter
			std::string name;
			std::cin >> name;
			int i = find(tanks, name); // Find tank
			if (i < 0) // Not found?
			{
				continue;
			}
			
			// Remove tank from array
			tanks.erase(tanks.begin() + i);
		}
		if (cmd == "PROMOTE")
		{
			// Get parameters
			std::string name;
			int power, defense;
			std::cin >> name >> power >> defense;
			int i = find(tanks, name); // Find tank
			if (i < 0) // Not found?
			{
				continue;
			}
			
			// Set new parameters
			tanks[i].power = power;
			tanks[i].defense = defense;
		}
		if (cmd == "ORDER")
		{
			// Insertion sort
			for (size_t i = 1; i < tanks.size(); ++i)
			{
				// Push larger values to the right and "insert"
				size_t j = i;
				while (j > 0 && greaterThan(tanks[j - 1], tanks[j]))
				{
					Tank t = tanks[j];
					tanks[j] = tanks[j - 1];
					tanks[j - 1] = t;
					--j;
				}
			}
		}
	}
	
	// Print all the tanks
	for (Tank& t : tanks)
	{
		std::cout << t.name << " " << t.power << " " << t.defense << "\n";
	}
	
	return 0;
}
