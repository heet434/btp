#ifndef MATRIX_OPERATIONS_H
#define MATRIX_OPERATIONS_H

#include "types.h"
#include "modular_arithmetic.h"

class MatrixOperations {
public:
    // Matrix multiplication C = A * B
    template<int M, int N, int P>
    static void multiply(const Matrix<M, N>& A, const Matrix<N, P>& B, Matrix<M, P>& C) {
        for (int i = 0; i < M; i++) {
            for (int j = 0; j < P; j++) {
                C[i][j] = 0;
                for (int k = 0; k < N; k++) {
                    C[i][j] = ModularArithmetic::mod_add(C[i][j], 
                        ModularArithmetic::mod_mul(A[i][k], B[k][j]));
                }
            }
        }
    }
    
    // Matrix-vector multiplication y = A * x
    template<int M, int N>
    static void multiply_vector(const Matrix<M, N>& A, const Vector<N>& x, Vector<M>& y) {
        for (int i = 0; i < M; i++) {
            y[i] = 0;
            for (int j = 0; j < N; j++) {
                y[i] = ModularArithmetic::mod_add(y[i], 
                    ModularArithmetic::mod_mul(A[i][j], x[j]));
            }
        }
    }
    
    // Vector addition z = x + y
    template<int SIZE>
    static void add_vectors(const Vector<SIZE>& x, const Vector<SIZE>& y, Vector<SIZE>& z) {
        for (int i = 0; i < SIZE; i++) {
            z[i] = ModularArithmetic::mod_add(x[i], y[i]);
        }
    }
    
    // Vector subtraction z = x - y
    template<int SIZE>
    static void sub_vectors(const Vector<SIZE>& x, const Vector<SIZE>& y, Vector<SIZE>& z) {
        for (int i = 0; i < SIZE; i++) {
            z[i] = ModularArithmetic::mod_sub(x[i], y[i]);
        }
    }
    
    // Matrix addition C = A + B
    template<int ROWS, int COLS>
    static void add_matrices(const Matrix<ROWS, COLS>& A, const Matrix<ROWS, COLS>& B, 
                            Matrix<ROWS, COLS>& C) {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                C[i][j] = ModularArithmetic::mod_add(A[i][j], B[i][j]);
            }
        }
    }
    
    // Matrix subtraction C = A - B
    template<int ROWS, int COLS>
    static void sub_matrices(const Matrix<ROWS, COLS>& A, const Matrix<ROWS, COLS>& B, 
                            Matrix<ROWS, COLS>& C) {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                C[i][j] = ModularArithmetic::mod_sub(A[i][j], B[i][j]);
            }
        }
    }
    
    // Matrix transpose
    template<int ROWS, int COLS>
    static void transpose(const Matrix<ROWS, COLS>& A, Matrix<COLS, ROWS>& At) {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                At[j][i] = A[i][j];
            }
        }
    }
    
    // Identity matrix
    template<int SIZE>
    static void identity(Matrix<SIZE, SIZE>& I) {
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                I[i][j] = (i == j) ? 1 : 0;
            }
        }
    }
    
    // Gaussian elimination for solving linear system (simplified for square matrices)
    template<int SIZE>
    static bool solve_linear_system(Matrix<SIZE, SIZE>& A, Vector<SIZE>& b, Vector<SIZE>& x) {
        // Forward elimination
        for (int i = 0; i < SIZE; i++) {
            // Find pivot
            int pivot_row = i;
            for (int k = i + 1; k < SIZE; k++) {
                if (abs(A[k][i]) > abs(A[pivot_row][i])) {
                    pivot_row = k;
                }
            }
            
            // Swap rows if needed
            if (pivot_row != i) {
                for (int j = 0; j < SIZE; j++) {
                    mod_int temp = A[i][j];
                    A[i][j] = A[pivot_row][j];
                    A[pivot_row][j] = temp;
                }
                mod_int temp = b[i];
                b[i] = b[pivot_row];
                b[pivot_row] = temp;
            }
            
            // Check for zero pivot
            if (A[i][i] == 0) return false;
            
            // Eliminate below pivot
            for (int k = i + 1; k < SIZE; k++) {
                if (A[k][i] != 0) {
                    mod_int factor = ModularArithmetic::mod_mul(A[k][i], 
                        ModularArithmetic::mod_inverse(A[i][i]));
                    
                    for (int j = i; j < SIZE; j++) {
                        A[k][j] = ModularArithmetic::mod_sub(A[k][j], 
                            ModularArithmetic::mod_mul(factor, A[i][j]));
                    }
                    b[k] = ModularArithmetic::mod_sub(b[k], 
                        ModularArithmetic::mod_mul(factor, b[i]));
                }
            }
        }
        
        // Back substitution
        for (int i = SIZE - 1; i >= 0; i--) {
            x[i] = b[i];
            for (int j = i + 1; j < SIZE; j++) {
                x[i] = ModularArithmetic::mod_sub(x[i], 
                    ModularArithmetic::mod_mul(A[i][j], x[j]));
            }
            x[i] = ModularArithmetic::mod_mul(x[i], 
                ModularArithmetic::mod_inverse(A[i][i]));
        }
        
        return true;
    }
    
    // Copy matrix
    template<int ROWS, int COLS>
    static void copy_matrix(const Matrix<ROWS, COLS>& src, Matrix<ROWS, COLS>& dst) {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                dst[i][j] = src[i][j];
            }
        }
    }
    
    // Copy vector
    template<int SIZE>
    static void copy_vector(const Vector<SIZE>& src, Vector<SIZE>& dst) {
        for (int i = 0; i < SIZE; i++) {
            dst[i] = src[i];
        }
    }
};

#endif // MATRIX_OPERATIONS_H
