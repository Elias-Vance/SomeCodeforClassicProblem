#include <cstring>
#include <cctype>

const int MAX_LINES = 100;   // 最多100行
const int MAX_COLS  = 81;    // 每行最多80字符 + '\0'

char article[MAX_LINES][MAX_COLS];  // 静态存储
int lineCount = 0;                  // 实际行数

// 输入一页文字（以空行结束）
void inputArticle() {
	cout << "请输入文章（每行最多80字符，输入空行结束）：" << endl;
	char buffer[MAX_COLS];
	lineCount = 0;

	while (lineCount < MAX_LINES) {
		if (!cin.getline(buffer, MAX_COLS)) {
			break; // EOF 或错误
		}

		// 检查是否为空行（仅回车，长度为0）
		if (strlen(buffer) == 0) {
			break;
		}

		// 安全复制（getline 已保证不超80）
		strcpy(article[lineCount], buffer);
		lineCount++;
	}
}

// 输出文章（分行输出）
void outputArticle() {
	for (int i = 0; i < lineCount; i++) {
		if (strlen(article[i]) != 0) {
			cout << article[i] << endl;
		}
	}
}

// 统计字母、数字、空格、总字数
void countChars(int &letters, int &digits, int &spaces, int &total) {
	letters = digits = spaces = total = 0;
	for (int i = 0; i < lineCount; i++) {
		for (int j = 0; article[i][j] != '\0'; j++) {
			char c = article[i][j];
			total++;
			if (isalpha(c)) {
				letters++;
			} else if (isdigit(c)) {
				digits++;
			} else if (c == ' ') {
				spaces++;
			}
		}
	}
}

//计算出现的字符串
int countSubstring(const char *pattern) {
	if (pattern == nullptr || strlen(pattern) == 0)
		return 0;
	int total = 0;
	size_t patLen = strlen(pattern);

	for (int i = 0; i < lineCount; i++) {
		const char *s = article[i];
		size_t len = strlen(s);
		if (patLen <= len) {//只有长度合格时才会删，否则根本没有这个子串
			for (size_t j = 0; j <= len - patLen; j++) {
				if (strncmp(s + j, pattern, patLen) == 0) {
					total++;
				}
			}
		}
	}
	return total;
}

// 删除所有出现的子串
void deleteSubstring(const char *pattern) {
	if (pattern == nullptr || strlen(pattern) == 0)
		return;
	size_t patLen = strlen(pattern);

	for (int i = 0; i < lineCount; i++) {
		char *line = article[i];
		size_t lineLen = strlen(line);
		size_t writePos = 0;
		size_t readPos = 0;
		if (lineLen <= strlen(line)) { //只有长度合格时才会删，否则根本没有这个子串
			while (readPos <= lineLen) {
				// 检查从 readPos 开始是否匹配 pattern
				if (strncmp(line + readPos, pattern, patLen) == 0) {
					readPos += patLen; // 跳过（删除）
				} else {
					line[writePos++] = line[readPos++];
				}
			}
			line[writePos] = '\0'; // 结尾补 \0
		}
	}
}

// 入口
void t4() {
	inputArticle();

	cout << "\n--- 原文 ---" << endl;
	outputArticle();

	int letters, digits, spaces, total;
	countChars(letters, digits, spaces, total);

	cout << "\n全部字母数: " << letters << endl;
	cout << "数字个数: " << digits << endl;
	cout << "空格个数: " << spaces << endl;
	cout << "文章总字数: " << total << endl;

	char target[MAX_COLS];
	cout << "\n请输入要统计出现次数的字符串: ";
	cin.getline(target, MAX_COLS); // 支持含空格的字符串

	int occur = countSubstring(target);
	cout << "字符串 \"" << target << "\" 出现了 " << occur << " 次。" << endl;
	cout << "请输入要删除的字符串：";
	cin.getline(target, MAX_COLS);
	cout << "\n现在将删除所有 \"" << target << "\" 子串..." << endl;
	deleteSubstring(target);

	cout << "\n--- 删除后的文章 ---" << endl;
	outputArticle();
}