#include <iostream>

using namespace std;

struct Node {
	int key;
	int height;
	Node* left;
	Node* right;

	Node(int value) {
		key = value;
		height = 1;
		left = nullptr;
		right = nullptr;
	}
};

int maxInt(int a, int b) {
	if (a > b) {
		return a;
	}

	return b;
}

int getHeight(Node* root) {
	if (root == nullptr) {
		return 0;
	}

	return root->height;
}

void updateHeight(Node* root) {
	if (root != nullptr) {
		root->height = 1 + maxInt(getHeight(root->left), getHeight(root->right));
	}
}

int getBalance(Node* root) {
	if (root == nullptr) {
		return 0;
	}

	return getHeight(root->left) - getHeight(root->right);
}

Node* rotateRight(Node* y) {
	Node* x = y->left;
	Node* temp = x->right;

	x->right = y;
	y->left = temp;

	updateHeight(y);
	updateHeight(x);

	return x;
}

Node* rotateLeft(Node* x) {
	Node* y = x->right;
	Node* temp = y->left;

	y->left = x;
	x->right = temp;

	updateHeight(x);
	updateHeight(y);

	return y;
}

Node* rebalance(Node* root) {
	if (root == nullptr) {
		return nullptr;
	}

	updateHeight(root);

	int balance = getBalance(root);

	if (balance > 1) {
		if (getBalance(root->left) < 0) {
			root->left = rotateLeft(root->left);
		}

		return rotateRight(root);
	}

	if (balance < -1) {
		if (getBalance(root->right) > 0) {
			root->right = rotateRight(root->right);
		}

		return rotateLeft(root);
	}

	return root;
}

// 111 creating the foundation of the binary tree 111
void createRoot(Node*& root, int input) {
	if (root != nullptr) {
		cout << "Root already exists!!!" << endl;
		return;
	}

	root = new Node(input);

	cout << "Good, root was created. Thank you. It's: " << root->key << endl;
}

// 222 add an additional element 222
Node* addElement(Node* root, int input, bool& inserted) {
	if (root == nullptr) {
		inserted = true;
		return new Node(input);
	}

	if (input < root->key) {
		root->left = addElement(root->left, input, inserted);
	}
	else if (input > root->key) {
		root->right = addElement(root->right, input, inserted);
	}
	else {
		inserted = false;
		return root;
	}

	return rebalance(root);
}

void addElement(Node*& root, int input) {
	if (root == nullptr) {
		cout << "Tree is empty. Create the root first." << endl;
		return;
	}

	bool inserted = false;

	root = addElement(root, input, inserted);

	if (inserted) {
		cout << "Value " << input << " was added successfully." << endl;
	}
	else {
		cout << "Value already exists. Duplicates are not allowed." << endl;
	}
}

// 333 destroys tree || just does nothing if empty so that it wouldnt crash 333
void destroyTree(Node*& root) {
	if (root == nullptr) {
		return;
	}
	destroyTree(root->left);
	destroyTree(root->right);
	delete root;
	root = nullptr;
}

// 444 counts all the elements in the tree 444
int countElements(Node* root) {
	if (root == nullptr) {
		return 0;
	}

	return 1 + countElements(root->left) + countElements(root->right);
}

// 555 search method for mah key 555
bool wheresMyKeys(Node* root, int input) {
	Node* current = root;

	while (current != nullptr) {
		if (input == current->key) {
			cout << "Your found key is: " << current->key << endl;
			return true;
		}
		else if (input < current->key) {
			current = current->left;
		}
		else {
			current = current->right;
		}
	}

	return false;
}

// 666 Method to check if the tree is all in order 666
bool isCorrectStructure(Node* root, Node* minNode, Node* maxNode) {
	if (root == nullptr) {
		return true;
	}

	if (minNode != nullptr && root->key <= minNode->key) {
		return false;
	}

	if (maxNode != nullptr && root->key >= maxNode->key) {
		return false;
	}

	return isCorrectStructure(root->left, minNode, root) &&
		isCorrectStructure(root->right, root, maxNode);
}

int checkTreeHeight(Node* root) {
	if (root == nullptr) {
		return 0;
	}

	int leftHeight = checkTreeHeight(root->left);

	if (leftHeight == -1) {
		return -1;
	}

	int rightHeight = checkTreeHeight(root->right);

	if (rightHeight == -1) {
		return -1;
	}

	int difference = leftHeight - rightHeight;

	if (difference > 1 || difference < -1) {
		return -1;
	}

	int expectedHeight = 1 + maxInt(leftHeight, rightHeight);

	if (root->height != expectedHeight) {
		return -1;
	}

	return expectedHeight;
}

bool isCorrectStructure(Node* root) {
	bool correctBST = isCorrectStructure(root, nullptr, nullptr);
	bool correctAVL = checkTreeHeight(root) != -1;

	return correctBST && correctAVL;
}

// 777 Preorder traversal 777
void printPreorder(Node* root) {
	if (root == nullptr) {
		return;
	}

	cout << root->key << " ";
	printPreorder(root->left);
	printPreorder(root->right);
}

