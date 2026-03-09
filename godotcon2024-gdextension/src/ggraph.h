#pragma once
#include "glinkedlistnodes.h"
#include <math.h>

//The graph is generated special to the simulation interface that D* is running on
//All this class does is assign connections between nodes based on proximity and id number
// therefore it requires a number for the amount of verticies to traverse when assigning connections 
// along with a proximity to determine wehter the node is close enough or not.
// These numbers differ from simulation to simulation
//Returns a whole graph ready to be used by D*
using namespace std;

class Graph
{
public:
	LinkedListNodes* listOfNodes;
	int numberOfVertices;
	float distanceForVertexConnection;
	int vertexIdDistance; //the createGrid function only traverses 30 vertecies per vertex to 
						 //minimize time spent in the linked list. Adjust this value based on
						//the sim environment
	Graph();
	Graph(LinkedListNodes* listOfNodes2, float distanceForVertexConnection2, int vertexIdDistance2)
	{
		UtilityFunctions::print("Graph(LinkedListNodes* listOfNodes2, float distanceForVertexConnection2, int vertexIdDistance2)");
		listOfNodes = listOfNodes2;
		distanceForVertexConnection = distanceForVertexConnection2;
		vertexIdDistance = vertexIdDistance2;
		numberOfVertices = listOfNodes2->numberOfVertices;
	}

	//Assigns connections between nodes
	void createGrid(LinkedListNode* head)
	{
		UtilityFunctions::print("createGrid");

		for (LinkedListNode* a = head; a != nullptr; a = a->next)
		{
			for (LinkedListNode* b = a->next; b != nullptr; b = b->next)
			{
				float d = heuristic(a->data, b->data);

				if (d < distanceForVertexConnection)
				{
					a->data->connection.insert(b->data);
					b->data->connection.insert(a->data);
				}
			}
		}
	}

	void printConnections(int id)
	{
		GNode* a = listOfNodes->findNode(id);
		UtilityFunctions::print("Connections for ", id);
		for (auto i : a->connection)
		{
			UtilityFunctions::print(i->id," g:", i->g, " rhs:", i->rhs
			,"x: ", i->location.cordX,"y: ", i->location.cordY,"Z: ", i->location.cordZ);
		}
	}

	//Cost to get from a node to goal node but it is not edge cost! It is the distance
	float heuristic(GNode* current, GNode* goal)
	{
		return sqrt(pow((goal->location.cordX - current->location.cordX), 2)
			+ pow((goal->location.cordY - current->location.cordY), 2)
			+ pow((goal->location.cordZ - current->location.cordZ), 2)
		);
	}

	float c()
	{
		cout << "This function is under construction lol" << endl;
		return numeric_limits<float>::infinity();
	}
};