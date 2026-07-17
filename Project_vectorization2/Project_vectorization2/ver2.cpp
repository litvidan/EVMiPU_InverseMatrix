/*


#include <iostream>
#include <math.h>
#include <time.h>
#include <xmmintrin.h>


using namespace std;

void print_matrix(unsigned int size, float* matrix) {
	cout << "\n";
	for (int i = 0; i < size; ++i) {
		for (int j = 0; j < size; ++j) {
			cout << matrix[i * size + j] << " ";
		}
		cout << "\n";
	}
}

float* identity_matrix(unsigned int size) {
	float* res = new float[size * size];
	memset(res, 0, size * size * sizeof(float));
	for (int i = 0; i < size; ++i) {
		res[i * size + i] = 1;
	}
	return res;
}

float* matrix_transporition(unsigned int size, const float* matrix) {
	float* res = new float[size * size];

	__m128* m_matrix = (__m128*) matrix;
	for (int i = 0; i < size; ++i) {
		for (int j = 0; j < size / 4; ++j, ++m_matrix) {
			__m128 temp = _mm_load_ps((float*)m_matrix);
			float f_temp[4];
			_mm_store_ps(f_temp, temp);
			for (int k = 0; k < 4; ++k) {
				res[(j * 4 + k) * size + i] = f_temp[k];
			}
		}
	}
	return res;
}

float* sub_matrix(unsigned int size, float* matr_1, float* matr_2) {
	float* res = new float[size * size];
	__m128* m_matr_1 = (__m128*)matr_1;
	__m128* m_matr_2 = (__m128*)matr_2;
	__m128* m_res = (__m128*)res;
	for (int i = 0; i < size * size / 4; ++i) {
		m_res[i] = _mm_sub_ps(m_matr_1[i], m_matr_2[i]);
	}
	return res;
}

float* sum_matrix(unsigned int size, float* matr_1, float* matr_2) {
	float* res = new float[size * size];
	__m128* m_matr_1 = (__m128*)matr_1;
	__m128* m_matr_2 = (__m128*)matr_2;
	__m128* m_res = (__m128*)res;
	for (int i = 0; i < size * size / 4; ++i) {
		m_res[i] = _mm_add_ps(m_matr_1[i], m_matr_2[i]);
	}
	return res;
}

float* mul_matrix(unsigned int size, const float* matr_1, const float* matr_2) {
	float* res = new float[size * size];
	memset(res, 0, size * size * sizeof(float));
	float* matr_2_t = matrix_transporition(size, matr_2);

	for (int i = 0; i < size; ++i) {
		for (int j = 0; j < size; ++j) {
			__m128 temp = _mm_setzero_ps();
			for (int k = 0; k < size; k += 4) {
				__m128 row = _mm_load_ps(&matr_1[i * size + k]);
				__m128 col = _mm_load_ps(&matr_2_t[j * size + k]);

				temp = _mm_add_ps(temp, (_mm_mul_ps(row, col)));
			}
			float f_temp[4];
			_mm_store_ps(f_temp, temp);
			float sum = f_temp[0] + f_temp[1] + f_temp[2] + f_temp[3];
			res[i * size + j] = sum;
		}
	}
	delete[] matr_2_t;
	return res;
}

void scalar_mul_matrix(unsigned int size, float* matrix, float scalar) {
	__m128* m_matrix = (__m128*)matrix;
	__m128 m_scalar = _mm_load1_ps(&scalar);
	__m128* block = m_matrix;

	for (int i = 0, k = 0; i < size; ++i) {
		for (int j = 0; j < size / 4; ++j, ++block, ++k) {
			__m128 temp = _mm_load_ps((float*)block);
			m_matrix[k] = _mm_mul_ps(temp, m_scalar);
		}
	}
}

float max_row(unsigned int size, float* matrix) {
	float max = 0;
	__m128* m_matrix = (__m128*)matrix;
	const __m128 module_mask = _mm_set_ps1(0x7FFFFFFF);
	for (int i = 0; i < size; ++i) {
		__m128 m_sum = _mm_setzero_ps();
		__m128 temp;
		for (int j = 0; j < size / 4; ++j, ++m_matrix) {
			temp = _mm_load_ps((float*)m_matrix);
			temp = _mm_and_ps(module_mask, temp);
			m_sum = _mm_add_ps(m_sum, temp);
		}
		float f_temp[4];
		_mm_store_ps(f_temp, m_sum);
		float sum = f_temp[0] + f_temp[1] + f_temp[2] + f_temp[3];
		if (sum > max) {
			max = sum;
		}
	}
	return max;
}

float* inverse_matrix(unsigned int size, unsigned int iterations, float* matrix) {
	float* res = identity_matrix(size);
	float* b_matrix = matrix_transporition(size, matrix);
	scalar_mul_matrix(size, b_matrix, 1.0f / (max_row(size, matrix) * max_row(size, matrix_transporition(size,
		matrix))));
	float* r_matrix = sub_matrix(size, res, mul_matrix(size, b_matrix, matrix));
	float* pow_r_matrix = sub_matrix(size, res, mul_matrix(size, b_matrix, matrix));

	for (int i = 0; i < iterations; ++i) {
		res = sum_matrix(size, res, pow_r_matrix);
		pow_r_matrix = mul_matrix(size, pow_r_matrix, r_matrix);
	}
	res = mul_matrix(size, res, b_matrix);

	delete[] pow_r_matrix;
	delete[] r_matrix;
	delete[] b_matrix;

	return res;
}

int main()
{
	unsigned int size, iterations;
	cin >> size >> iterations;
	float* matrix = new float[size * size];
	for (int i = 0; i < size; ++i) {
		for (int j = 0; j < size; ++j) {
			matrix[i * size + j] = i + j * 2;
		}
	}
	clock_t start = clock();
	float* res = inverse_matrix(size, iterations, matrix);
	clock_t end = clock();
	cout << "Time taken: " << (double)(end - start) / CLOCKS_PER_SEC << endl;

	print_matrix(size, matrix);
	cout << endl << endl;
	print_matrix(size, res);



	delete[] res;
	delete[] matrix;
}
*/