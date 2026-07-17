#include <iostream>
using std::cout;
using std::endl;
using std::cin;
#include <cstring>
using std::memset;
#include <xmmintrin.h>

void matrix_print(const unsigned, const float*);
float* identity_matrix(const unsigned);
float* matrix_transposition(const unsigned, const float*);
float* matrix_sub(const unsigned, const float*, const float*);
float* matrix_sum(const unsigned, const float*, const float*);
float* matrix_mul(const unsigned, const float*, const float*);
void   matrix_mul(const unsigned, float*, const float);
float  matrix_maxRow(const unsigned, const float*);
float* matrix_inverse(const unsigned, const unsigned, float*);

int main()
{
	clock_t start, 
			end;
	unsigned N,
			 M;

	cin >> N >> M;

	float* A = (float*)malloc(sizeof(float) * N * N);

	for (int i = 0; i < N * N; i++)
		A[i] = rand() % 10 + 3;
	
	start = clock();
	float* out = matrix_inverse(N, M, A);
	end = clock();

	cout << "Time taken: " << (double)(end - start) / CLOCKS_PER_SEC << endl;

	return 0;
}

void matrix_print(const unsigned N, const float* matrix)
{
	cout << "\n";
	for (int i = 0; i < N; ++i) {
		for (int j = 0; j < N; ++j) {
			cout << matrix[i * N + j] << "\t";
		}
		cout << "\n";
	}
}

float* identity_matrix(const unsigned N)
{
	float* output = new float[N * N];
	memset(output, 0, N * N * sizeof(float));
	for (int i = 0; i < N; ++i) {
		output[i * N + i] = 1;
	}
	return output;
}
/*
float* matrix_transposition(const unsigned N, const float* matrix)
{
	float* output = new float[N * N];

	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
			output[i * N + j] = matrix[j * N + i];

	return output;
}

*/
float* matrix_transposition(const unsigned N, const float* matrix)
{
	float* output = new float[N * N];

	__m128* m_matrix = (__m128*) matrix;
	for (int i = 0; i < N; ++i) {
		m_matrix = (__m128*)(matrix + i * N);
		for (int j = 0; j < N / 4; ++j, m_matrix++)
		{
			__m128 temp = _mm_load_ps((float*)m_matrix);
			float f_temp[4];
			_mm_store_ps(f_temp, temp);
			for (int k = 0; k < 4; ++k)
				output[(j * 4 + k) * N + i] = f_temp[k];
		}
		for (int j = ((N / 4) * 4); j < N; j++)
			output[j * N + i] = matrix[i * N + j];
	}

	return output;
}

float* matrix_sub(const unsigned N, const float* matrix1, const float* matrix2)
{
	float* output = new float[N * N];
	__m128* m_matr_1 = (__m128*)matrix1;
	__m128* m_matr_2 = (__m128*)matrix2;
	__m128* m_res = (__m128*)output;

	for (int i = 0; i < N * N / 4; ++i) 
		m_res[i] = _mm_sub_ps(m_matr_1[i], m_matr_2[i]);

	for (int i = (N * N / 4) * 4; i < N * N; i++)
		output[i] = matrix1[i] - matrix2[i];

	return output;
}

float* matrix_sum(const unsigned N, const float* matrix1, const float* matrix2)
{
	float* output = new float[N * N];
	__m128* m_matr_1 = (__m128*)matrix1;
	__m128* m_matr_2 = (__m128*)matrix2;
	__m128* m_res = (__m128*)output;

	for (int i = 0; i < N * N / 4; ++i) 
		m_res[i] = _mm_add_ps(m_matr_1[i], m_matr_2[i]);

	for (int i = (N * N / 4) * 4; i < N * N; i++)
		output[i] = matrix1[i] + matrix2[i];

	return output;
}

float* matrix_mul(const unsigned N, const float* matrix1, const float* matrix2)
{
	float* output = new float[N * N];
	float* matrix2T = matrix_transposition(N, matrix2);
	float preSum[4];
	//float toCol[4];
	memset(output, 0, N * N * sizeof(float));

	for (int i = 0; i < N; i++)
	{
		for (int j = 0; j < N; j++)
		{
			__m128 m_sum = _mm_setzero_ps();
			for (int k = 0; k < N; k += 4)
			{
				//Чтобы иметь столбец последовательно в памяти (идея отвергнута, транспонирование B гораздо быстрее)
				//for (int l = 0; l < 4; l++)
					//toCol[l] = matrix2[(l + k) * N + j];

				__m128 row = _mm_load_ps(&matrix1[i * N + k]);
				__m128 col = _mm_load_ps(&matrix2T[j * N + k]);
				//__m128 col = _mm_load_ps(toCol);
				m_sum = _mm_add_ps(m_sum, _mm_mul_ps(row, col));
			}
			_mm_store_ps(preSum, m_sum);
			output[i * N + j] = preSum[0] + preSum[1] + preSum[2] + preSum[3];

			for (int k = (N / 4) * 4; k < N; k++)
				output[i * N + j] += matrix1[i * N + k] * matrix2[k * N + j];
		}
	}

	delete[] matrix2T;
	return output;
}

void   matrix_mul(const unsigned N, float* matrix, const float scalar)
{
	__m128* m_matrix = (__m128*)matrix;
	__m128 m_scalar = _mm_load1_ps(&scalar);

	for (int i = 0; i < N * N / 4; i++)
		m_matrix[i] = _mm_mul_ps(m_matrix[i], m_scalar);

	for (int i = N * N / 4 * 4; i < N * N; i++)
		matrix[i] *= scalar;
}

float  matrix_maxRow(const unsigned N, const float* matrix)
{
	union costyl
	{
		int in;
		float fl;
	};
	costyl mask;
	mask.in = 0x7F'FF'FF'FF;

	float output = 0,
		  sum,
		  preSum[4];
	__m128* m_matrix = (__m128*)matrix;
	__m128 m_sum;
	const __m128 moduleMask = _mm_set_ps1(mask.fl);

	for (int i = 0; i < N; i++)
	{
		m_sum = _mm_setzero_ps();
		sum = 0;
		m_matrix = (__m128*)(matrix + i * N);
		
		for (int j = 0; j < N / 4; j++, m_matrix++)
			m_sum = _mm_add_ps(m_sum, _mm_and_ps(moduleMask, _mm_load_ps((float*)m_matrix)));

		for (int j = N / 4 * N; j < N; j++)
			sum += matrix[i * N + j];

		_mm_store_ps(preSum, m_sum);
		sum += preSum[0] + preSum[1] + preSum[2] + preSum[3];

		if (sum > output) 
			output = sum;
	}

	return output;
}

float* matrix_inverse(const unsigned N, const unsigned M, float* matrix)
{
	float* output = identity_matrix(N);
	float* B = matrix_transposition(N, matrix);
	matrix_mul(N, B, 1.0f / (matrix_maxRow(N, matrix) * matrix_maxRow(N, matrix_transposition(N,
		matrix))));
	float* R = matrix_sub(N, output, matrix_mul(N, B, matrix));
	float* Rn = matrix_sub(N, output, matrix_mul(N, B, matrix));

	for (int i = 0; i < M; ++i) {
		output = matrix_sum(N, output, Rn);
		Rn = matrix_mul(N, Rn, R);
	}
	output = matrix_mul(N, output, B);

	delete[] Rn;
	delete[] R;
	delete[] B;

	return output;
}

