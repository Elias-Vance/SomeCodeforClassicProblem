#include <iostream>
using namespace std;
#include "PokerGame.cpp"    // 第一道题目 
#include "BuildTree.cpp"    // 第二道题目
#include "MonkeyKing.cpp"   //第三道题目
#include "TXT.cpp" //第四道题目
#include "TopoSort.cpp" //第五道题目

int main() {
	int i, flag = 1;
	while (flag) {
L1:
		printf("\t数据结构课程设计\n");
		printf("\t1:纸牌游戏\n");
		printf("\t2:建立并遍历二叉树\n");
		printf("\t3:猴子选大王\n");
		printf("\t4:文章编辑\n");
		printf("\t5:拓扑排序\n");
		printf("\t0:退出\n");
		printf("\t请选择0--5:");
		while (true) {
			cin >> i;
			if (i >= 0 && i <= 5)
				break;
			else
				cout << "输入错误，";
			cout << "请选择0--5:" << endl;
		}
		switch (i) {
			case 1: {
				t1();
				cout << "--------------------" << endl;
				break;
			}
			case 2: {
				cin.ignore(); // 忽略一个字符，防止读入回车
				t2();
				cout << "--------------------" << endl;
				break;
			}
			case 3: {
				cin.ignore(); // 忽略一个字符，防止读入回车
				t3();
				cout << "--------------------" << endl;
				break;
			}
			case 4: {
				cin.ignore(); // 忽略一个字符，防止读入回车
				t4();
				cout << "--------------------" << endl;
				break;
			}
			case 5: {
				cin.ignore(); // 忽略一个字符，防止读入回车
				t5();
				cout << "--------------------" << endl;
				break;
			}
			case 0: {
				flag = 0;
				break;
			}
		}
	}

	return 0 ;
}
