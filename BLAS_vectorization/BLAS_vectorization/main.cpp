//#include "mkl.h"
#include <time.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <cblas.h>
#include <math.h>

float matrix_maxRow(unsigned, float*);
float matrix_maxCol(unsigned, float*);
float* identityMatrix(unsigned);

int main(int argc, char** argv)
{
    clock_t start,
            end;
    unsigned N = atoi(argv[1]),
             M = atoi(argv[2]);
    float* A  = (float*)malloc(N * N * sizeof(float)),
         * R  = (float*)malloc(N * N * sizeof(float)),
         * Rn = (float*)malloc(N * N * sizeof(float)),
         * B  = (float*)malloc(N * N * sizeof(float)),
         * I  = (float*)malloc(N * N * sizeof(float)),
         * output = identityMatrix(N);
    float row, 
          col;

    for (int i = 0; i < N * N; i++)
        A[i] = rand() % 5 + 1;
//--------------------------------------------------------------------------------
    start = clock();

    row = matrix_maxRow(N, A);
    col = matrix_maxCol(N, A);\

    cblas_sgemm(CblasRowMajor, CblasTrans, CblasNoTrans, N, N, N, -1 / row / col, A, N, A, N, 0, R, N);//R = -1(A^T/(row * col)) * A = -BA
    cblas_saxpy(N * N, 1, I, 1, R, 1);//R = I + R

    memcpy(Rn, R, N * N * sizeof(float));//Rn = R


    for (int i = 0; i < M; i++)
    {
        cblas_saxpy(N * N, 1, Rn, 1, output, 1);//output = R^(i+1) + output

        cblas_sgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, N, N, N, 1, Rn, N, R, N, 0, Rn, N);//Rn = Rn * R

        //Rn = Rn * R
        // RES = Rn + RES
    }
    cblas_sgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, N, N, N, 1/row/col, A, N, output, N, 0, output, N);//output = output * (A^T/row/col)

    end = clock();
//--------------------------------------------------------------------------------


    free(A);
    free(R);
    free(B);
    free(I);
    free(output);
    return 0;
}


float* identityMatrix(unsigned size)
{
    float* output = (float*)malloc(sizeof(float) * size * size);

    for (int i = 0; i < size; i++)
        output[i + i * size] = 1;
    
    return output;
}

float matrix_maxCol(unsigned N, float* matrix)
{
    float max = 0,
        cur = 0;

    for (int j = 0; j < N; j++)
    {
        cur = 0;
        for (int i = 0; i < N; i++)
            cur += fabs(matrix[i + j * N]);
        if (cur > max)
            max = cur;
    }

    return max;
}

float matrix_maxRow(unsigned N, float* matrix)
{
    float max = 0,
        cur = 0;

    for (int i = 0; i < N; i++) {
        cur = 0;
        for (int j = 0; j < N; j++)
            cur += fabs(matrix[i * N + j]);
        if (cur > max)
            max = cur;
    }

    return max;
}

/*

float matrix_maxRow(unsigned, float*)
{

}

float matrix_maxCol(unsigned, float*)
{

}






int main()
{
    cblas_saxpy(размер, скаляр для А, А, шаг в А, Б, шаг в Б);


    float* A = (float*)malloc(sizeof(float) * 3 * 3);
    float* B = (float*)malloc(sizeof(float) * 3 * 3);
//A    //1 2 3 4 5 6 7 8 9
//B    //9 8 7 6 5 4 3 2 1

    cblas_saxpy(3 * 3, 1, A, 0, B, 0); //9 раз складывает B[0] = B[0] + A[1]
//B     18 8 7 6 5 4 3 2 1

//----------------------------------------------------------------------

//A    //1 2 3 4 5 6 7 8 9
//B    //9 8 7 6 5 4 3 2 1

    cblas_saxpy(3 * 3, 1, A, 0, B, 1); // Записсывает во второй B[i] = B[i]+A[0]
//B     10 9 8 7 6 5 4 3 2

//----------------------------------------------------------------------

//A    //1 2 3 4 5 6 7 8 9
//B    //9 8 7 6 5 4 3 2 1

    cblas_saxpy(3 * 3, 1, A, 1, B, 1); 
//B     10 10 10 10 10 10 10 10 10 10


    cblas_saxpy(3 * 3, 1, A, 1, B, 2); 
//B     10 8 9 6 8 4 7 2 6



    return 0;
}

/*
float max_row(int size, float* matrix) {
    float sums[size];
    for (int i = 0; i < size; ++i) {
        sums[i] = cblas_sasum(size, matrix + size * i, 1);
    }
    return sums[cblas_isamax(size, sums, 1)];
}

float max_col(int size, float* matrix) {
    float sums[size];
    for (int i = 0; i < size; ++i) {
        sums[i] = cblas_sasum(size, matrix + i, size);
    }
    return sums[cblas_isamax(size, sums, 1)];
}

float* identity_matrix(unsigned int size) {
    float* res = (float*)malloc(size * size * sizeof(float));
    memset(res, 0, size * size * sizeof(float));
    for (int i = 0; i < size; ++i) {
        res[i * size + i] = 1;
    }
    return res;
}

void print_matrix(int size, float* matrix) {
    printf("\n");
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++)
            printf("%f ", matrix[i * size + j]);
        printf("\n");
    }
}

int main(int argc, char** argv) {
    int size = atoi(argv[1]);
    int iterations = atoi(argv[2]);
    float* A, * R, * I, *B, * tmp, * res;
    A = (float*)malloc(size * size * sizeof(float));
    R = (float*)malloc(size * size * sizeof(float));
    I = (float*)malloc(size * size * sizeof(float));
    B = (float*)malloc(size * size * sizeof(float));
    res = (float*)malloc(size * size * sizeof(float));
    float row;
    float col;

    for (int i = 0; i < size * size; ++i) {
        A[i] = i * size + i;
    }
    row = max_row(size, A);
    col = max_col(size, A);

    /*
    R = -BA
    R += I 
    res += I

    for()
    {
        res += R
        R *= R
    }
    
    res *= B
    */


