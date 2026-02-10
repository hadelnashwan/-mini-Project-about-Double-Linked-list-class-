#pragma once
#include<iostream>

using namespace std;

template<class T>

class clsDblLinkedList
{
protected:

	int counter = 0;


public:


	class Node
	{
	 public:

		T Value;
		Node* next;
		Node* Prev;
	};

	Node* head=NULL;

	void InsertAtBeginning( T Value)
	{
		Node* newNode = new Node();
		newNode->Value = Value;
		newNode->next = head;
		newNode->Prev = NULL;
		++counter;

		if (head != NULL)
		{
			head->Prev = newNode;
		}

		head = newNode;
	}

	Node* Find(T Value)
	{
		Node* current = head;

		while (current != NULL)
		{
			if (current->Value == Value)
			{
				return current;
			}

			current = current->next;
		}
		return NULL;

	}

	void InsertAfter(Node*& current, T Value)
	{
		Node* newNode = new Node();

		newNode->Value = Value;
		newNode->next = current->next;
		newNode->Prev = current;



		if(current->next != NULL)
		{
			current->next->Prev = newNode;
		}

		current->next = newNode;
		++counter;

	}

	void InsertAtEnd( int Value)
	{
		Node* newNode=new Node();
		newNode->Value = Value;
		newNode->next = NULL;
		if (head == NULL)
		{
			newNode->Prev = NULL;
			head = newNode;
			++counter;
			return;
		}


		Node* current = head;
		while (current->next!=NULL)
		{
			current = current->next;
		}
		current->next = newNode;
		newNode->Prev = current;
		++counter;


	}

	void DeleteNode( Node*&NodeToDelete)
	{
		if (head == NULL || NodeToDelete == NULL)
			return;

	    if (head == NodeToDelete)
		{
			head = NodeToDelete->next;
		}

	    if (NodeToDelete->next != NULL)
		{
			NodeToDelete->next->Prev = NodeToDelete->Prev;
		}

		if (NodeToDelete->Prev != NULL)
		{
			NodeToDelete->Prev->next = NodeToDelete->next;
		}

		delete NodeToDelete;
		--counter;

	}
   
	void DeleteFirstNode()
	{
		if (head == NULL)
		{
			return;
		}

		Node* temp = head;
		head = head->next;

		if (head != NULL)
		{
			head->Prev = NULL;
		}
		delete temp;
		--counter;

	}

	void DeleteLastNode()
	{
		if (head == NULL)
			return;

		if (head->next == NULL)
		{
			delete head;
			head = NULL;
			--counter;
			return;
		}

		Node* current = head;
		while (current->next->next != NULL)
		{
			current = current->next;
		}

		Node* temp = current->next;

		current->next = NULL;
		delete temp;
		--counter;

	}

	void PrintList()
	{
		
		Node* current = head;
		while (current != NULL)
		{
			cout << current->Value <<"  ";
			current = current->next;
		}
		cout << "\n";
	}

	int Size()
	{
		return counter;
	}

	bool IsEmpty()
	{
		return  (counter == 0 ? true: false);
	}

	void Clear()
	{
		while (counter > 0)
		{
			DeleteFirstNode();
		}
	}

	void Reverse()
	{
		Node* current = head;
		Node* temp = nullptr;

		while (current != nullptr)
		{
			temp = current->Prev;
			current->Prev = current->next;
			current->next = temp;
			current = current->Prev;
		}

		if (temp != nullptr)
		{
			head = temp->Prev;
		}

	}

	Node* GetNode(int index)
	{
		Node* current = head;
		if(index > counter || index < 0)
			return NULL;
		


		int count = 0;
		while (count != index && (current->next!=NULL))
		{
			count++;
			current = current->next;

		}
		//or
		/*while (current!=NULL && (current->next != NULL))
		{
			if (count == index)
				break;


			count++;
			current = current->next;

		}*/
		return current;
	}


	T GetItem(int Index)
	{
		Node* ItemNode = GetNode(Index);

		if (ItemNode == NULL)
			return NULL;
		else
			return ItemNode->Value;
	}

	bool UpdateItem(int index, T number)
	{
		Node* current = GetNode(index);
		if (current == NULL)
		{
			return false;
		}

		current->Value = number;
		return true;
	}

	bool InsertAfter(int index, T value)
	{
		Node* node = GetNode(index);

		if (node != NULL)
		{
			InsertAfter(node, value);
			return true;
		}

		else
			return false;
	}

};