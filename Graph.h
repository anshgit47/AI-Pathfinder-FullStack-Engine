#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include "Node.h"
class Graph{
private:
    int numRows;
    int numCols;
    // A contiguous 2D grid storing our Node structures safely in Heap memory
    std::vector<std::vector<Node>> matrix;
public:
    // Constructor: Allocates memory and assigns grid coordinates
    Graph(int rows,int cols) : numRows(rows),numCols(cols){
        matrix.resize(numRows,std::vector<Node>(numCols));
        for(int r =0;r<numRows;++r){
            for(int c =0;c<numCols;++c){
                matrix[r][c].row = r;
                matrix[r][c].col = c;

            }
        }
    }
    // Function to update individual cell types when data arrives from the web dashboard
    void updateTerrain(int r, int c, int weight){
        if(r<0 || r>=numRows||c<0||c>=numCols) return;
        
        if (weight == 999999)      matrix[r][c].terrain = TerrainType::Wall;
        else if (weight == 10)     matrix[r][c].terrain = TerrainType::Water;
        else if (weight == 5)      matrix[r][c].terrain = TerrainType::Mud;
        else                       matrix[r][c].terrain = TerrainType::Grass;
    }
    // THE CORE DSA LOGIC: Connecting adjacent grid coordinates into Graph Edges
    void buildGraphEdges() {
        for(int r=0;r<numRows;++r){
            for(int c=0;c<numCols;++c){
                // If a cell is an impassable wall, it cannot link to anything
                if (matrix[r][c].terrain == TerrainType::Wall) continue;

                matrix[r][c].neighbors.clear();// Safe clean-slate reset for dynamic changes

                // Directional offsets for 4-way movement: Up, Down, Left, Right

                int dRow[] = {-1, 1, 0, 0};
                int dCol[] = {0, 0, -1, 1};

                for(int i=0;i<4;++i){
                    int neighborRow = r + dRow[i];
                    int neighborCol = c + dCol[i];

                    // Boundary checking logic (Ensure we aren't stepping off the screen)
                    if (neighborRow >= 0 && neighborRow < numRows && neighborCol >= 0 && neighborCol < numCols) {
                        // Only create a path link if the neighbor is NOT an impassable wall
                        if (matrix[neighborRow][neighborCol].terrain != TerrainType::Wall) {
                            // Store the raw memory pointer of the adjacent cell
                            matrix[r][c].neighbors.push_back(&matrix[neighborRow][neighborCol]);
                        }    
                    }
                }
            }
        }
    }
    Node* getNode(int r, int c) {
        if (r >= 0 && r < numRows && c >= 0 && c < numCols) {
            return &matrix[r][c];
        }
        return nullptr;
    }
    // Resetting states between separate pathfinding runs without deleting the grid structure
    void resetGraphStates() {
        for (int r = 0; r < numRows; ++r) {
            for (int c = 0; c < numCols; ++c) {
                matrix[r][c].isVisited = false;
                matrix[r][c].isFrontier = false;
                matrix[r][c].gCost = 1e9f;
                matrix[r][c].hCost = 1e9f;
                matrix[r][c].parent = nullptr;
            }
        }
    }
    // DAY 5 ADDITION: Instantly turn the entire grid into solid walls
    void fillWithWalls() {
        for (int r = 0; r < numRows; ++r) {
            for (int c = 0; c < numCols; ++c) {
                matrix[r][c].terrain = TerrainType::Wall;
            }
        }
    }

    // DAY 5 ADDITION: Expose grid dimensions safely to our maze generator
    std::pair<int, int> getDimensions() const {
        return {numRows, numCols};
    }
};

#endif