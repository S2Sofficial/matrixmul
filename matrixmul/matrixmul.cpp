#include <ap_int.h>

#define N 4   // Change size as needed

typedef int data_t;

void matrixmul(data_t A[N][N], data_t B[N][N], data_t C[N][N]) {
#pragma HLS INTERFACE mode=s_axilite port=return
#pragma HLS INTERFACE mode=s_axilite port=A
#pragma HLS INTERFACE mode=s_axilite port=B
#pragma HLS INTERFACE mode=s_axilite port=C

    int i, j, k;

#pragma HLS ARRAY_PARTITION variable=A complete dim=2
#pragma HLS ARRAY_PARTITION variable=B complete dim=1

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {

#pragma HLS PIPELINE II=1
            data_t sum = 0;

            for (k = 0; k < N; k++) {
#pragma HLS UNROLL
                sum += A[i][k] * B[k][j];
            }

            C[i][j] = sum;
        }
    }
}