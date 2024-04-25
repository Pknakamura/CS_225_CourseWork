#include "PuzzleAnimation.h"
#include "puzzle.h"
#include <iostream>

bool isSolvable(int puzzle[]){
    int parity = 0;
    int gridWidth = 4;
    int row = 0; // the current row we are on
    int blankRow = 0; // the row with the blank tile

    for (int i = 0; i < 4; i++)
    {
        if (i % gridWidth == 0) { // advance to next row
            row++;
        }
        if (puzzle[i] == 0) { // the blank tile
            blankRow = row; // save the row on which encountered
            continue;
        }
        for (int j = i + 1; j < 4; j++)
        {
            if (puzzle[i] > puzzle[j] && puzzle[j] != 0)
            {
                parity++;
            }
        }
    }

    if (gridWidth % 2 == 0) { // even grid
        if (blankRow % 2 == 0) { // blank on odd row; counting from bottom
            return parity % 2 == 0;
        } else { // blank on even row; counting from bottom
            return parity % 2 != 0;
        }
    } else { // odd grid
        return parity % 2 == 0;
    }
}



int main(int argc, const char **argv) {
    size_t iterator;

    int test[] = {0,12,9,13,15,11,10,14,3,7,2,5,4,8,6,1};
    std::cout << isSolvable(test) << std::endl;

    auto sol = solveAstar(
        PuzzleState({0,12,9,13,15,11,10,14,3,7,2,5,4,8,6,1}),
        PuzzleState({1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,0}),
        &iterator);

    for(auto b : sol){
        int row = 0;
        for(auto i : b.asArray()){
            row = (row + 1) % 4;
            std::cout << unsigned(i) << ", ";
            
            if(row == 0){
                std::cout << std::endl;
            }
        }
        std::cout << "-----------" <<std::endl;
    }

    std::cout << iterator << std::endl;
    PuzzleAnimation ani("<path to image>", sol);
    //ani.writeToFile("puzzle.svg");
    return 0;
}
