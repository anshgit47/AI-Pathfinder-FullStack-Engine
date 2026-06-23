#include <iostream>
#include <winsock2.h>
#include <string>
#include <vector>
#include <sstream>
#include <chrono> // Added for high-precision microsecond execution benchmarking

// --- CORE PATHFINDER ALGORITHMIC INTEGRATION ---
#include "Node.h"
#include "Graph.h"
#include "Solver.cpp" // Direct include to compile static class members cleanly

#pragma comment(lib, "ws2_32.lib")

// Quick helper to parse "row,col" text string configurations into separate integer values
std::pair<int, int> parseCoordinateString(const std::string& coordStr) {
    std::stringstream ss(coordStr);
    std::string item;
    int row = 0, col = 0;
    if (std::getline(ss, item, ',')) row = std::stoi(item);
    if (std::getline(ss, item, ',')) col = std::stoi(item);
    return {row, col};
}

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) return 1;

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in serverService;
    serverService.sin_family = AF_INET;
    serverService.sin_addr.s_addr = htonl(INADDR_ANY);
    serverService.sin_port = htons(18080);

    bind(serverSocket, (SOCKADDR*)&serverService, sizeof(serverService));
    listen(serverSocket, 1);

    std::cout << "=== AI Pathfinder Engine: Day 14 Live Benchmarked Engine Live on Port 18080 ===\n" << std::endl;

    while (true) {
        SOCKET acceptSocket = accept(serverSocket, NULL, NULL);
        if (acceptSocket == INVALID_SOCKET) continue;

        char recvbuf[4096] = {0};
        int bytesReceived = recv(acceptSocket, recvbuf, 4096, 0);

        if (bytesReceived > 0) {
            std::string rawRequest(recvbuf);

            // Handle the PowerShell Expect: 100-continue handshake protocol barrier smoothly
            if (rawRequest.find("Expect: 100-continue") != std::string::npos) {
                std::string continueResponse = "HTTP/1.1 100 Continue\r\n\r\n";
                send(acceptSocket, continueResponse.c_str(), continueResponse.length(), 0);
                bytesReceived = recv(acceptSocket, recvbuf, 4096, 0);
                if (bytesReceived > 0) {
                    rawRequest = std::string(recvbuf);
                }
            }

            std::string startCoordStr = "0,0";
            std::string endCoordStr = "0,0";
            std::string rawMatrix = "";

            // --- TOKENIZATION MATRIX ENGINE ---
            size_t startPos = rawRequest.find("start=");
            if (startPos != std::string::npos) {
                size_t endIdx = rawRequest.find("&", startPos);
                startCoordStr = rawRequest.substr(startPos + 6, (endIdx != std::string::npos ? endIdx : rawRequest.length()) - (startPos + 6));
            }

            size_t endPos = rawRequest.find("end=");
            if (endPos != std::string::npos) {
                size_t endIdx = rawRequest.find("&", endPos);
                endCoordStr = rawRequest.substr(endPos + 4, (endIdx != std::string::npos ? endIdx : rawRequest.length()) - (endPos + 4));
            }

            size_t matrixPos = rawRequest.find("matrix=");
            if (matrixPos != std::string::npos) {
                size_t endIdx = rawRequest.find_first_of(" \r\n\t", matrixPos);
                rawMatrix = rawRequest.substr(matrixPos + 7, (endIdx != std::string::npos ? endIdx : rawRequest.length()) - (matrixPos + 7));
            }

            // Convert raw coordinates into integer coordinate profiles safely
            std::pair<int, int> startCoords = parseCoordinateString(startCoordStr);
            std::pair<int, int> endCoords = parseCoordinateString(endCoordStr);

            // Reconstruct the 2D matrix structure
            std::vector<std::vector<int>> computationalGrid;
            std::vector<int> currentRow;

            for (char c : rawMatrix) {
                if (isdigit(c)) {
                    currentRow.push_back(c - '0');
                } else if (c == '_') {
                    if (!currentRow.empty()) {
                        computationalGrid.push_back(currentRow);
                        currentRow.clear();
                    }
                } else if (c != ',' && !isdigit(c)) {
                    break;
                }
            }
            if (!currentRow.empty()) {
                computationalGrid.push_back(currentRow);
            }

            std::cout << "\n================ COMPUTE ENGINE ROUTING ACTIVE ================" << std::endl;
            
            int rows = computationalGrid.size();
            int cols = rows > 0 ? computationalGrid[0].size() : 0;

            // 1. Build and configure the graph properties
            Graph mapGraph(rows, cols);
            for (int r = 0; r < rows; ++r) {
                for (int c = 0; c < cols; ++c) {
                    int terrainWeight = (computationalGrid[r][c] == 1) ? 999999 : 1;
                    mapGraph.updateTerrain(r, c, terrainWeight);
                }
            }
            mapGraph.buildGraphEdges();

            // 2. Resolve target pointer configurations from memory
            Node* startNode = mapGraph.getNode(startCoords.first, startCoords.second);
            Node* endNode = mapGraph.getNode(endCoords.first, endCoords.second);

            // 3. --- LIVE A* COMPUTATION WITH MICROSECOND BENCHMARKING ---
            std::cout << " -> Booting A* Search Solver Algorithm Engine..." << std::endl;
            
            // Start the high-resolution engine clock tracker
            auto startTimePoint = std::chrono::high_resolution_clock::now();

            std::vector<Node*> finalRoute = PathfindingSolver::runAStar(mapGraph, startNode, endNode);

            // Stop the clock tracker
            auto endTimePoint = std::chrono::high_resolution_clock::now();
            auto executionDuration = std::chrono::duration_cast<std::chrono::microseconds>(endTimePoint - startTimePoint).count();

            // 4. Output computed path configurations right onto your terminal screen
            if (!finalRoute.empty()) {
                std::cout << " -> ROUTING SUCCESS! Time Taken: " << executionDuration << " microseconds" << std::endl;
                std::cout << " -> Path steps found: " << finalRoute.size() << std::endl;
                std::cout << " -> Calculated Coordinate Route Track: ";
                for (size_t i = 0; i < finalRoute.size(); ++i) {
                    std::cout << "(" << finalRoute[i]->row << "," << finalRoute[i]->col << ")";
                    if (i < finalRoute.size() - 1) std::cout << " -> ";
                }
                std::cout << std::endl;
            } else {
                std::cout << " -> ROUTING FAILURE: No clean path exists between coordinates." << std::endl;
            }
            std::cout << "==============================================================\n" << std::endl;

            // 5. --- SEND ENRICHED JSON PACKET WITH PATH DATA & TIME BACK TO BROWSER ---
            // Build an array string of coordinates like: [[0,0],[1,0],[2,0]]
            std::string pathCoordinatesJson = "[";
            for (size_t i = 0; i < finalRoute.size(); ++i) {
                pathCoordinatesJson += "[" + std::to_string(finalRoute[i]->row) + "," + std::to_string(finalRoute[i]->col) + "]";
                if (i < finalRoute.size() - 1) pathCoordinatesJson += ",";
            }
            pathCoordinatesJson += "]";

            std::string json_response = "{\n"
                                        "  \"status\": \"" + std::string(finalRoute.empty() ? "no_path" : "success") + "\",\n"
                                        "  \"execution_time_us\": " + std::to_string(executionDuration) + ",\n"
                                        "  \"path\": " + pathCoordinatesJson + "\n"
                                        "}";

            std::string http_response = 
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: application/json\r\n"
                "Access-Control-Allow-Origin: *\r\n"
                "Content-Length: " + std::to_string(json_response.length()) + "\r\n"
                "Connection: close\r\n\r\n" + 
                json_response;
                
            send(acceptSocket, http_response.c_str(), http_response.length(), 0);
        }
        closesocket(acceptSocket);
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}