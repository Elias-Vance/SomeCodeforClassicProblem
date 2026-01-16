#include <queue>
#include <string>
#include <cctype>

// 二叉树结点
class TreeNode {
	public:
		char data;
		TreeNode *left;
		TreeNode *right;
		TreeNode(char val) : data(val), left(nullptr), right(nullptr) {}
};

// 辅助函数：从括号字符串 s 中从索引 pos 开始解析
TreeNode *parseTree(const string &s, int &pos) {
	// 跳过空格
	while (pos < s.size() && isspace(s[pos])) {
		pos++;
	}
	// 递归退出条件
	if (pos >= s.size() || s[pos] == ',' || s[pos] == ')') {
		return nullptr;
	}

	// 读取节点值
	char ch = s[pos];
	pos++; // 移动到下一个字符

	TreeNode *node = new TreeNode(ch);

	// 检查是否有子树
	if (pos < s.size() && s[pos] == '(') {
		pos++; // 跳过 '('

		// 递归解析左子树
		node->left = parseTree(s, pos);

		// 跳过逗号 ','
		if (pos < s.size() && s[pos] == ',') {
			pos++;
		}

		// 递归解析右子树
		node->right = parseTree(s, pos);

		// 跳过 ')'
		if (pos < s.size() && s[pos] == ')') {
			pos++;
		}
	}

	return node;
}

// 构建树的主函数
TreeNode *buildTree(const string &s) {
	if (s.empty())
		return nullptr;
	int pos = 0;
	return parseTree(s, pos);
}

// 先序遍历
void preorder(TreeNode *root) {
	if (root == NULL)
		return;
	cout << root->data << " ";
	preorder(root->left);
	preorder(root->right);
}

// 中序遍历
void inorder(TreeNode *root) {
	if (root == NULL)
		return;
	inorder(root->left);
	cout << root->data << " ";
	inorder(root->right);
}

// 后序遍历
void postorder(TreeNode *root) {
	if (root == NULL)
		return;
	postorder(root->left);
	postorder(root->right);
	cout << root->data << " ";
}

// 层序遍历
void levelOrder(TreeNode *root) {
	if (root == NULL)
		return;
	queue<TreeNode *> q;
	q.push(root);
	while (!q.empty()) {
		TreeNode *node = q.front();
		q.pop();
		cout << node->data << " ";
		if (node->left != NULL)
			q.push(node->left);
		if (node->right != NULL)
			q.push(node->right);
	}
}


// 程序入口
void t2() {
	string input;
	cout << "请输入二叉树的括号表示（例如 A(B(D,E),C(,G))）：";
	getline(cin, input);

	TreeNode *root = buildTree(input);

	cout << "\n先序遍历: ";
	preorder(root);
	cout << "\n中序遍历: ";
	inorder(root);
	cout << "\n后序遍历: ";
	postorder(root);
	cout << "\n层序遍历: ";
	levelOrder(root);
	cout << endl;
}

