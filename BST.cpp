
#include <iostream>
using namespace std;

struct TNODE {
	int key;
	TNODE* pLeft;
	TNODE* pRight;
};
typedef TNODE* TREE;

// class Tree
void CreateTree(TREE &T)
{
	int value;
	while(cin >> value)
	{
		// guard clause
		if(value == -1) break;

		// else
		TNODE* newNode = new TNODE{value, nullptr, nullptr};
		if(T == nullptr)
		{
			T = newNode;
			continue;
		}
		TREE tracing = T;
		while(true)
		{
			if(value < tracing->key)
			{
				if(tracing->pLeft == nullptr)
				{
					tracing->pLeft = newNode;
					break;
				}
				tracing = tracing->pLeft;
			}
			else if(value > tracing->key)
			{
				if(tracing->pRight == nullptr)
				{
					tracing->pRight = newNode;
					break;
				}
				tracing = tracing->pRight;
			}
			else
			{
				delete newNode;
				break;
			}
		}
	}
};
void Sum(TREE &T, int &sum)
{
	// guard clause
	if(T == nullptr) return;

	// else
	if(T->pLeft == nullptr && T->pRight == nullptr)
	{
		return;
	}
	sum += T->key;
	if(T->pLeft != nullptr) Sum(T->pLeft, sum);
	if(T->pRight != nullptr) Sum(T->pRight, sum);
};
int SumInternalNode(TREE &T)
{
	int sum = 0;
	// guard clause
	if(T == nullptr) return sum;

	// else
	Sum(T, sum);
	return sum;
	
}
void deleteTree(TREE &T)
{
	if(T == nullptr) return;
	deleteTree(T->pLeft);
	deleteTree(T->pRight);
	delete T;
};

int main() {
	TREE T; //hay: TNODE* T;
	T = NULL; // Khoi tao cay T rong, or: CreateEmptyTree(T)
	CreateTree(T);
	cout << SumInternalNode(T);
	deleteTree(T);
	return 0;
}
