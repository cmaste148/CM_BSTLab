//
// Created by cmast on 6/11/2026.
//

#ifndef TREE_HPP
#define TREE_HPP

#include <string>

class Node
{
	int value;
	Node* left;
	Node* right;
	Node* parent;
	bool active;
	public:
	Node(int value)
	{
		this->left = this->right = this->parent = nullptr;
		this->value = value;
		this->active = true;
	}
	void setLeft(Node* left)
	{
		this->left = left;
	}
	void setRight(Node* right)
	{
		this->right = right;
	}
	void setParent(Node* parent)
	{
		this->parent = parent;
	}
	void setActive(bool active)
	{
		this->active = active;
	}
	Node* getLeft()
	{
		return this->left;
	}
	Node* getRight()
	{
		return this->right;
	}
	Node* getParent()
	{
		return this->parent;
	}
	int getValue()
	{
		return this->value;
	}
	bool isActive()
	{
		return this->active;
	}
};

class Tree
{
	Node* root;
	public:
	Tree();
	~Tree();
	void deleteTree(Node* root);
	void insertValue(int value);
	void recInsertValue(int value, Node* ptr);
	bool findValue(int value);
	bool removeValue(int value);
	std::string preOrder();
	std::string	recPreOrder(Node* ptr);
	std::string inOrder();
	std::string recInOrder(Node* ptr);
	std::string postOrder();
	std::string recPostOrder(Node* ptr);

	//Advanced
	int findLarger(int value);
	int removeLarger(int value);

};

#endif //TREE_HPP
