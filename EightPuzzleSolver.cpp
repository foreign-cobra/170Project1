#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>
#include <stack>
#include <algorithm>

using namespace std;

// Implemented 5 possible difficulties that the user can choose
const vector<vector<vector<int>>> DEFAULT_PUZZLES = {
    // 0: Trivial
    {{1,2,3},{4,5,6},{7,8,0}},

    // 1: Very Easy
    {{1,2,3},{4,5,6},{0,7,8}},

    // 2: Easy
    {{1,2,3},{5,0,6},{4,7,8}},

    // 3: Doable
    {{1,3,6},{5,0,2},{4,7,8}},

    // 4: Hard
    {{1,3,6},{5,0,7},{4,8,2}},

    // 5: Jesus Christ
    {{0,7,2},{4,6,1},{3,5,8}}
};

// We hardcode the solution, can be changed for N x N puzzles with a double FOR loop!
 const vector<vector<int>> SOLUTIONBOARD = {{1, 2, 3},{4, 5, 6},{7, 8, 0}};


struct PuzzleState {
    // Each index in the vector has a vector, making a board size of N x N
    vector<vector<int>> board;

    // Requires overloading the '==' to determine if the puzzle state is the solution
    bool operator==(const PuzzleState& Solution) const {
        return board == Solution.board;
    }
};

struct Node {
    int heuristic;
    PuzzleState currentState;
    int cost;            // This is g(n)!
    Node* previousNode;  
    
    Node(int h, PuzzleState s, int c, Node* p) : heuristic(h), currentState(s), cost(c), previousNode(p) {}
    
    // We calculate the heuristic and add it to the existing cost, then we find which state we should take next
    int f() const { 
        return cost + heuristic; 
    } 

    // Need to overload the '>' operator to determine which cost is lower!
    bool operator>(const Node& other) const {
        return f() > other.f();
    }
};

//https://www.geeksforgeeks.org/cpp/type-inference-in-c-auto-and-decltype/
// Used geeksforgeeks website for a refresher on how to use the "auto" keyword
void outputPuzzle(const vector<vector<int>>& userPuzzle) {
    cout << endl;
    for (const auto& row : userPuzzle) {
        for (int number : row) {
            cout << number << " ";
        }
        cout << endl;
    }
    cout << endl;
}

// This is the "board_to_tuple" function in the python example for the instructions. Boards need to be in a readable format
// https://www.geeksforgeeks.org/cpp/type-inference-in-c-auto-and-decltype/
string boardToString(const PuzzleState& state) {
    string s;
    for (auto& row : state.board) {
        for (int num : row) s += to_string(num) + ",";
    }
    return s;
}

int computeHeuristic(const PuzzleState& state, int heuristicType) {
    int h = 0;
    // For the Misplaced Tile heuristic, we check every tile, and if the tile is not correct, we increment h
    if (heuristicType == 1) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (state.board[i][j] != 0 && state.board[i][j] != SOLUTIONBOARD[i][j]) {
                    h++;
                }
            }
        }
    }

    // For the Manhatten Distance heuristic, we determine which row and column the value belongs to, then calculate the distance
    else if (heuristicType == 2) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                int value = state.board[i][j];
                if (value != 0) {
                    int goalRow = (value - 1) / 3;
                    int goalCol = (value - 1) % 3;
                    // https://www.datacamp.com/tutorial/manhattan-distance
                    // Used this website to calculate manhatten distance
                    h += abs(i - goalRow) + abs(j - goalCol);
                }
            }
        }
    }
    return h;
}

