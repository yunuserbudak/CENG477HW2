#include <iostream>
#include "matrix.h"



int main(){
    Matrix A(2,3), B(3,2);
    A.matrix[0][0]=1,A.matrix[0][1]=3,A.matrix[1][0]=7,A.matrix[1][1]=8,A.matrix[0][2]=5,A.matrix[1][2]=1;
    B.matrix[0][0]=4,B.matrix[0][1]=2,B.matrix[1][0]=1,B.matrix[1][1]=4, B.matrix[2][0]=3,B.matrix[2][1]=1;
    Matrix C= matrixMultiply(A,B);
    std::cout<<C.matrix[0][0]<<" "<<C.matrix[0][1]<<" "<<C.matrix[1][0]<<" "<<C.matrix[1][1];



}