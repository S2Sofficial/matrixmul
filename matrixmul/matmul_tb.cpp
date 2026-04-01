#include <iostream>
using namespace std;

#define N 4

typedef int data_t;

// Function declaration (DUT)
void matrixmul(data_t A[N][N], data_t B[N][N], data_t C[N][N]);

int main() {

    data_t A[N][N];
    data_t B[N][N];
    data_t C[N][N];
    data_t C_expected[N][N];

    int i, j, k;
    bool pass = true;

    // Initialize input matrices
    cout << "Initializing matrices...\n";

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            A[i][j] = i + j;
            B[i][j] = i == j ? 1 : 0; // Identity matrix
        }
    }

    // Compute expected result (software reference)
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            C_expected[i][j] = 0;
            for (k = 0; k < N; k++) {
                C_expected[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    // Call DUT (Design Under Test)
    matrixmul(A, B, C);

    // Compare results
    cout << "Comparing results...\n";

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (C[i][j] != C_expected[i][j]) {
                cout << "Mismatch at (" << i << "," << j << "): "
                     << "Expected = " << C_expected[i][j]
                     << ", Got = " << C[i][j] << endl;
                pass = false;
            }
        }
    }

    // Final result
    if (pass) {
        cout << "✅ TEST PASSED\n";
    } else {
        cout << "❌ TEST FAILED\n";
    }

    return pass ? 0 : 1;
}