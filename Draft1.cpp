#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>
#include <stack>
#include <algorithm>

// Main Website Consulted: https://www.geeksforgeeks.org/dsa/8-puzzle-problem-using-branch-and-bound/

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
    {{1,6,7},{5,0,3},{4,8,2}}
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


void outputPuzzle(const vector<vector<int>>& puzzle) {
    cout << endl;
    for (const auto& row : puzzle) {
        for (int tile : row) {
            cout << tile << " ";
        }
        cout << endl;
    }
    cout << endl;
}



int main() {

    // I modeled the main function to look identical to the python code given in the instructions
    cout << "Welcome to the eight-puzzle solver! Enter (1) to use an existing puzzle, or (2) to create your own!" << endl;
    PuzzleState userPuzzle;

    int choice;
    cin >> choice;

    if (choice == 1) {
        cout << "Select a difficulty!" << endl;
        cout << "Difficulty: Trivial (0)" << endl;
        outputPuzzle(DEFAULT_PUZZLES[0]);
        cout << "Difficulty: Very Easy (1)" << endl;
        outputPuzzle(DEFAULT_PUZZLES[1]);
        cout << "Difficulty: Easy (2)" << endl;
        outputPuzzle(DEFAULT_PUZZLES[2]);
        cout << "Difficulty: Doable (3)" << endl;
        outputPuzzle(DEFAULT_PUZZLES[3]);
        cout << "Difficulty: Hard (4)" << endl;
        outputPuzzle(DEFAULT_PUZZLES[4]);
        cout << "Difficulty: Jesus Christ (5)" << endl;
        outputPuzzle(DEFAULT_PUZZLES[5]);
        
        cin >> choice;

        if (choice == 0) {
            // Need to overload '=' operator to properly assign it...
            userPuzzle.board = DEFAULT_PUZZLES[0];
            cout << "Here is your selected puzzle!" << endl;
            outputPuzzle(userPuzzle.board);
        }

        else if (choice == 1) {
            // Need to overload '=' operator to properly assign it...
            userPuzzle.board = DEFAULT_PUZZLES[1];
            cout << "Here is your selected puzzle!" << endl;
            outputPuzzle(userPuzzle.board);
        }

        else if (choice == 2) {
            // Need to overload '=' operator to properly assign it...
            userPuzzle.board = DEFAULT_PUZZLES[2];
            cout << "Here is your selected puzzle!" << endl;
            outputPuzzle(userPuzzle.board);
        }

        else if (choice == 3) {
            // Need to overload '=' operator to properly assign it...
            userPuzzle.board = DEFAULT_PUZZLES[3];
            cout << "Here is your selected puzzle!" << endl;
            outputPuzzle(userPuzzle.board);
        }

        else if (choice == 4) {
            // Need to overload '=' operator to properly assign it...
            userPuzzle.board = DEFAULT_PUZZLES[4];
            cout << "Here is your selected puzzle!" << endl;
            outputPuzzle(userPuzzle.board);
        }

        else if (choice == 5) {
            // Need to overload '=' operator to properly assign it...
            userPuzzle.board = DEFAULT_PUZZLES[5];
            cout << "Here is your selected puzzle!" << endl;
            outputPuzzle(userPuzzle.board);
        }
    }

    else {
        // Implement logic to let user decide their own puzzle
        return 0;
    }


    cout << "Select algorithm:\n";
    cout << "(1) Uniform Cost Search\n";
    cout << "(2) A* with Misplaced Tile Heuristic\n";
    cout << "(3) A* with Manhattan Distance Heuristic\n";

    int algorithm;
    cin >> algorithm;

    if (algorithm == 1) {
        
    }

    else if (algorithm == 2) {
        
    }

    else if (algorithm == 3) {
        
    }



    return 0;
}