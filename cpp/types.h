#ifndef TYPES_H
#define TYPES_H

#include <iostream>
#include <cmath>

// Fixed-size constants for hardware synthesis
const int MAX_N = 16;          // Maximum dimension
const int MAX_DIM_I = 8;       // Maximum ideal dimension
const int MAX_Q = 128;         // Maximum field size
const int MAX_L = 4;           // Maximum polynomial degree parameter
const int MAX_R = 6;           // Maximum polynomial degree parameter
const int MAX_BITS = 8;        // Maximum bits for binary decomposition

// Basic integer type for modular arithmetic
typedef int mod_int;

// Fixed-size vector structure
template<int SIZE>
struct Vector {
    mod_int data[SIZE];
    
    Vector() {
        for(int i = 0; i < SIZE; i++) {
            data[i] = 0;
        }
    }
    
    mod_int& operator[](int index) {
        return data[index];
    }
    
    const mod_int& operator[](int index) const {
        return data[index];
    }
};

// Fixed-size matrix structure
template<int ROWS, int COLS>
struct Matrix {
    mod_int data[ROWS][COLS];
    
    Matrix() {
        for(int i = 0; i < ROWS; i++) {
            for(int j = 0; j < COLS; j++) {
                data[i][j] = 0;
            }
        }
    }
    
    mod_int* operator[](int row) {
        return data[row];
    }
    
    const mod_int* operator[](int row) const {
        return data[row];
    }
};

// Polynomial monomial structure
struct Monomial {
    int x_degree;
    int y_degree;
    
    Monomial() : x_degree(0), y_degree(0) {}
    Monomial(int x_deg, int y_deg) : x_degree(x_deg), y_degree(y_deg) {}
};

// Polynomial structure with fixed maximum terms
struct Polynomial {
    static const int MAX_TERMS = 32;
    Monomial terms[MAX_TERMS];
    mod_int coefficients[MAX_TERMS];
    int num_terms;
    
    Polynomial() : num_terms(0) {
        for(int i = 0; i < MAX_TERMS; i++) {
            coefficients[i] = 0;
        }
    }
};

#endif // TYPES_H
