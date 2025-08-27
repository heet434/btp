#ifndef MODULAR_ARITHMETIC_H
#define MODULAR_ARITHMETIC_H

#include "types.h"

class ModularArithmetic {
private:
    static mod_int q_field;

public:
    // Set the field modulus
    static void set_field(mod_int q) {
        q_field = q;
    }
    
    static mod_int get_field() {
        return q_field;
    }
    
    // Modular reduction to symmetric range [-q/2, q/2]
    static mod_int modular(mod_int a) {
        mod_int b = a % q_field;
        if (b > q_field / 2) {
            b = b - q_field;
        }
        return b;
    }
    
    // Modular addition
    static mod_int mod_add(mod_int a, mod_int b) {
        return modular(a + b);
    }
    
    // Modular subtraction
    static mod_int mod_sub(mod_int a, mod_int b) {
        return modular(a - b);
    }
    
    // Modular multiplication
    static mod_int mod_mul(mod_int a, mod_int b) {
        return modular(a * b);
    }
    
    // Modular power
    static mod_int mod_pow(mod_int base, int exp) {
        if (exp == 0) return 1;
        mod_int result = 1;
        base = modular(base);
        
        while (exp > 0) {
            if (exp & 1) {
                result = mod_mul(result, base);
            }
            base = mod_mul(base, base);
            exp >>= 1;
        }
        return result;
    }
    
    // Modular inverse using extended Euclidean algorithm
    static mod_int mod_inverse(mod_int a) {
        mod_int m = q_field;
        mod_int m0 = m;
        mod_int x = 0, x1 = 1;
        
        if (m == 1) return 0;
        
        a = modular(a);
        if (a < 0) a += m;
        
        while (a > 1) {
            mod_int q = a / m;
            mod_int t = m;
            
            m = a % m;
            a = t;
            t = x;
            
            x = x1 - q * x;
            x1 = t;
        }
        
        if (x1 < 0) x1 += m0;
        return x1;
    }
    
    // Apply modular reduction to vector
    template<int SIZE>
    static void modular_vector(Vector<SIZE>& vec) {
        for (int i = 0; i < SIZE; i++) {
            vec[i] = modular(vec[i]);
        }
    }
    
    // Apply modular reduction to matrix
    template<int ROWS, int COLS>
    static void modular_matrix(Matrix<ROWS, COLS>& mat) {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                mat[i][j] = modular(mat[i][j]);
            }
        }
    }
};

// Initialize static member
mod_int ModularArithmetic::q_field = 0;

#endif // MODULAR_ARITHMETIC_H
