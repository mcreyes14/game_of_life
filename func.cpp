#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <fstream>
#include <limits>
#include "func.h"

using namespace std;

vector<int> createMatrix(int nRows,int nCols,bool show){

    int entries = nRows*nCols;
    vector <int> ret(entries);

    if (show){
        print2dArray(ret,nRows,nCols);
    }

    return ret;
}

void print2dArray(vector<int> &x, int nRows, int nCols ){
    cout << "x=" << endl;
    for( int i=0; i<nRows; i++ ) {
        for( int j=0; j<nCols; j++ ) {
            cout << " " << x[nCols*i+j];
        }
        cout << endl;
    }
}

// create map
vector<int> createRandomMap(int nRows, int nCols){

    double cell;
    vector<int> map = createMatrix(nRows,nCols,false);
    int mapLength = map.size();
    srand(time(NULL));
    for(int i=0;i<mapLength;i++){
        cell = double(rand())/double(RAND_MAX);

        if (cell >= 0.5){
            map[i] = 1;
        }
    }
    //print2dArray(map,nRows,nCols);
    return map;
}

// retrieve map
vector<int> retrieveMap(const string &filename){
    ifstream fileMap;
    int cellData;

    fileMap.open(filename,ios::binary);

    if (fileMap.is_open()){
        cout << "file " << filename << " open successfully." << endl;
    } else {
        cout << "file " << filename << " does not exist." << endl;
        exit(-1);
    }

    string formatMap;
    fileMap >> formatMap;
    if (formatMap == "P1"){
        cout<<"format: P1 successfully retrieved."<<endl;
    } else {
        cout<<"incorrect format detected, must be P1."<<endl;
        exit(-1);
    }

    int nRows,nCols;
    fileMap>>nCols;
    fileMap>>nRows;

    // test cell value
    int entries = nRows*nCols;
    vector<int> ret(entries);

    for (int i = 0;i < entries;i++){
        fileMap>>ret[i];
    }

    fileMap.close();

    return ret;
}

// retrieve rows and columns
int getRows(const string &filename){
    ifstream fileMap;
    int cellData;

    fileMap.open(filename,ios::binary);

    if (fileMap.is_open()){
        cout << "file " << filename << " open successfully." << endl;
    } else {
        cout << "file " << filename << " does not exist." << endl;
        exit(-1);
    }

    string formatMap;
    fileMap >> formatMap;
    if (formatMap == "P1"){
        cout<<"format: P1 successfully retrieved."<<endl;
    } else {
        cout<<"incorrect format detected, must be P1."<<endl;
        exit(-1);
    }

    int nRows,nCols;
    fileMap>>nCols;
    fileMap>>nRows;

    fileMap.close();
    
    return nRows;
}

int getColumns(const string &filename){
    ifstream fileMap;
    int cellData;

    fileMap.open(filename,ios::binary);

    if (fileMap.is_open()){
        cout << "file " << filename << " open successfully." << endl;
    } else {
        cout << "file " << filename << " does not exist." << endl;
        exit(-1);
    }

    string formatMap;
    fileMap >> formatMap;
    if (formatMap == "P1"){
        cout<<"format: P1 successfully retrieved."<<endl;
    } else {
        cout<<"incorrect format detected, must be P1."<<endl;
        exit(-1);
    }

    int nRows,nCols;
    fileMap>>nCols;
    fileMap>>nRows;

    fileMap.close();    
    return nCols;
}
// update map
vector<int> nextGen(vector<int> &map,int nRows,int nCols){
    int entries = map.size();
    int target,cellCount,cellInside,futureCell;
    vector<int> next_map(entries);

    for (int i=0;i<nRows;i++){
        for(int j=0;j<nCols;j++){
            target=nCols*i+j;
            
            cellInside = map[target];
            cellCount= countCells(map,nRows,nCols,i,j,target);
            futureCell = rules(cellInside,cellCount);

            next_map[target] = futureCell;
        }
    }

    return next_map;
}

int countCells(vector<int> map,int nRows,int nCols,int row,int col,int target){
    int ret = 0;
    int neighbor,curRow,curCol,cellAlive;
    //cout << "tar: " << target << " at row,col: " << row << "," << col << endl;
    for (int i=(-1);i<2;i++){
        for (int j=(-1);j<2;j++){
            curRow=row+i;
            curCol=col+j;
            neighbor=nCols*curRow+curCol;
            if (neighbor!=target && ((curRow>=0 && curCol>=0)&&(curRow<nRows && curCol<nCols))){
                cellAlive=map[neighbor];
                if (cellAlive==1){
                    ret++;
                }
            }
        }
    }

    //cout << "cells alive around target: " << ret << endl;

    return ret;
}

int rules(int cellIn,int cellOut){
    int ret;
    if(cellOut<2){
        ret=0;
    }else if(cellOut==2){
        ret=cellIn;
    }else if(cellOut==3){
        ret = 1;
    }else{
        ret = 0;
    }

    return ret;
}