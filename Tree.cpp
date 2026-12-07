//
// Created by cmast on 6/11/2026.
//

#include "Tree.hpp"

#include <iostream>
#include <ostream>

Tree::Tree()
{
	this->root = nullptr;
}

Tree::~Tree()
{

	deleteTree(root);
}

void Tree::deleteTree(Node* root)
{
	// if (this->root == nullptr)
	// {
	// 	return;
	// }

	if (root->getLeft()  == nullptr)
	{
		if (root->getRight() == nullptr)
		{
			delete root;
			return;
		}
		deleteTree(root->getRight());
	}

	else
	{
		deleteTree(root->getLeft());
	}




	//root = nullptr;

}

void Tree::insertValue(int value)
{
	if (this->root == nullptr)
	{
		this->root = new Node(value);
		return;
	}
	recInsertValue(value, root);
}

void Tree::recInsertValue(int value, Node* ptr)
{
	if (value == ptr->getValue())
	{
		ptr->setActive(true);
	}
	if (value < ptr->getValue())
	{
		if (ptr->getLeft() == nullptr)
		{
			ptr->setLeft(new Node(value));
		}
		else
		{
			recInsertValue(value, ptr->getLeft());
		}
	}
	else if (value > ptr->getValue())
	{
		if (ptr->getRight() == nullptr)
		{
			ptr->setRight(new Node(value));
		}
		else
		{
			recInsertValue(value, ptr->getRight());
		}
	}
}

bool Tree::findValue(int value)
{
	Node* ptr = root;
	while (ptr != nullptr)
	{
		if (value == ptr->getValue() && ptr->isActive())
		{
			return true;
		}
		if (value < ptr->getValue())
		{
			ptr = ptr->getLeft();
		}
		else
			ptr = ptr->getRight();
	}
	return false;
}

bool Tree::removeValue(int value)
{
	Node* ptr = root;
	while (ptr != nullptr)
	{
		if (value == ptr->getValue() && ptr->isActive())
		{
			ptr->setActive(false);
			return true;
		}
		if (value < ptr->getValue())
		{
			ptr = ptr->getLeft();
		}
		else
		{
			ptr = ptr->getRight();
		}
	}
	return false;
}

std::string Tree::preOrder()
{
	return recPreOrder(root);
}

std::string Tree::recPreOrder(Node *ptr)
{
	std::string buffer;
	if (ptr == nullptr)
	{
		return buffer;
	}

	if (ptr->isActive())
	{
		buffer += std::to_string(ptr->getValue()) + " ";
		buffer += recPreOrder(ptr->getLeft());
		buffer += recPreOrder(ptr->getRight());
	}
	else
	{
		buffer += std::to_string(ptr->getValue()) + "D ";
		buffer += recPreOrder(ptr->getLeft());
		buffer += recPreOrder(ptr->getRight());
	}


	return buffer;
}

std::string Tree::inOrder()
{
	return recInOrder(root);
}

std::string Tree::recInOrder(Node *ptr)
{
	std::string buffer;
	if (ptr == nullptr)
	{
		return buffer;
	}

	if (ptr->isActive())
	{
		buffer += recInOrder(ptr->getLeft());
		buffer += std::to_string(ptr->getValue()) + " ";
		buffer += recInOrder(ptr->getRight());
	}
	else
	{
		buffer += recInOrder(ptr->getLeft());
		buffer += std::to_string(ptr->getValue()) + "D ";
		buffer += recInOrder(ptr->getRight());
	}


	return buffer;
}

std::string Tree::postOrder()
{
	return recPostOrder(root);
}

std::string Tree::recPostOrder(Node *ptr)
{
	std::string buffer;
	if (ptr == nullptr)
	{
		return buffer;
	}

	if (ptr->isActive())
	{
		buffer += recPostOrder(ptr->getLeft());
		buffer += recPostOrder(ptr->getRight());
		buffer += std::to_string(ptr->getValue()) + " ";
	}
	else
	{
		buffer += recPostOrder(ptr->getLeft());
		buffer += recPostOrder(ptr->getRight());
		buffer += std::to_string(ptr->getValue()) + "D ";
	}

	return buffer;
}

int Tree::findLarger(int value)
{
	Node* ptr = root;
	int closest = root->getValue();
	while (ptr != nullptr)
	{
		if (closest != ptr->getValue() && ptr->getValue() >= value)
		{
			closest = ptr->getValue();
		}
		if (value == ptr->getValue() && ptr->isActive())
		{
			return closest;
		}
		if (value < ptr->getValue() && ptr->getLeft() != nullptr)
		{
			ptr = ptr->getLeft();
			continue;
		}
		if (value < ptr->getValue() && ptr->getLeft() == nullptr)
		{
			return ptr->getValue();
		}
		if (value > ptr->getValue() && ptr->getRight() == nullptr)
		{
			if (closest < value)
			{
				return -1;
			}
			return closest;
		}
		if (value > ptr->getValue() && ptr->getRight() != nullptr)
		{
			ptr = ptr->getRight();
		}
	}
	return closest;
}

int Tree::removeLarger(int value)
{
	int temp = findLarger(value);
	if (temp == -1)
	{
		return -1;
	}
	removeValue(temp);
	return temp;
}
