bool arr[52];

int t1() {
	int answer = 1; //第一张牌朝上
	cout << "纸牌游戏的答案为：" << 1 << " ";
	//true->正面朝上
	for (int i = 0; i < 52; i++) { //都正面朝上
		arr[i] = true;
	}
	for (int i = 2; i <= 52; i++) {  // 模拟翻牌
		int index = i - 1; //当前开始索引
		for (int j = index; j < 52; j++) {
			if ((j + 1) % i == 0) {
				arr[j] = !arr[j]; //翻牌
			}
		}
		if (arr[index] == true) { //更新答案
			cout << index + 1 << " ";
			answer++;
		}
	}
	cout << "共" << answer << "张牌正面朝上" << endl;
	return 0;
}