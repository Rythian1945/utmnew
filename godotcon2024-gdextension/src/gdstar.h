#pragma once
#include "ggraph.h"
#include "gkey.h"
#include "glinkedlistnodes.h"
/*
Dstar.h contains all of the critical functions directly used in the paper implementation
of D* Lite. Please see the paper implementation of Main.cpp to understand how the D* structure works.

*/
using namespace std;
class Dstar
{
public:
	LinkedListNodes* path = nullptr;// The path to be followed
	Graph* graph;// The graph will take the LinkedListNodes nodes variable to create the graph environment
	GNode* start;
	GNode* end;

	set<Keyvalue> keyList;// Keyvalue(float k1, float k2, GNode* node)

	int k_m = 0;// Incremental variable

	

	Dstar(Graph* graphPrime, int startID, int endID, LinkedListNodes* nodes)
	{
		UtilityFunctions::print("Dstar(Graph* graphPrime, int startID, int endID, LinkedListNodes* nodes)");
		graph = graphPrime;
		UtilityFunctions::print(graph->listOfNodes->findNode(1)->id);
		start = nodes->findNode(startID);
		UtilityFunctions::print("start: ", start->id);
		end = nodes->findNode(endID);
		end->printLocation();
	}

	//Cost to get from a node to goal node but it is not edge cost! It is the distance
	float heuristic(GNode* current, GNode* goal)
	{
		float a = sqrt(pow(current->location.cordX - goal->location.cordX, 2) + 
			pow(current->location.cordY - goal->location.cordY, 2) + 
			pow(current->location.cordZ - goal->location.cordZ, 2));
		return a;
	}

	// Return lowest key
	Keyvalue TopKey()
	{
		if (keyList.empty())
		{
			UtilityFunctions::printerr("The key list is empty. ");
			cout << "The key list is empty. " << endl;
		}
		else
		{
			return *keyList.begin();
		}
	}
	
	// Return the lowest key's node
	GNode* Top()
	{
		if (keyList.empty())
		{
			UtilityFunctions::printerr("The key list is empty. ");
			cout << "The key list is empty. " << endl;
		}
		else
		{
			return (*keyList.begin()).node;
		}
	}

	Keyvalue CalculateKey(GNode* s)
	{
		Keyvalue temp(min(s->g, s->rhs) + heuristic(s, start) + k_m, 
			min(s->g, s->rhs), s);
		return temp;
	}

	bool nodeEqual(const Keyvalue& k, GNode* target)
	{  
		if (k.node->id == target->id)
			return true;
		else
			return false;
	}

	// Return true if the specified node is in the key list
	bool inSet(GNode* target)
	{
		for (auto it = keyList.begin(); it != keyList.end(); it++)
		{
			if (nodeEqual(*it, target))
				return true;//this is the problem
		}
		return false;
	}

	// Return the key belonging to the specified node
	auto returnKey(GNode* target)
	{
		for (auto it = keyList.begin(); it != keyList.end(); ++it)
		{
			if (nodeEqual(*it, target))
				return it;

		}
		return keyList.end(); // not found //TODO REMOVE??
	}

	// Initialize the first key
	void Initialize()
	{
		end = graph->listOfNodes->findNode(end->id);
		if (!end) return;

		end->rhs = 0;
		Keyvalue temp(heuristic(start, end), 0, end);
		keyList.insert(temp);
		//int a = graph->listOfNodes->findNode(3)->id;
		//UtilityFunctions::print("main id3 reach", a);
	}

	// Updates the key list
	void UpdateVertex(GNode* u)//this may cause problems (I dont trust myself lol) :p
	{
		
		if ((u->g != u->rhs) && inSet(u)) //Update
		{
			auto it = returnKey(u);
			if (it != keyList.end())
			{
				keyList.erase(it);
			}
			keyList.insert(CalculateKey(u));
		}
		else if ((u->g != u->rhs) && false == inSet(u)) //Insert
		{
			keyList.insert(CalculateKey(u));
		}
		else if ((u->g == u->rhs) && inSet(u)) //Remove
		{
			auto it = returnKey(u);
			if (it != keyList.end())
			{
				keyList.erase(it);
			}
		}
	}

	void printKeyList()
	{
		for (Keyvalue kv : keyList) {
			/*
				if (!kv) {
					UtilityFunctions::printerr("Null pointer in keyList");
					continue;
				}*/

				// Example: assuming Keyvalue has members k1, k2, node
				UtilityFunctions::print(
					"Keyvalue -> k1: ", kv.k1,
					", k2: ", kv.k2,
					", node id: ", kv.node ? kv.node->id : -1
				);
			}
	}

