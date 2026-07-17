#include <iostream>
using std::cout;
using std::cin;
using std::endl;
#include <cmath>
#include <ctime>

void matrix_print(unsigned size, float* matrix);
float* identityMatrix(unsigned);
float* matrix_inverse(unsigned, unsigned, float*);
float* matrix_transpose(unsigned, float*);
float* matrix_sum(unsigned, float*, float*);
float* matrix_sub(unsigned, float*, float*);
float* matrix_mul(unsigned, float*, float*); // ”множение матрицы на матрицу
void   matrix_mul(unsigned, float*, float); // ”множение матрицы на скал€р
unsigned matrix_maxCol(unsigned, float*);
unsigned matrix_maxRow(unsigned, float*);

int main()
{
	unsigned N, 
			 iterations;
	float *matrix,
		  *invMatrix;
	clock_t start,
			end;

	cin >> N >> iterations;
	matrix = new float[N*N];

	srand(time(0));
	for (int i = 0; i < N * N; i++)
			matrix[i] = rand() % 5 + 1;

	start = clock();
	invMatrix = matrix_inverse(N, iterations, matrix);
	end = clock();

	std::cout << "Time taken: " << (double)(end - start) / CLOCKS_PER_SEC << std::endl;

	return 0;
}

void matrix_print(unsigned size, float* matrix)
{
	for (int i = 0; i < size; i++)
	{
		for (int j = 0; j < size; j++)
		{
			cout << matrix[i * size + j] << ' ';
		}
		cout << endl;
	}
}

float* matrix_inverse(unsigned N, unsigned iterarions, float* matrix)
{
	float *output,
		  *BMatrix,
		  *RMatrix,
		  *AdjMatrix;

	output = identityMatrix(N);// I
	BMatrix = matrix_transpose(N, matrix);// A^T
	matrix_mul(N, BMatrix, 1.0f / (matrix_maxCol(N, matrix) * matrix_maxRow(N, matrix)));//B = (A^T)/(||A||_1 * ||A||_inf)
	RMatrix = matrix_sub(N, output, matrix_mul(N, BMatrix, matrix));// R = I - BA
	AdjMatrix = matrix_sub(N, output, matrix_mul(N, BMatrix, matrix));//Adj = I - BA 

	for (int i = 0; i < iterarions; i++)
	{
		output = matrix_sum(N, output, AdjMatrix);
		AdjMatrix = matrix_mul(N, AdjMatrix, RMatrix);
	}
	output = matrix_mul(N, output, BMatrix);

	delete[] AdjMatrix;
	delete[] RMatrix;
	delete[] BMatrix;
	return output;
}

float* identityMatrix(unsigned N)
{
	float* output = new float[N * N];

	memset(output, 0, N * N * sizeof(float));
	for (int i = 0; i < N; i++)
		output[i * N + i] = 1;

	return output;
}

float* matrix_transpose(unsigned N, float* matrix)
{
	float* output = new float[N * N];

	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
			output[i * N + j] = matrix[j * N + i];

	return output;
}

float* matrix_sum(unsigned N, float* matrix1, float* matrix2)
{
	float* output = new float[N * N];
	
	for (int i = 0; i < N * N; i++)
		output[i] = matrix1[i] + matrix2[i];

	return output;
}

float* matrix_sub(unsigned N, float* matrix1, float* matrix2)
{
	float* output = new float[N * N];

	for (int i = 0; i < N * N; i++)
		output[i] = matrix1[i] - matrix2[i];

	return output;
}

float* matrix_mul(unsigned N, float* matrix1, float* matrix2)// ”множение матрицы на матрицу
{
	float *output   = new float[N * N],
		  *matrix2T = matrix_transpose(N, matrix2);
	
	memset(output, 0, N * N * sizeof(float));
	
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
			for (int k = 0; k < N; k++)
				output[i * N + j] += matrix1[i * N + k] * matrix2T[j * N + k];

	delete[] matrix2T;
	return output;
}

void matrix_mul(unsigned N, float* matrix, float scalar)//”множение матрицы на скал€р
{
	for (int i = 0; i < N * N; i++)
		matrix[i] *= scalar;
}

unsigned matrix_maxCol(unsigned N, float* matrix)
{
	unsigned max = 0,
			 cur = 0;

	for (int j = 0; j < N; j++) 
	{
		cur = 0;
		for (int i = 0; i < N; i++)
			cur += abs(matrix[i + j * N]);
		if (cur > max)
			max = cur;
	}

	return max;
}

unsigned matrix_maxRow(unsigned N, float* matrix)
{
	unsigned max = 0,
			 cur = 0;

	for (int i = 0; i < N; i++) {
		cur = 0;
		for (int j = 0; j < N; j++)
			cur += abs(matrix[i * N + j]);
		if (cur > max)
			max = cur;
	}

	return max;
}