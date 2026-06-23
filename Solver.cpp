#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cmath> 
#include <cstdlib> // Added for rand() and srand()
#include <ctime>   // Added for seeding time
#include "Node.h"
#include "Graph.h"

struct CompareNodes {
    bool operator()(const Node* a, const Node* b) {
        if (std::abs(a->getFCost() - b->getFCost()) < 1e-5f) {
            return a->hCost > b->hCost; 
        }
        return a->getFCost() > b->getFCost(); 
    }
};

class PathfindingSolver {
private:
    static float calculateManhattanDistance(Node* current, Node* target) {
        float dx = std::abs(static_cast<float>(current->col - target->col));
        float dy = std::abs(static_cast<float>(current->row - target->row));
        return (dx + dy); 
    }

public:
    // Day 5 Core Addition: Randomized Prim's Maze Generation Algorithm
    static void generateRandomMaze(Graph& graph) {
        // 1. Seed the randomizer using system time so every maze is unique
        std::srand(std::time(nullptr));

        // 2. Start by completely filling the grid map with thick solid walls
        graph.fillWithWalls();
        
        std::pair<int, int> dims = graph.getDimensions();
        int rows = dims.first;
        int cols = dims.second;
        
        // 3. A list tracking frontier wall cells waiting to be carved out
        std::vector<std::pair<int, int>> wallFrontier;

        // 4. Start carving out paths from cell coordinate (1, 1)
        int startR = 1, startC = 1;
        graph.updateTerrain(startR, startC, 1); // Turn into searchable Grass

        // Push adjacent blocks that are 2 steps away into our wall waitlist
        int dRow[] = {-2, 2, 0, 0};
        int dCol[] = {0, 0, -2, 2};
        
        for(int i = 0; i < 4; ++i) {
            int nr = startR + dRow[i];
            int nc = startC + dCol[i];
            if(nr > 0 && nr < rows - 1 && nc > 0 && nc < cols - 1) {
                wallFrontier.push_back({nr, nc});
            }
        }

        // 5. Main Carving Loop
        // 5. Main Carving Loop
        while(!wallFrontier.empty()) {
            // Pick a completely random wall from our frontier list
            int randomIndex = std::rand() % wallFrontier.size();
            
            // --- MOVED REFACTORING LINES HERE ---
            std::pair<int, int> wall = wallFrontier[randomIndex];
            int r = wall.first;
            int c = wall.second;
            
            wallFrontier.erase(wallFrontier.begin() + randomIndex);

            // If this wall cell is already carved out, skip it
            if (graph.getNode(r, c)->terrain == TerrainType::Grass) continue;

            // Look for existing passages exactly 2 cells away to bridge into
            std::vector<std::pair<int, int>> validPassages;
            for(int i = 0; i < 4; ++i) {
                int pr = r + dRow[i];
                int pc = c + dCol[i];
                if(pr > 0 && pr < rows - 1 && pc > 0 && pc < cols - 1) {
                    if(graph.getNode(pr, pc)->terrain == TerrainType::Grass) {
                        validPassages.push_back({pr, pc});
                    }
                }
            }

            // If we found a valid connection point, knock down the wall between them
            if(!validPassages.empty()) {
                int targetIndex = std::rand() % validPassages.size();
                
                // --- ADDED REFACTORING LINES HERE FOR PASSAGE ---
                std::pair<int, int> passage = validPassages[targetIndex];
                int pr = passage.first;
                int pc = passage.second;

                // Calculate the exact midpoint index to clear out the solid wall barrier
                int midRow = r + (pr - r) / 2;
                int midCol = c + (pc - c) / 2;

                graph.updateTerrain(r, c, 1);          // Carve target cell
                graph.updateTerrain(midRow, midCol, 1); // Carve midpoint barrier
                
                // Add new surrounding wall neighbors that are 2 blocks away to our waitlist
                for(int i = 0; i < 4; ++i) {
                    int nr = r + dRow[i];
                    int nc = c + dCol[i];
                    if(nr > 0 && nr < rows - 1 && nc > 0 && nc < cols - 1) {
                        if(graph.getNode(nr, nc)->terrain == TerrainType::Wall) {
                            wallFrontier.push_back({nr, nc});
                        }
                    }
                }
            }
        }
        
        // Ensure entrance and exits are cleared open
        graph.updateTerrain(0, 0, 1);
        graph.updateTerrain(rows - 1, cols - 1, 1);
    }

    static std::vector<Node*> runAStar(Graph& graph, Node* startNode, Node* endNode) {
        std::vector<Node*> calculatedPath;
        if (!startNode || !endNode) return calculatedPath;

        graph.resetGraphStates();
        std::priority_queue<Node*, std::vector<Node*>, CompareNodes> frontier;

        startNode->gCost = 0.0f;
        startNode->hCost = calculateManhattanDistance(startNode, endNode);
        startNode->isFrontier = true;
        frontier.push(startNode);

        bool pathFound = false;

        while (!frontier.empty()) {
            Node* current = frontier.top();
            frontier.pop();

            if (current->isVisited) continue;
            current->isVisited = true;
            current->isFrontier = false;

            if (current == endNode) {
                pathFound = true;
                break;
            }

            for (Node* neighbor : current->neighbors) {
                if (neighbor->isVisited) continue;

                float tentativeGCost = current->gCost + static_cast<float>(neighbor->terrain);

                if (tentativeGCost < neighbor->gCost) {
                    neighbor->gCost = tentativeGCost;
                    neighbor->hCost = calculateManhattanDistance(neighbor, endNode);
                    neighbor->parent = current;

                    if (!neighbor->isFrontier) {
                        neighbor->isFrontier = true;
                        frontier.push(neighbor);
                    }
                }
            }
        }

        if (pathFound) {
            Node* temp = endNode;
            while (temp != nullptr) {
                calculatedPath.push_back(temp);
                temp = temp->parent;
            }
            std::reverse(calculatedPath.begin(), calculatedPath.end());
        }

        return calculatedPath;
    }
};

/*int main() {
    std::cout << "=== Day 5: Randomized Prim's Maze Generation Test ===\n" << std::endl;

    // Allocate an 11x11 Grid (Odd dimensions look best for maze patterns)
    const int ROWS = 11;
    const int COLS = 11;
    Graph graph(ROWS, COLS);

    // 1. Generate the random layout walls
    PathfindingSolver::generateRandomMaze(graph);
    
    // 2. We must rebuild graph edges because walls have moved completely
    graph.buildGraphEdges();

    // 3. Print a structural text layout diagram of our maze directly in terminal!
    std::cout << "Generated Maze Layout ( # = Wall, . = Open Pathway ):\n" << std::endl;
    for(int r = 0; r < ROWS; ++r) {
        for(int c = 0; c < COLS; ++c) {
            if(graph.getNode(r,c)->terrain == TerrainType::Wall) std::cout << "# ";
            else std::cout << ". ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";

    // 4. Test that our A* algorithm can successfully navigate and solve this random maze
    Node* start = graph.getNode(0, 0);
    Node* end = graph.getNode(ROWS - 1, COLS - 1);
    std::vector<Node*> finalRoute = PathfindingSolver::runAStar(graph, start, end);

    std::cout << "A* Maze Solver Execution Status: ";
    if(!finalRoute.empty()) {
        std::cout << "SUCCESS! Shortest path calculated with " << finalRoute.size() << " steps.\n";
    } else {
        std::cout << "FAILED! Maze is completely blocked.\n"; // Prim's guarantees this won't happen!
    }

    return 0;
}*/