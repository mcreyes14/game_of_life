#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "func.h"
using namespace std;

void writePBM(const string &filename, vector<int> &board, int Nrows, int Ncols)
{
    ofstream file;
    file.open(filename);
    file << "P1 " << endl;
    file << Ncols << " " << Nrows << endl;
    int lengthCounter = 0;
    for( int i=0; i<Nrows; i++ ) {
        for( int j=0; j<Ncols; j++ ) {
            file << " " << board[Ncols*i+j];
            // Limit the line length
	    // There can be no more than 70 characters per line
            lengthCounter++;
            if( lengthCounter == 30 ) {
                file << endl;
                lengthCounter = 0;
            }
        }
    }
    file << endl;
    
}


