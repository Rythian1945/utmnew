#pragma once
#include "gnode.h"
#include <tuple>
#include <cstdlib>

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
//This class will handle both the entirety of the node list and the path that the vehicle will follow
//This list is doubly and path does not require the prev pointer
using namespace godot;

struct LinkedListNode {
	GNode* data;
	LinkedListNode* next = nullptr;

	LinkedListNode(GNode* d) : data(d) {}
};

class LinkedListNodes : public Node
{
	GDCLASS(LinkedListNodes, Node);
protected:
	static void _bind_methods() {
		ClassDB::bind_method(D_METHOD("addNode", "value"), &LinkedListNodes::addNode);
		ClassDB::bind_method(D_METHOD("deleteNode", "value"), &LinkedListNodes::deleteNode);
		ClassDB::bind_method(D_METHOD("printList"), &LinkedListNodes::printList);
		ClassDB::bind_method(D_METHOD("resetList"), &LinkedListNodes::resetList);
		ClassDB::bind_method(D_METHOD("getNodeCount"), &LinkedListNodes::getNodeCount);
	}
	
public:
	LinkedListNode* head;
	LinkedListNode* tail;
	int numberOfVertices = 0;

	LinkedListNodes() : head(nullptr), tail(nullptr) {}

	~LinkedListNodes() {
		LinkedListNode* current = head;
		while (current != nullptr) {
			LinkedListNode* nextNode = current->next;
			delete current;
			current = nextNode;
		}
	};

	void addNode(GNode* data)
	{
		LinkedListNode* newNode = new LinkedListNode(data);

		if (head == nullptr) {  // empty list
			head = tail = newNode;
			numberOfVertices++;
		}
		else {
			newNode->next = head;
			head = newNode;
			numberOfVertices++;
		}
		if (data->id == 80)
		{
			UtilityFunctions::print("addNode node address: ", (uint64_t)newNode->data);
			UtilityFunctions::print("addNode rhs: ", newNode->data->rhs);	
		}
		//std::cout << "GNode added: " << newNode->data->id << std::endl;
	}

	void deleteNode(GNode* data)
	{

		if (head->data == data) {
			LinkedListNode* temp = head;
			head = head->next;
			if (head == nullptr) tail = nullptr;
			delete temp;
		}

		LinkedListNode* current = head;
		while (current->next && !(current->next->data == data)) {
			current = current->next;
		}


		LinkedListNode* temp = current->next;
		current->next = temp->next;
		if (temp == tail) tail = current;
		delete temp;

	}

    /*
    I think this function is not used anywhere
	void updateNode(GNode* oldData, GNode* newData)
	{
		LinkedListNode* current = head;
		while (current) {
			if (current->data == *oldData) {
				current->data = *newData; //TODO: bug
			}
			current = current->next;
		}

	}
        */

	// Returns the node that is made available/unavailable along with its bool
	//Traverses the whole linked list
	std:: tuple<GNode*, bool> nodesChanged()
	{
		if (head == nullptr) {
			//std::cout << "List empty" << std::endl;
			return { nullptr, false };
		}

		LinkedListNode* temp = head;
		while (temp != nullptr) {
			if (temp->data->nodeChanged) {
				return { (temp->data), true }; // return pointer to node and true
			}
			temp = temp->next;
		}

		return { nullptr, false }; // no changed node found
	}

	void printNode(int id)
	{
		/*
		LinkedListNode* temp = head;
		while (temp) {
			if (temp->data.id == id)
			{
				std::cout << "*******\nID: " << temp->data.id <<
					"\ng val: " << temp->data.g <<
					"\nrhs val: " << temp->data.rhs <<
					"\nLocation val: \n    X:" << temp->data.location.cordX <<"\n    Y: " << temp->data.location.cordY << "\n    Z: " << temp->data.location.cordZ <<
					"\nAvailable: " << temp->data.nodeAvailable <<
					"\nChanged: " << temp->data.nodeChanged << "\n*******\n" << std::endl;
			}
			temp = temp->next;
		}*/
	}

	GNode* findNode(int id)
	{
		LinkedListNode* temp = this->head;
		while (temp) {
			if (temp->data->id == id)
			{
				UtilityFunctions::print("Found: ", id);
				return (temp->data);
			}
			temp = temp->next;
		}
		return nullptr;
	}

	void printList()
	{
		LinkedListNode* temp = head;
		if (!temp) {
			UtilityFunctions::print("List empty");
			return;
		}
		UtilityFunctions::print("List");


		while (temp) {
			UtilityFunctions::print(temp->data->id);
			std::cout << temp->data->id << " -> ";
			temp = temp->next;
		}
		std::cout << "NULL\n";
	}

	void resetList()
	{
		LinkedListNode* temp = head;
		while (temp) {
			temp->data->g = std::numeric_limits<float>::infinity();
			temp->data->rhs = std::numeric_limits<float>::infinity();
			temp->data->nodeAvailable = true;
			temp = temp->next;
		}
	}

	void resetListonlyGandRHS()
	{
		LinkedListNode* temp = head;
		while (temp) {
			temp->data->g = std::numeric_limits<float>::infinity();
			temp->data->rhs = std::numeric_limits<float>::infinity();
			temp = temp->next;
		}
	}

	void printAll()
	{
		LinkedListNode* temp = head;
		if (!temp) {
			UtilityFunctions::print("List empty");
			return;
		}
		
		while (temp) {
			UtilityFunctions::print(temp->data->id," g:", temp->data->g, " rhs:", temp->data->rhs
			,"x: ", temp->data->location.cordX,"y: ", temp->data->location.cordY,"Z: ", temp->data->location.cordZ);

			std::cout << "ID: " << temp->data->id << " g: " << temp->data->g  << " Avalability: " <<temp->data->nodeAvailable << std::endl;
			temp = temp->next;
		}
		std::cout << "NULL\n";
	}

	// TODO: 'Scan garph for changed edge costs' is to be added when Cost.h is finalised.
	// Please see the Main() function in Dstar.h for further detail

	void mixTheMap(LinkedListNodes* nodes)
	{
		const int X = 80;
		const int Y = 40;
		const int Z = 5;

		const int BLOCK_X = 15;
		const int BLOCK_Y = 15;
		const int BLOCK_Z = 4;

		const int NUM_BLOCKS = 6;   // still supports multiple areas

		for (int b = 0; b < NUM_BLOCKS; ++b)
		{
			int baseX = rand() % (X - BLOCK_X);
			int baseY = rand() % (Y - BLOCK_Y);
			int baseZ = rand() % (Z - BLOCK_Z);

			std::cout << "Blocking 4x4x2 block at ("
				<< baseX << ", "
				<< baseY << ", "
				<< baseZ << ")\n";

			for (int dz = 0; dz < BLOCK_Z; ++dz)
			{
				for (int dy = 0; dy < BLOCK_Y; ++dy)
				{
					for (int dx = 0; dx < BLOCK_X; ++dx)
					{
						int x = baseX + dx;
						int y = baseY + dy;
						int z = baseZ + dz;

						int id = z * (X * Y) + y * X + x;
						//std::cout << "Blocking id: "<< id << "\n";

						blockNodeById(nodes, id);
					}
				}
			}
		}
	}


	void blockNodeById(LinkedListNodes* nodes, int id)
	{
		for (LinkedListNode* temp = nodes->head; temp; temp = temp->next)
		{
			if (temp->data->id == id)
			{
				temp->data->nodeAvailable = false;
				return;
			}
		}
	}

	int getNodeCount(){return numberOfVertices;}
};