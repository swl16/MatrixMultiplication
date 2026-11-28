#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <chrono>

// Sequential Matrix Multiplication: C = A * B
void matrix_multiplication_seq(const float* A, const float* B, float* C, int N) {
    for (int i = 0; i < N; i++) {
        for (int k = 0; k < N; k++) {
            float temp = A[(size_t)i * N + k];
            for (int j = 0; j < N; j++) {
                C[(size_t)i * N + j] += temp * B[(size_t)k * N + j];
            }
        }
    }
}

int main() {
    // Set matrix dimension
    int N;
    printf("Choose matrix dimension:\n");
    printf("512 x 512\n");
    printf("1024 x 1024\n");
    printf("2048 x 2048\n");

    printf("Enter matrix dimension N (512, 1024, 2048): ");

    if (scanf_s("%d", &N) != 1 || (N != 512 && N != 1024 && N != 2048)) {
        printf("Error: Matrix dimension must be 512, 1024, 2048.\n");
        return 1;
    }

    int choice;
    printf("Choose initialization method:\n");
    printf("1. Random values (0-9)\n");
    printf("2. Custom constant values\n");
    printf("Enter choice (1 or 2): ");
    if (scanf_s("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Error: Invalid choice. Please enter 1 or 2.\n");
        return 1;
    }

    unsigned int seed = 0;
    float valA = 0.0f, valB = 0.0f;

    if (choice == 1) {
        printf("Enter random seed (e.g., 42): ");
        if (scanf_s("%u", &seed) != 1) {
            printf("Error: Please enter a valid positive integer seed.\n");
            return 1;
        }
    }
    else {
        printf("Enter value for Matrix A and Matrix B (e.g., 1.5 2.0): ");
        if (scanf_s("%f %f", &valA, &valB) != 2) {
            printf("Error: Please enter two valid numbers.\n");
            return 1;
        }
    }

    size_t total_elements = (size_t)N * N;
    size_t matrix_size = total_elements * sizeof(float);

    float* A = (float*)malloc(matrix_size);
    float* B = (float*)malloc(matrix_size);
    float* C = (float*)malloc(matrix_size);

    if (!A || !B || !C) {
        printf("Error: Memory allocation failed!\n");
        free(A); 
        free(B); 
        free(C);
        return 1;
    }

    if (choice == 1) {
        srand(seed);
        for (size_t i = 0; i < total_elements; i++) {
            A[i] = (float)(rand() % 10);
            B[i] = (float)(rand() % 10);
            C[i] = 0.0f;
        }
    }
    else {
        for (size_t i = 0; i < total_elements; i++) {
            A[i] = valA;
            B[i] = valB;
            C[i] = 0.0f;
        }
    }

    printf("=========================================\n");
    printf("  Sequential Matrix Multiplication       \n");
    printf("=========================================\n");
    printf("Matrix Dimension: %d x %d\n", N, N);

    // Timing only the computational core
    clock_t start = clock();
    matrix_multiplication_seq(A, B, C, N);
    clock_t end = clock();

    double Ts = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Sequential Time (Ts): %.6f seconds\n", Ts);
    printf("Verification check: C[0] = %.2f, C[last] = %.2f\n", C[0], C[total_elements - 1]);
    printf("=========================================\n");

    // Clean up
    free(A);
    free(B);
    free(C);

    return 0;
}