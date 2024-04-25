/**
 * @file puzzle.cpp
 * Implementation of puzzle class.
 */
#include "puzzle.h"

//part 1
PuzzleState::PuzzleState(){}

PuzzleState::PuzzleState(const std::array<uint8_t, 16> state):puzzle_(state){}

std::array<uint8_t, 16> PuzzleState::asArray() const{
    return puzzle_;
}

bool PuzzleState::operator==(const PuzzleState &rhs) const{
    return rhs.puzzle_ == puzzle_;
}

bool PuzzleState::operator!=(const PuzzleState &rhs) const{
    return !(rhs == *this);
}

bool PuzzleState::operator<(const PuzzleState &rhs) const{
    for(size_t i = 0; i < puzzle_.size(); i++){
        if(rhs.puzzle_[i] != puzzle_[i]){
            return rhs.puzzle_[i] > puzzle_[i];
        }
    }
    return false;
}

PuzzleState PuzzleState::getNeighbor(Direction direction) const{
    size_t zero_idx = 16;
    std::array<uint8_t, 16> copy{};
    for(size_t i = 0; i < puzzle_.size(); i++){
        if(puzzle_[i] == 0){
            zero_idx = i;
        }
        copy[i] = puzzle_[i];
    }
    
    if(zero_idx == 16){
        std::cout << "uh oh" << std::endl;
        return PuzzleState(std::array<uint8_t,16>{});
    }
    
    switch(direction) {
        case Direction::UP:
            if(zero_idx >= 12 && zero_idx < 16){
                return PuzzleState(std::array<uint8_t,16>{});
            }

            copy[zero_idx] = copy[zero_idx+4];
            copy[zero_idx+4] = 0;
            return PuzzleState(copy);
            break;
        case Direction::DOWN:
            if(zero_idx >= 0 && zero_idx < 4){
                return PuzzleState(std::array<uint8_t,16>{});
            }
            
            copy[zero_idx] = copy[zero_idx-4];
            copy[zero_idx-4] = 0;
            return PuzzleState(copy);
            break;
        case Direction::LEFT:
            if(zero_idx % 4 == 3){
                return PuzzleState(std::array<uint8_t,16>{});
            }
            
            copy[zero_idx] = copy[zero_idx+1];
            copy[zero_idx+1] = 0;
            return PuzzleState(copy);
            break;
        case Direction::RIGHT:
            if(zero_idx % 4 == 0){
                return PuzzleState(std::array<uint8_t,16>{});
            }
            
            copy[zero_idx] = copy[zero_idx-1];
            copy[zero_idx-1] = 0;
            return PuzzleState(copy);
            break;
        default:
            return PuzzleState(std::array<uint8_t,16>{});
        }
}

std::vector<PuzzleState> PuzzleState::getNeighbors() const{
    std::vector<PuzzleState> to_return{};

    PuzzleState Up = getNeighbor(Direction::UP);
    if(Up.puzzle_[0] != 0 || Up.puzzle_[1] != 0){
        to_return.push_back(Up);
    }
    PuzzleState Down = getNeighbor(Direction::DOWN);
    if(Down.puzzle_[0] != 0 || Down.puzzle_[1] != 0){
        to_return.push_back(Down);
    }
    PuzzleState Left = getNeighbor(Direction::LEFT);
    if(Left.puzzle_[0] != 0 || Left.puzzle_[1] != 0){
        to_return.push_back(Left);
    }
    PuzzleState Right = getNeighbor(Direction::RIGHT);
    if(Right.puzzle_[0] != 0 || Right.puzzle_[1] != 0){
        to_return.push_back(Right);
    }

    return to_return;
}

int PuzzleState::manhattanDistance(const PuzzleState desiredState) const{
    int dist = 0;

    for(int i = 0; i < 16; i++){
        if(puzzle_[i] == 0){
            continue;
        }
        for(int d = 0; d < 16; d++){
            if(puzzle_[i] == desiredState.puzzle_[d]){
                int x = abs((i % 4) - (d % 4));
                int y = abs((i / 4) - (d / 4));
                dist += x + y;
                break;
            }
        }
    }
    
    return dist;
}



