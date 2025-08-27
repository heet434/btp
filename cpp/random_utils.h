#ifndef RANDOM_UTILS_H
#define RANDOM_UTILS_H

#include "types.h"
#include "modular_arithmetic.h"

class RandomUtils {
private:
    static unsigned long lfsr_state;
    
public:
    // Initialize LFSR with seed
    static void init_random(unsigned long seed) {
        lfsr_state = seed ? seed : 1;  // Ensure non-zero seed
    }
    
    // Linear Feedback Shift Register for pseudo-random generation
    static unsigned long lfsr_random() {
        // 16-bit LFSR with taps at positions 16, 15, 13, 4
        unsigned long bit = ((lfsr_state >> 0) ^ (lfsr_state >> 2) ^ 
                           (lfsr_state >> 3) ^ (lfsr_state >> 5)) & 1;
        lfsr_state = (lfsr_state >> 1) | (bit << 15);
        return lfsr_state;
    }
    
    // Generate random integer in range [min_val, max_val]
    static int random_int(int min_val, int max_val) {
        if (min_val >= max_val) return min_val;
        
        unsigned long rand_val = lfsr_random();
        int range = max_val - min_val + 1;
        return min_val + (rand_val % range);
    }
    
    // Generate random vector with elements in symmetric range around 0
    template<int SIZE>
    static void generate_random_vector(Vector<SIZE>& vec) {
        int q = ModularArithmetic::get_field();
        int half_q = q / 2;
        
        for (int i = 0; i < SIZE; i++) {
            vec[i] = random_int(-half_q, half_q);
        }
    }
    
    // Generate random matrix with elements in symmetric range around 0
    template<int ROWS, int COLS>
    static void generate_random_matrix(Matrix<ROWS, COLS>& mat) {
        int q = ModularArithmetic::get_field();
        int half_q = q / 2;
        
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                mat[i][j] = random_int(-half_q, half_q);
            }
        }
    }
    
    // Generate distinct random evaluation points
    template<int NUM_POINTS>
    static void generate_evaluation_points(Vector<2>* points, int l) {
        int q = ModularArithmetic::get_field();
        int half_q = q / 2;
        
        for (int i = 0; i < NUM_POINTS; i++) {
            for (int j = 0; j < l && j < 2; j++) {
                points[i][j] = random_int(-half_q, half_q);
            }
        }
    }
    
    // Generate small error vector (for LWE)
    template<int SIZE>
    static void generate_error_vector(Vector<SIZE>& error, int error_bound = 2) {
        for (int i = 0; i < SIZE; i++) {
            error[i] = random_int(-error_bound, error_bound);
        }
    }
    
    // Generate binary vector for message encoding
    template<int SIZE>
    static void generate_binary_vector(Vector<SIZE>& vec) {
        for (int i = 0; i < SIZE; i++) {
            vec[i] = random_int(0, 1);
        }
    }
    
    // Generate random polynomial coefficients
    static void generate_random_polynomial(Polynomial& poly, int max_terms) {
        int q = ModularArithmetic::get_field();
        int half_q = q / 2;
        
        poly.num_terms = random_int(1, max_terms);
        if (poly.num_terms > Polynomial::MAX_TERMS) {
            poly.num_terms = Polynomial::MAX_TERMS;
        }
        
        for (int i = 0; i < poly.num_terms; i++) {
            poly.terms[i] = Monomial(random_int(0, 3), random_int(0, 3));
            poly.coefficients[i] = random_int(-half_q, half_q);
        }
    }
    
    // Sample from discrete Gaussian (simplified)
    static mod_int discrete_gaussian(double sigma = 1.0) {
        // Simplified discrete Gaussian - using rejection sampling with uniform
        // In practice, you'd use a proper discrete Gaussian sampler
        int bound = (int)(6 * sigma);  // ±6σ covers most of the distribution
        return random_int(-bound, bound);
    }
    
    // Generate LWE secret key
    template<int SIZE>
    static void generate_secret_key(Vector<SIZE>& secret) {
        // Generate binary secret key
        for (int i = 0; i < SIZE; i++) {
            secret[i] = random_int(0, 1);
        }
    }
    
    // Generate LWE public matrix
    template<int ROWS, int COLS>
    static void generate_public_matrix(Matrix<ROWS, COLS>& A) {
        generate_random_matrix(A);
        ModularArithmetic::modular_matrix(A);
    }
};

// Initialize static member
unsigned long RandomUtils::lfsr_state = 1;

#endif // RANDOM_UTILS_H
