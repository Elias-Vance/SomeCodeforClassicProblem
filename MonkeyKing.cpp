#include <iostream>
using namespace std;

class Monkey {
	public:
		int id;
		Monkey *next;
		Monkey *pre;
		Monkey(int i) {
			id = i;
			next = nullptr;
			pre = nullptr;
		}
};


void t3() {
	int n, m = 0;
	cout << "请输入猴子个数：" << endl;
	cin >> m;
	while (m <= 0) {
		cout << "输入不合法，请重新输入猴子的个数" << endl;
		cin >> m;
	}
	if (m == 1) {
		cout << "猴子大王是1号" << endl;
	} else {
		cout << "要数几个数？" << endl;
		cin >> n;
		while (n >= m || n <= 0) {
			cout << "输入不合法，请重新输入要数几个数" << endl;
			cin >> n;
		}
		Monkey *preMonkey = nullptr;
		Monkey *firstMonkey = nullptr; //第一个猴子
		for (int i = 0; i < m - 1; i++) {
			Monkey *newMonkey = new Monkey(i + 1);
			if (preMonkey != nullptr) {
				preMonkey->next = newMonkey;
				newMonkey->pre = preMonkey;
			} else {
				firstMonkey = newMonkey; //第一个猴子
			}
			preMonkey = newMonkey;
		}
		Monkey *newMonkey = new Monkey(m);
		preMonkey->next = newMonkey;
		newMonkey->pre = preMonkey;
		newMonkey->next = firstMonkey;
		firstMonkey->pre = newMonkey; //成环
		int originM = m;
		while (m != 1) {
			for (int i = 1; i < n; i++) { //选猴子出局
				firstMonkey = firstMonkey->next;
			}
			Monkey *deleteMonkey = firstMonkey;
			firstMonkey->pre->next = firstMonkey->next;
			firstMonkey->next->pre = firstMonkey->pre;
			firstMonkey = firstMonkey->next;
			m--;
			delete deleteMonkey;
		}
		cout << "按照" << originM << "个猴子,数" << n << "个数的方法，输出的大王猴子是" << firstMonkey->id << "号" << endl;
	}
}