//part 2
std::vector<PuzzleState> solveAstar(const PuzzleState& startState, const PuzzleState &desiredState, size_t *iterations){
    std::cout << "started solving" <<std::endl;
    auto my_comp = [](const Puzzle_solver& first, const Puzzle_solver& second){
        if(second.score_ + second.dist_ == first.score_ + first.dist_){
            return first < second;
        }
        
        return first.score_ + first.dist_ < second.score_ + second.dist_;
    };

    if(iterations){*iterations = 0;} 
    std::set<Puzzle_solver> visited{};
    std::set<Puzzle_solver, decltype(my_comp)> to_visit(my_comp);
    visited.insert(Puzzle_solver(startState, nullptr, 0, startState.manhattanDistance(desiredState)));
    to_visit.insert(Puzzle_solver(startState, nullptr, 0, startState.manhattanDistance(desiredState)));

    Puzzle_solver cur;

    while(!to_visit.empty()){
        if(iterations){
            (*iterations)++;
            if(*iterations % 100000 == 0){
                std::cout << visited.size() << std::endl;
            }
        } 

        cur = *to_visit.begin();
        to_visit.erase(to_visit.begin());
        // if(cur.manhattanDistance(desiredState) == 56){
        //     int row = 0;
        //     for(auto i : cur.asArray()){
        //         row = (row + 1) % 4;
        //         std::cout << unsigned(i) << ", ";
                
        //         if(row == 0){
        //             std::cout << std::endl;
        //         }
        //     }
        //     std::cout << "-----------" <<std::endl;
        // }
        

        if(cur == desiredState){
            std::cout << "solution found" <<std::endl;
            std::vector<PuzzleState> solution{cur};
            while(cur.parent_){
                cur = *(cur.parent_);
                solution.push_back(cur);
            }
            
            for (auto first = solution.begin(),last=solution.end()-1; first < last; first++,last--) {
                std::swap(*first, *last);
            }

            std::cout << "solution made" <<std::endl;
            return solution;
        }

        std::vector<PuzzleState> neighbors = cur.getNeighbors();

        const Puzzle_solver* parent = &*visited.find(cur);
        for(auto i : neighbors){
            auto neighbor_visited = visited.find(i);
            Puzzle_solver temp = Puzzle_solver(i, parent, parent->dist_ + 1, i.manhattanDistance(desiredState));

            if(neighbor_visited == visited.end()){
                visited.insert(temp);
                to_visit.insert(temp);
            } else if(my_comp(temp, *neighbor_visited)){
                neighbor_visited->parent_ = temp.parent_;
                neighbor_visited->dist_ = temp.dist_;
                neighbor_visited->score_ = temp.score_;
                
                auto neighbor_queued = to_visit.find(i);
                if(neighbor_queued != to_visit.end()){
                    to_visit.erase(neighbor_queued);
                }
                to_visit.insert(temp);
            }
        }
    }

    std::cout << "solution not found" <<std::endl;
    return std::vector<PuzzleState>{};
}

std::vector<PuzzleState> solveBFS(const PuzzleState &startState, const PuzzleState &desiredState, size_t *iterations){
    if(iterations){
        *iterations = 0;
    } 
    std::set<Puzzle_solver> visited{};
    std::queue<Puzzle_solver> to_visit{};
    visited.insert(Puzzle_solver(startState));
    to_visit.push(Puzzle_solver(startState));

    Puzzle_solver cur;

    while(!to_visit.empty()){
        if(iterations){
            (*iterations)++;
        } 

        cur = to_visit.front();
        to_visit.pop();

        if(cur.asArray() == desiredState.asArray()){
            std::vector<PuzzleState> solution{cur};
            while(cur.parent_){
                cur = *(cur.parent_);
                solution.push_back(cur);
            }
            
            for (auto first = solution.begin(),last=solution.end()-1; first < last; first++,last--) {
                std::swap(*first, *last);
            }

            return solution;
        }

        std::vector<PuzzleState> neighbors = cur.getNeighbors();

        const Puzzle_solver* parent = (visited.find(cur) != visited.end()) ? &*visited.find(cur) : nullptr;
        for(auto i : neighbors){
            if(visited.count(i) == 0){
                Puzzle_solver next(i, parent);
                to_visit.push(next);
                visited.insert(next);
            }
        }
    }

    return std::vector<PuzzleState>{};
}