// 888 Inorder traversal 888
void printInorder(Node* root) {
	if (root == nullptr) {
		return;
	}

	printInorder(root->left);
	cout << root->key << " ";
	printInorder(root->right);
}

// 999 Postorder traversal 999
void printPostorder(Node* root) {
	if (root == nullptr) {
		return;
	}

	printPostorder(root->left);
	printPostorder(root->right);
	cout << root->key << " ";
}

// 000 Methods to delete root + helpers to find smallest node. 000
Node* findSmallest(Node* root) {
	if (root == nullptr) {
		return nullptr;
	}

	while (root->left != nullptr) {
		root = root->left;
	}

	return root;
}

Node* deleteNode(Node* root, int input, bool& deleted) {
	if (root == nullptr) {
		return nullptr;
	}

	if (input < root->key) {
		root->left = deleteNode(root->left, input, deleted);
	}
	else if (input > root->key) {
		root->right = deleteNode(root->right, input, deleted);
	}
	else {
		deleted = true;

		if (root->left == nullptr || root->right == nullptr) {
			Node* child;

			if (root->left != nullptr) {
				child = root->left;
			}
			else {
				child = root->right;
			}

			delete root;
			return child;
		}

		Node* successor = findSmallest(root->right);
		root->key = successor->key;

		bool deletedSuccessor = false;
		root->right = deleteNode(root->right, successor->key, deletedSuccessor);
	}

	return rebalance(root);
}

void deleteRoot(Node*& root) {
	if (root == nullptr) {
		cout << "Tree is empty. There is no root to delete." << endl;
		return;
	}

	if (root->right != nullptr) {
		Node* successor = findSmallest(root->right);

		int oldRootValue = root->key;
		int replacementValue = successor->key;

		root->key = replacementValue;

		bool deleted = false;
		root->right = deleteNode(root->right, replacementValue, deleted);

		root = rebalance(root);

		cout << "Old root " << oldRootValue
			<< " was replaced with smallest right-side value "
			<< replacementValue << "." << endl;

		return;
	}

	Node* oldRoot = root;
	root = root->left;

	delete oldRoot;

	if (root != nullptr) {
		root = rebalance(root);
	}

	cout << "Root was deleted. There was no right subtree, so root was replaced by the left subtree." << endl;
}

int main()
{

	Node* root = nullptr;

	int choice;

	do {
		cout << "\n==============================" << endl;
		cout << "1. Create the root" << endl;
		cout << "2. Add an element" << endl;
		cout << "3. Destroy Tree" << endl;
		cout << "4. Count elements in tree" << endl;
		cout << "5. Search for my key in my tree" << endl;
		cout << "6. Check if Tree structure correct" << endl;
		cout << "7. Traversal Preorder" << endl;
		cout << "8. Traversal Inorder" << endl;
		cout << "9. Traversal Postorder" << endl;
		cout << "10. Delete Root" << endl;
		cout << "0. Exit" << endl;
		cout << "==============================" << endl;

		cin >> choice;
		cout << endl;

		switch (choice) {
		case 1: {
			int input;

			cout << "please insert value for root: " << endl;
			cin >> input;

			createRoot(root, input);

			break;
		}
		case 2: {
			int input;

			cout << "add element: ";
			cin >> input;

			addElement(root, input);

			break;
		}
		case 3:
			destroyTree(root);
			cout << "Tree was destroyed" << endl;
			break;

		case 4:
			if (root == nullptr) {
				cout << "Ain't nothin innit" << endl;
			}
			else {
				cout << "Theres: " << countElements(root) << " elements" << endl;
			}
			break;

		case 5: {
			int input;

			cout << "Enter key to search for: ";
			cin >> input;

			if (wheresMyKeys(root, input)) {
				cout << "Search completed." << endl;
			}
			else {
				cout << "Key was not found." << endl;
			}

			break;
		}

		case 6: {
			if (isCorrectStructure(root)) {
				cout << "Yep, is good" << endl;
			}
			else {
				cout << "Bad, not good" << endl;
			}

			break;
		}

		case 7: 
			if (root == nullptr) {
				cout << "Tree is empty." << endl;
			}
			else {
				cout << "Preorder traversal: ";
				printPreorder(root);
				cout << endl;
			}

			break;

		case 8:
			if (root == nullptr) {
				cout << "Tree is empty." << endl;
			}
			else {
				cout << "Inorder traversal: ";
				printInorder(root);
				cout << endl;
			}

			break;

		case 9:
			if (root == nullptr) {
				cout << "Tree is empty." << endl;
			}
			else {
				cout << "Postorder traversal: ";
				printPostorder(root);
				cout << endl;
			}

			break;

		case 10:
			deleteRoot(root);
			break;

		case 0:
			cout << "Fin" << endl;
			break;

		default:
			cout << "WRONG!" << endl;
		}
	} 
	while (choice != 0);
	return 0;
}

