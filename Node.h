#ifndef NODE_H
#define NODE_H

#include <vector>

// Explicit mapping of terrain types to their movement difficulty costs
enum class TerrainType {
    Grass = 1,      // Normal speed traversal
    Mud = 5,        // Moderate movement penalty
    Water = 10,     // Heavy movement penalty
    Wall = 999999   // Completely blocked/Impassable
};

struct Node {
    int row; // Y-coordinate inside our grid matrix
    int col; // X-coordinate inside our grid matrix
    
    TerrainType terrain = TerrainType::Grass; // Every node starts as normal grass
    
    // Algorithmic State Checkpoints
    bool isVisited = false;
    bool isFrontier = false; // Is this node currently waiting in our priority queue?
    
    float gCost = 1e9f; // Total calculated movement cost from Start node here (Initialized to infinity)
    float hCost = 1e9f; // Heuristic cost: estimated straight distance to End node (Used for A*)
    
    Node* parent = nullptr; // Backward pointer link to trace back the final path
    
    std::vector<Node*> neighbors; // Array of raw addresses pointing to adjacent nodes

    // Compute absolute total estimated tracking cost (fCost = gCost + hCost)
    float getFCost() const {
        return gCost + hCost;
    }
};

#endif