/* 
maze.cpp
*/

#include <iostream>
#include <fstream>
#include "queue.h"
#include "maze.h"

using namespace std;


Maze::Maze() {
  // Complete this function
  numRow = 0;
  numCol = 0;
  maze_ = NULL;
}
Maze::~Maze() {
  // Complete this function
  if (maze_ != NULL){
    for(int i = 0; i<numRow; i++){
      delete [] maze_[i];
    }
    delete [] maze_;
  }
}
// Intializes the maze from the given file.
// Expects the appropriate format from the assignment
// Returns true, if there was an error reading the file,
// false otherwise
bool Maze::read_maze(char* filename) {
  // Complete this function
  ifstream infile(filename);
  if (infile.fail()){
    Error = 1;
    return true;
  }

  infile >> numRow >> numCol;
  infile.ignore();

  maze_ = new char*[numRow];
  for (int i=0; i<numRow; i++){
    maze_[i] = new char[numCol + 1];
  }

  string line;
  for (int j=0; j<numRow; j++){
    getline(infile, line);
    if (line.size() < static_cast<size_t>(numCol)){
      Error = 1;
      return true;
    }
    for(int k=0; k<numCol; k++){
      maze_[j][k] = line [k];
    }
    maze_[j][numCol] = '\0';
  }

  int sCount = 0;
  int fCount = 0;
  for(int m=0; m<numRow; m++){
    for (int n=0; n<numCol; n++){
      char x = maze_[m][n];
      if (x=='S'){
        sCount++;
        startLoc.row = m;
        startLoc.col = n;
      }
      else if (x=='F'){
        fCount++;
        finishLoc.row = m;
        finishLoc.col = n;
      }
      else if (x != '.' and x != '#'){
        Error = 2;
        return true;
      }
    }
  }

  if (sCount != 1 or fCount != 1){
    Error = 3;
    return true;
  }
  return false;
}

// Prints the maze to cout using the format
// specified in the assignment
void Maze::print_maze() const {
  for(int i=0; i<numRow; i++){
    cout << maze_[i] << endl;
  }

}

void Maze::solution(){
  bool** visited = new bool* [numRow];
  for(int j=0; j<numRow; j++){
    visited[j] = new bool[numCol];
    for(int k=0; k<numCol; k++){
      visited[j][k] = false;
    }
  }

  Location** predecessor = new Location* [numRow];
  for(int j=0; j<numRow; j++){
    predecessor[j] = new Location[numCol];
    for(int k=0; k<numCol; k++){
      predecessor[j][k] = {-1,-1};
    }
  }

  int rowmove[4]= {-1,0,1,0};
  int colmove[4]= {0,-1,0,1};
  Queue q;
  visited[startLoc.row][startLoc.col] = true;
  q.add_to_back(startLoc);
  bool end = false;
  while(q.is_empty() == false){
    Location cur = q.remove_from_front();
    if((cur.row == finishLoc.row) and (cur.col == finishLoc.col)){
      end = true;
      break;
    }
    for (int i=0; i<4; i++){
      int nextrow = cur.row + rowmove[i];
      int nextcol = cur.col + colmove[i];
      if ((nextrow >=0) and(nextrow < numRow) and (nextcol >=0) and(nextcol < numCol)){
        char nextpoint = maze_[nextrow][nextcol];
        if(((nextpoint=='.') or (nextpoint=='F' ))and !visited[nextrow][nextcol]){
          visited[nextrow][nextcol] = true;
          predecessor[nextrow][nextcol] = cur;
          Location newpoint = {nextrow, nextcol};
          q.add_to_back(newpoint);
        }
      }
    }
  }
  if (end){
    cout << numRow << " " << numCol << endl;
    Location prevpoint = finishLoc;
    while ((prevpoint.row != startLoc.row) or (prevpoint.col != startLoc.col)){
      if ((maze_[prevpoint.row][prevpoint.col] != 'S') and (maze_[prevpoint.row][prevpoint.col] != 'F')){
        maze_[prevpoint.row][prevpoint.col] = '*';
      }
      prevpoint = predecessor[prevpoint.row][prevpoint.col];
    }
  }
  else {
    cout << "No path could be found!" << endl;
  }
  for (int i=0; i<numRow; i++){
    delete [] visited[i];
    delete [] predecessor[i];
  }
  delete [] visited;
  delete [] predecessor;
}
