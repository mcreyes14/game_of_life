// header file for Life project.
#pragma once // single compilation
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

void writePBM(const std::string &filename,std::vector<int> &board, int Nrows, int Ncols);

std::vector<int> createMatrix(int nRows,int nCols,bool show);
std::vector<int> createRandomMap(int nRows, int nCol);
std::vector<int> retrieveMap(const std::string &filename);
std::vector<int> nextGen(std::vector<int> &map,int nRows,int nCols);

int getColumns(const std::string &filename);
int getRows(const std::string &filename);
int countCells(std::vector<int> map,int nRows,int nCols,int row,int col,int target);
int rules(int cellIn,int cellOut);

void print2dArray( std::vector<int> &x, int nRows, int nCols );