// Uniform cost Search algorithm
// https://www.geeksforgeeks.org/dsa/uniform-cost-search-dijkstra-for-large-graphs/
// used this geeksforgeeks website to use as skeleton code for UCS. 
// Website implementation is for graphs, this implementation is heavily movdified to work for 3 x 3 tables
// Here we use the same function and variable names from the python example in the project instructions
// Although the name is uniformCostSearch, this function also performs the other two A* heuristic searches based on the 
// "heuristic" parameter. 
PuzzleState uniformCostSearch(PuzzleState puzzle, int heuristic) {
    priority_queue<Node, vector<Node>, greater<Node>> minHeap;
    
    // Bug here... I forgot to  compute the heuristic for the initial state
    // Initial node had g(n) + 1 or g)(n) + 2 instead of g(n) + f(n). 
    // We need to call computeHeuristic at the beginning to get an accurate estimate

    int startHeuristic = computeHeuristic(puzzle, heuristic);
    Node startNode(startHeuristic, puzzle, 0, nullptr);

    unordered_set<string> repeatedStates;
    minHeap.push(startNode);

    int maxQueueSize = 1;
    int nodesExpanded = 0;

    // General Search algorithm starts here!
    while (!minHeap.empty()) {
        Node current = minHeap.top();
        minHeap.pop();

        string stateString = boardToString(current.currentState);
        if (repeatedStates.count(stateString)) continue; // If state is repeated... ignore, don't push onto minHeap
        repeatedStates.insert(stateString);              // If state is not repeated... push onto minHeap

        nodesExpanded = nodesExpanded + 1;

        if (current.currentState.board == SOLUTIONBOARD) {
            cout << "Solution found with cost: " << current.cost << endl;
            cout << "Number of nodes expanded: " << nodesExpanded << endl;
            cout << "Max queue size: " << maxQueueSize << endl;
            
            // Now that solution is found, we backtrack using the "previous" pointer in node and at it to a stack to print
            stack<PuzzleState> solutionPath;
            Node* nodePointer = &current;
            while (nodePointer != nullptr) {
                solutionPath.push(nodePointer->currentState); // Look at the previous pointers to trace backwards to the intial state
                nodePointer = nodePointer->previousNode;
            }

            cout << "Solution Traceback:" << endl;
            while (!solutionPath.empty()) {
                // Keep popping from the stack, so the solution will be outputted in the correct order!
                outputPuzzle(solutionPath.top().board); 
                solutionPath.pop();
            }

            return current.currentState;
        }


        // From here... the solution has not been found. We must explore all 4 possible, legal directions,
        // and expand the nodes
        // In the eight-puzzle, we can only swap the blank space with another panel. 
        // The most amount of moves is 4 (blank tile is in the middle) and the least amount of moves is 2
        // (blank tile is in a corner)
        // So first, we find the blank tile and find all possible moves
        // This part of the code is called expanding the possible nodes to choose

        int blankRow = 0;
        int blankColumn = 0;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (current.currentState.board[i][j] == 0) {
                    blankRow = i;
                    blankColumn = j;
                }
            }
        }

        // Define four possible directions (not always legal)
        // (-1, 0) - Move left
        // (1, 0) - Move right
        // (0, -1) - Move up
        // (0, 1) - Move down
        vector<pair<int,int>> possibleMoves = {{-1,0},{1,0},{0,-1},{0,1}};
        for (auto move : possibleMoves) {
            int newRow = blankRow + move.first;
            int newColumn = blankColumn + move.second;

            // Determine if move is legal
            if (newRow <= 2 && newRow >= 0 && newColumn <= 2 && newColumn >= 0) {
                PuzzleState newState = current.currentState;
                swap(newState.board[blankRow][blankColumn], newState.board[newRow][newColumn]);
                string newString = boardToString(newState);
            
                if (repeatedStates.count(newString) == 0) {
                    // Fixed memory leak bug, only needs to create a node, no memory allocation necessary
                    // The new move creates a node with additional cost, new state, and current as its previous state
                    int computedHeuristic = computeHeuristic(newState, heuristic);
                    Node* newNode = new Node(computedHeuristic, newState, current.cost + 1, new Node(current));
                    minHeap.push(*newNode);
                    maxQueueSize = max(maxQueueSize, (int)minHeap.size());
                }
            }
        }
    }

    cout << "No solution found" << endl;
    return puzzle;
}


int main() {

    // I modeled the main function to look nearly identical to the python code given in the instructions
    cout << "Welcome to the eight-puzzle solver! Enter (1) to use an existing puzzle, or (2) to create your own!" << endl;
    PuzzleState userPuzzle;

    int choice;
    cin >> choice;

    // Users are given 5 difficulties for the program to solve (from the instructions)
    if (choice == 1) {
        cout << "Select a difficulty! Trivial(0), Very Easy(1), Easy(2), Doable(3), Hard(4), Jesus Christ(5)" << endl;
        for (int i = 0; i <= 5; i++) {
            cout << "Difficulty: " << i << endl;
            outputPuzzle(DEFAULT_PUZZLES[i]);
        }

        cin >> choice;

        // Whatever the user chooses, it is assigned to the variable "userPuzzle" and then used in the algorithm search function
        if (choice >= 0 && choice <= 5) {
            userPuzzle.board = DEFAULT_PUZZLES[choice];
            cout << "Here is your selected puzzle!" << endl;
            outputPuzzle(userPuzzle.board);
        }
        else {
            cout << "ERROR: Invalid selection. Terminating..." << endl;
            return 1;
        }
    }


    else {
        // Bug here... need to resize the user puzzle or else we're assigning numbers to a vector with the size of 0!
        // https://cplusplus.com/reference/vector/vector/resize/
        userPuzzle.board.resize(3, vector<int>(3, 0));
        cout << "Enter your puzzle, one row at a time" << endl;

        for (int i = 0; i < 3; i++) {
            cout << "Enter row " << i + 1 << ": ";
            for (int j = 0; j < 3; j++) {
                cin >> choice;
                userPuzzle.board[i][j] = choice;
            }
        }

        // User needs to input 3 numbers for each row. It is outputted after to ensure the puzzle looks correct

        cout << "Here is your new puzzle!" << endl;
        outputPuzzle(userPuzzle.board);
    }

    // Creating the puzzle is done. Now it's time to design the search algorithm. We start with Uniform Cost Search

    // Here the user can choose which algorithnm to use. To start, we implement the simplest, the uniform cost search algorithm
    cout << "Select algorithm:" << endl;
    cout << "Uniform Cost Search(0)" << endl;
    cout << "A* with Misplaced Tile Heuristic(1)" << endl;
    cout << "A* with Manhattan Distance Heuristic(2)" << endl;

    int heuristic;
    cin >> heuristic;

    uniformCostSearch(userPuzzle, heuristic);

    return 0;
}