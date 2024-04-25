#include "maze.h"

SquareMaze::SquareMaze():width_(0),height_(0),maze_(std::vector<std::vector<squares>>{}){}

void SquareMaze::makeMaze(int width, int height){
    width_ = width;
    height_ = height;
    maze_ = std::vector<std::vector<squares>>{static_cast<size_t>(height)};
    for(std::vector<squares>& v : maze_){
        v = std::vector<squares>{static_cast<size_t>(width)};
    }

    DisjointSets groups;
    groups.addelements(width * height);

    while(groups.size(0) < width * height){
        int y = std::rand() % height;
        int x = std::rand() % width;
        int dir = std::rand() % 2;

        if(y == height-1 && x == width-1){
            continue;
        }
        if(y == height-1){
            dir = 0;
        }else if(x == width-1){
            dir = 1;
        }
        
        int e_0 = y * width + x;
        int e_1 = (y + dir) * width + x + 1 - dir;

        if(groups.find(e_0) != groups.find(e_1)){
            setWall(x, y, dir, false);
            groups.setunion(e_0,e_1);
        }
    }
}

bool SquareMaze::canTravel(int x, int y, int dir) const{
    switch(dir){
        case 0:
            if(x >= 0 && y >= 0 && x < width_ - 1 && y < height_){
                return !maze_[y][x].right;
            }
            break;
        case 1:
            if(x >= 0 && y >= 0 && x < width_ && y < height_ - 1){
                return !maze_[y][x].down;
            }
            break;
        case 2:
            if(x >= 1 && y >= 0 && x < width_ && y < height_){
                return !maze_[y][x-1].right;
            }
            break;
        case 3:
            if(x >= 0 && y >= 1 && x < width_ && y < height_){
                return !maze_[y-1][x].down;
            }
            break;
        default:
            break;
    }
    return false;
}

void SquareMaze::setWall(int x, int y, int dir, bool exists){
    switch(dir){
        case 0:
            if(x >= 0 && y >= 0 && x < width_-1 && y < height_){
                maze_[y][x].right = exists;
            }
            break;
        case 1:
            if(x >= 0 && y >= 0 && x < width_ && y < height_ - 1){
                maze_[y][x].down = exists;
            }
            break;
        default:
            break;
    }
}

std::vector<int> SquareMaze::solveMaze(){
    std::vector<std::vector<int>> visited(height_);
    for (std::vector<int>& v : visited){
        v = std::vector<int>(width_, -1);
    }  
    visited[0][0] = 0;

    std::stack<std::pair<int, int>> to_visit;
    to_visit.push(std::make_pair(0,0));

    while(solved(visited[height_ - 1])) {
        int x = to_visit.top().first;
        int y = to_visit.top().second;
        to_visit.pop();

        if (canTravel(x, y, 0) && visited[y][x+1] < 0){
            to_visit.push(std::make_pair(x+1, y));
            visited[y][x+1] = visited[y][x] + 1;
        } if (canTravel(x, y, 1) && visited[y+1][x] < 0){
            to_visit.push(std::make_pair(x, y+1));
            visited[y+1][x] = visited[y][x] + 1;
        } if (canTravel(x, y, 2) && visited[y][x-1] < 0){
            to_visit.push(std::make_pair(x-1, y));
            visited[y][x-1] = visited[y][x] + 1;
        } if (canTravel(x, y, 3) && visited[y-1][x] < 0){
            to_visit.push(std::make_pair(x, y-1));
            visited[y-1][x] = visited[y][x] + 1;
        }  
    }

    int y = height_ - 1;
    int x = 0;
    int max = -1;
    for (int i = 0; i < width_; i++){
        if(visited[y][i] > max){
            max = visited[y][i];
            x = i;
        }
    }

    std::vector<int> solution{};
    while(visited[y][x] != 0){
        int step = visited[y][x] - 1;
        if (canTravel(x, y, 0) && visited[y][x+1] == step){
            solution.push_back(2);
            x += 1;
        } else if (canTravel(x, y, 1) && visited[y+1][x] == step){
            solution.push_back(3);
            y += 1;
        } else if (canTravel(x, y, 2) && visited[y][x-1] == step){
            solution.push_back(0);
            x -= 1;
        } else if (canTravel(x, y, 3) && visited[y-1][x] == step){
            solution.push_back(1);
            y -= 1;
        }  
    }
    
    for (auto first = solution.begin(),last=solution.end()-1; first < last; first++,last--) {
        std::swap(*first, *last);
    }

    return solution;
}

cs225::PNG* SquareMaze::drawMaze() const{
    cs225::PNG* to_return = new cs225::PNG(width_ * 10 + 1, height_ * 10 + 1);

    for(int y = 0; y < height_ * 10; y++){
        to_return->getPixel(0,y) = cs225::HSLAPixel(0,0,0);
    }

    for(int x = 10; x < width_ * 10; x++){
        to_return->getPixel(x,0) = cs225::HSLAPixel(0,0,0);
    }

    for(int y = 0; y < height_; y++){
        for(int x = 0; x < width_; x++){
            if(maze_[y][x].right){
                for(int k = 0; k <= 10; k++){
                    to_return->getPixel((x+1)*10,y*10+k) = cs225::HSLAPixel(0,0,0);
                }
            }
            if(maze_[y][x].down){
                for(int k = 0; k <= 10; k++){
                    to_return->getPixel(x*10+k, (y+1)*10) = cs225::HSLAPixel(0,0,0);
                }
            }
        }
    }

    return to_return;
}

cs225::PNG* SquareMaze::drawMazeWithSolution(){
    cs225::PNG* to_return = drawMaze();

    std::vector<int> solution = solveMaze();

    int x = 5;
    int y = 5;

    for(int i : solution){
        switch(i){
            case 0:
                for(int i = 0; i < 10; i++){
                    to_return->getPixel(x,y) = cs225::HSLAPixel(0,1,0.5);
                    x++;
                }
                to_return->getPixel(x,y) = cs225::HSLAPixel(0,1,0.5);
                break;
            case 1:
                for(int i = 0; i < 10; i++){
                    to_return->getPixel(x,y) = cs225::HSLAPixel(0,1,0.5);
                    y++;
                }
                to_return->getPixel(x,y) = cs225::HSLAPixel(0,1,0.5);
                break;
            case 2:
                for(int i = 0; i < 10; i++){
                    to_return->getPixel(x,y) = cs225::HSLAPixel(0,1,0.5);
                    x--;
                }
                to_return->getPixel(x,y) = cs225::HSLAPixel(0,1,0.5);
                break;
            case 3:
                for(int i = 0; i < 10; i++){
                    to_return->getPixel(x,y) = cs225::HSLAPixel(0,1,0.5);
                    y--;
                }
                to_return->getPixel(x,y) = cs225::HSLAPixel(0,1,0.5);
                break;
            default:
                break;
        }
    }

    for(int k = 0; k < 9; k++){
        to_return->getPixel(x-4+k, y+5) = cs225::HSLAPixel(1,1,1);
    }
    
    return to_return;
}