#include "matrix.h"


Matrix::Matrix(const Matrix& other){
            row=other.row;
            column=other.column;
            matrix=std::vector<std::vector<double>>(row, std::vector<double>(column,0));
            for(int i=0;i<row; i++){
                for(int j=0; j<column; j++){

                    matrix[i][j]=other.matrix[i][j];

                }
            }



        }



Matrix::Matrix(int i, int j){
    row=i;
    column=j;
    matrix=std::vector<std::vector<double>>(i, std::vector<double>(j,0));


}



Matrix matrixMultiply(Matrix A, Matrix B){


    Matrix C(A.row, B.column);
    int Crow=A.row;
    int Ccolumn=B.column;

    for(int i=0; i<Crow; i++){
        for(int j=0; j<Ccolumn; j++){
            double result=0;
            for(int k=0; k<A.column; k++){
                result+=A.matrix[i][k]*B.matrix[k][j];
              


            }

            C.matrix[i][j]=result;



        }


    }



    return C;


} 