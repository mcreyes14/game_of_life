#include <iostream>
#include "func.h"
#include <string>
#include <ctime>
#include <cstdlib>

using namespace std;

int main(){

    cout << "Compiled." << endl;

    int nRows,nCols;
    vector<int> map;

    // retrieve map determined
    bool choice = true;
    if (choice){
        string filenameTar = "glider.pbm";
        map = retrieveMap(filenameTar);
        nRows=getRows(filenameTar);
        nCols=getColumns(filenameTar);
    } else{
        nRows=100;
        nCols=150;
        map = createRandomMap(nRows,nCols);
    }
    // save pbm
    //string fileName = "out.pbm";
    //writePBM(fileName,map,nRows,nCols);

    // test indexing of vector
    for( int generation=0; generation<1500; generation++ ) {
        char filename[256];
        sprintf(filename, "anim/output%04d.pbm", generation);
        writePBM(string(filename), map, nRows, nCols);
        map = nextGen(map,nRows,nCols);
    }

    return 0;
}