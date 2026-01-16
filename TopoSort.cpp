#include <queue>

queue<int> q;
vector<int> answer;

void topoSort(int *head, int *next, int *to, int *inDegree ) {
	while (!q.empty()) {
		int nowPoint = q.front();
		answer.push_back(nowPoint);
		q.pop();
		for (int edge = head[nowPoint]; edge != 0; edge = next[edge]) {
			inDegree[to[edge]]--;
			if (inDegree[to[edge]] == 0) {
				q.push(to[edge]);
			}
		}
	}
}


void t5() {
	cout << "开始建图，该图顶点从1开始" << endl;
	int n, m;
	cout << "请输入该图的点数：";
	cin >> n;
	cout << "请输入该图的边数：";
	cin >> m;
	//链式前向星
	int *head = new int[n + 1]();
	int *next = new int[m + 1]();
	int *to = new int[m + 1]();
	int *inDegree = new int[n + 1]();
	int count = 1;
	cout << "请开始输入边，格式为： 顶点 终点" << endl;
	for (int i = 0; i < m; i++) {
		cout << "请输入第" << i + 1 << "条边:";
		int start, end;
		cin >> start;
		cin >> end;
		//建图
		next[count] = head[start];
		head[start] = count;
		to[count++] = end;
		inDegree[end]++;
	}
	for (int i = 1; i < n + 1; i++) {
		if (inDegree[i] == 0) {
			q.push(i);
		}
	}
	topoSort(head, next, to, inDegree);
	if (answer.size() == n) {
		cout << "该图的拓扑排序为：";
		for (int i : answer) {
			cout << i << " " ;
		}
		cout << endl;
	} else {
		cout << "该图无法拓扑排序，检查您的图是否成环" << endl;
	}
	delete[] head;
	delete[] next;
	delete[] to;
}