	void ComputeShortestPath()
	{
		while (TopKey() < CalculateKey(start) || start->rhs != start->g)
		{
			GNode* u = Top();
			/*
			if (!u->nodeAvailable)
			{
				u->g = std::numeric_limits<float>::infinity();
				u->rhs = std::numeric_limits<float>::infinity();
				auto it = returnKey(u);
				keyList.erase(&it);
				continue;
			}
			*/
			auto key_old = TopKey();
			auto key_new = CalculateKey(u);

			if (key_old < key_new)
			{
				auto it = returnKey(u);
				if (it != keyList.end())
				{
					keyList.erase(it);
				}
				keyList.insert(CalculateKey(u));
			}
			else if (u->g > u->rhs)
			{
				u->g = u->rhs;
				auto it = returnKey(u);
				if (it != keyList.end())
				{
					keyList.erase(it);
				}

				for (auto it = (u->connection.begin()); it != (u->connection.end()); it++)
				{
					GNode* s = *it;
					if (!s->nodeAvailable)
						continue;

					if (!u->nodeAvailable)
						continue;

					if (s != end)
					{
						s->rhs = min(s->rhs, heuristic(s, u) + u->g);
						UpdateVertex(s);
						
					}
				}
			}
			else
			{
				auto g_old = u->g;
				u->g= numeric_limits<float>::infinity();
				elseLogic(u, u, g_old);
				for (auto it = u->connection.begin(); it != u->connection.end(); ++it)
				{
					GNode* s = *it;

					if (!s->nodeAvailable)
						continue;

					elseLogic(s, u, g_old);
				}
			}
		}
	
	}

	// Is the final else logic in ComputeShortestPath()
	float elseLogic(GNode* s, GNode* u, float g_old) // Double check pls
	{
		float rhs = numeric_limits<float>::infinity();

		if (s->rhs == heuristic(s, u) + g_old)
		{
			if (s != end)
			{
				for (auto it = s->connection.begin(); it != s->connection.end(); ++it)
				{
					GNode* s_prime = *it;
					float temp = (heuristic(s_prime, s) + s_prime->g);
					if (temp < rhs)
					{
						rhs = temp;
					}
				}
			}
		}
		UpdateVertex(s);
		return rhs;
	}

	// While loop until the goal is reached (doesn't include the move function)
	void Main()
	{
		UtilityFunctions::print("Void main");
		auto s_last = start;
		UtilityFunctions::print("Initialize()");
		Initialize();
		UtilityFunctions::print("ComputeShortestPath()");
		ComputeShortestPath();
		graph->listOfNodes->printAll();
		UtilityFunctions::print("Connection count:", start->connection.size());
		graph->printConnections(0);

		while(start->g != 0)
		{
			float cost = std::numeric_limits<float>::infinity();
			GNode* next = nullptr;
			for (GNode* s : start->connection)
			{
				float currentCost = 0;
				currentCost = s->g + heuristic(s, start);
				if (currentCost < cost)
				{
					cost = currentCost;
					next = s;
				}
			}
			start = next;
			UtilityFunctions::print("Visit: ", start->id);
		}
		
		/*
		while (start != end)
		{
			UtilityFunctions::print("Connection count:", start->connection.size());
			
			//if (start->rhs == std::numeric_limits<float>::infinity()){break;}

			GNode* next = nullptr;
			
			const float EPS = 1e-4f;
			for (GNode* s : start->connection)
			{
				
				float cost = heuristic(start, s) + s->g;

				if (fabs(cost - start->g) < EPS)
				{
					next = s;
					break;
				}
			}

			
			
			start = next;
			
			//Move to start!
			path->addNode(start);
			GNode* changedNode;
			bool change = false;
			tie(changedNode, change) = graph->listOfNodes->nodesChanged();// Supposed to be edgesChanged(). This is going to be made dynamic in the future. Please check the notes below
			
			if (change == true)
			{
				std::cout << "kill me please" << std::endl;
				k_m = k_m + heuristic(s_last, start);
				s_last = start;

				// ********** Very important note **********
				// D* does not take 'edge' costs into consideration right now. It is only interested in the
				// heuristic(distance) between nodes. From this part on, D* is supposed to update the edge cost,
				// NOT heuristic and it is supposed to use edge cost for further calculations. This is to
				// be later addresses when the Cost.h class and edge structure is finalized.

				for (GNode* v : changedNode->connection)
				{
					float c_old = heuristic(v, changedNode);
					//!!!!!!!Somehwere change node's g value must be set to infinity!!!!!!!!!!!!!!!
					
					float rhs = numeric_limits<float>::infinity();

					if (c_old > graph->heuristic(v, changedNode))
					{
						if (changedNode != end)
						{
							changedNode->rhs = min(changedNode->rhs, heuristic(changedNode, v) + v->g);
						}
					}
					else if (changedNode->rhs == c_old + v->g)
					{
						if (changedNode != end)
						{
							for (GNode* s : start->connection)
							{
								float temp = (heuristic(s, changedNode) + s->g);
								if (temp < rhs)
								{
									rhs = temp;
								}
							}
							
						}
						changedNode->rhs = rhs;
					}
					UpdateVertex(changedNode);
				}
				ComputeShortestPath();

				//graph->listOfNodes->findNode(15, graph->listOfNodes)->nodeChanged = false;//TODO: hard coded
				change = false;
			}
		
			}
		path->printList();*/
	}
};
