#include <iostream>
#include <cmath>
#include "types.h"
#include "modular_arithmetic.h"
#include "matrix_operations.h"
#include "polynomial_operations.h"
#include "random_utils.h"
#include "lwe_crypto.h"

using namespace std;

// Test basic modular arithmetic operations
void test_modular_arithmetic() {
    cout << "\n=== Testing Modular Arithmetic ===" << endl;
    
    ModularArithmetic::set_field(17);
    
    cout << "Field modulus q = " << ModularArithmetic::get_field() << endl;
    
    // Test basic operations
    int a = 10, b = 8;
    cout << "a = " << a << ", b = " << b << endl;
    cout << "mod_add(a, b) = " << ModularArithmetic::mod_add(a, b) << endl;
    cout << "mod_sub(a, b) = " << ModularArithmetic::mod_sub(a, b) << endl;
    cout << "mod_mul(a, b) = " << ModularArithmetic::mod_mul(a, b) << endl;
    cout << "mod_pow(a, 3) = " << ModularArithmetic::mod_pow(a, 3) << endl;
    
    // Test modular inverse
    int inv_a = ModularArithmetic::mod_inverse(a);
    cout << "mod_inverse(" << a << ") = " << inv_a << endl;
    cout << "Verification: " << a << " * " << inv_a << " mod " << 
            ModularArithmetic::get_field() << " = " << 
            ModularArithmetic::mod_mul(a, inv_a) << endl;
}

// Test matrix operations
void test_matrix_operations() {
    cout << "\n=== Testing Matrix Operations ===" << endl;
    
    ModularArithmetic::set_field(17);
    
    // Create test matrices
    Matrix<3, 3> A, B, C;
    Vector<3> x, y;
    
    // Initialize matrix A
    A[0][0] = 1; A[0][1] = 2; A[0][2] = 3;
    A[1][0] = 4; A[1][1] = 5; A[1][2] = 6;
    A[2][0] = 7; A[2][1] = 8; A[2][2] = 9;
    
    // Initialize matrix B
    B[0][0] = 9; B[0][1] = 8; B[0][2] = 7;
    B[1][0] = 6; B[1][1] = 5; B[1][2] = 4;
    B[2][0] = 3; B[2][1] = 2; B[2][2] = 1;
    
    // Initialize vector x
    x[0] = 1; x[1] = 2; x[2] = 3;
    
    cout << "Matrix A:" << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << A[i][j] << " ";
        }
        cout << endl;
    }
    
    cout << "Vector x: [" << x[0] << ", " << x[1] << ", " << x[2] << "]" << endl;
    
    // Test matrix-vector multiplication
    MatrixOperations::multiply_vector(A, x, y);
    ModularArithmetic::modular_vector(y);
    cout << "A * x = [" << y[0] << ", " << y[1] << ", " << y[2] << "]" << endl;
    
    // Test matrix multiplication
    MatrixOperations::multiply(A, B, C);
    ModularArithmetic::modular_matrix(C);
    cout << "A * B:" << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << C[i][j] << " ";
        }
        cout << endl;
    }
}

// Test polynomial operations
void test_polynomial_operations() {
    cout << "\n=== Testing Polynomial Operations ===" << endl;
    
    ModularArithmetic::set_field(17);
    
    // Create test polynomial p(x,y) = 2 + 3x + y^2
    Polynomial poly;
    poly.num_terms = 3;
    poly.terms[0] = Monomial(0, 0);  // constant term
    poly.coefficients[0] = 2;
    poly.terms[1] = Monomial(1, 0);  // x term
    poly.coefficients[1] = 3;
    poly.terms[2] = Monomial(0, 2);  // y^2 term
    poly.coefficients[2] = 1;
    
    cout << "Polynomial: 2 + 3x + y^2" << endl;
    
    // Evaluate at point (2, 3)
    int x = 2, y = 3;
    int result = PolynomialOperations::evaluate_polynomial(poly, x, y);
    cout << "p(" << x << ", " << y << ") = " << result << endl;
    
    // Test monomial generation
    Monomial monomials[16];
    int count = PolynomialOperations::generate_monomials(2, 3, monomials, 16);
    cout << "Generated " << count << " monomials up to degree 3:" << endl;
    for (int i = 0; i < count; i++) {
        cout << "x^" << monomials[i].x_degree << " * y^" << monomials[i].y_degree;
        if (i < count - 1) cout << ", ";
    }
    cout << endl;
}

// Test random number generation
void test_random_utils() {
    cout << "\n=== Testing Random Utils ===" << endl;
    
    RandomUtils::init_random(12345);
    
    cout << "Random integers in range [1, 10]:" << endl;
    for (int i = 0; i < 10; i++) {
        cout << RandomUtils::random_int(1, 10) << " ";
    }
    cout << endl;
    
    // Test random vector generation
    Vector<5> rand_vec;
    ModularArithmetic::set_field(17);
    RandomUtils::generate_random_vector(rand_vec);
    cout << "Random vector: [";
    for (int i = 0; i < 5; i++) {
        cout << rand_vec[i];
        if (i < 4) cout << ", ";
    }
    cout << "]" << endl;
}

// Test the complete LWE cryptosystem
void test_lwe_cryptosystem() {
    cout << "\n=== Testing LWE Cryptosystem ===" << endl;
    
    // Initialize the crypto system
    LWECrypto crypto;
    crypto.print_parameters();
    
    // Test encryption and decryption
    cout << "\nTesting encryption/decryption:" << endl;
    
    int message1 = 0, message2 = 1;
    
    Vector<MAX_N> cipher1 = crypto.encrypt(message1);
    Vector<MAX_N> cipher2 = crypto.encrypt(message2);
    
    cout << "Original messages: " << message1 << ", " << message2 << endl;
    
    int decrypted1 = crypto.decrypt(cipher1);
    int decrypted2 = crypto.decrypt(cipher2);
    
    cout << "Decrypted messages: " << decrypted1 << ", " << decrypted2 << endl;
    
    // Test homomorphic addition
    cout << "\nTesting homomorphic addition:" << endl;
    Vector<MAX_N> cipher_sum = crypto.homomorphic_add(cipher1, cipher2);
    int decrypted_sum = crypto.decrypt(cipher_sum);
    cout << "Homomorphic addition result: " << decrypted_sum << endl;
    cout << "Expected (mod 2): " << (message1 + message2) % 2 << endl;
    
    // Test homomorphic multiplication
    cout << "\nTesting homomorphic multiplication:" << endl;
    Vector<MAX_N> cipher_prod = crypto.homomorphic_multiply(cipher1, cipher2);
    int decrypted_prod = crypto.decrypt(cipher_prod);
    cout << "Homomorphic multiplication result: " << decrypted_prod << endl;
    cout << "Expected: " << (message1 * message2) << endl;

    // New proper LWE (a,b) encryption tests
    cout << "\nTesting improved LWE (a,b) encryption/decryption over 50 trials..." << endl;
    int trials = 50; int errors = 0;
    for (int i = 0; i < trials; ++i) {
        int m = i % 2;
        LWECrypto::LweCiphertext ct = crypto.encrypt_bit(m);
        int dm = crypto.decrypt_bit(ct);
        if (dm != m) errors++;
    }
    cout << "Errors: " << errors << "/" << trials << (errors==0?" (OK)":" (HAS ERRORS)") << endl;
    if (errors) {
        cout << "Showing first 5 sample (a,b) decryptions:" << endl;
        int shown = 0;
        for (int i = 0; i < trials && shown < 5; ++i) {
            int m = i % 2;
            LWECrypto::LweCiphertext ct = crypto.encrypt_bit(m);
            int dm = crypto.decrypt_bit(ct);
            if (dm != m) {
                cout << "m=" << m << " decrypted=" << dm << " b=" << ct.b << " a=[";
                for (int k=0;k<5;k++){cout<<ct.a[k]; if(k<4) cout<<",";}
                cout << "]" << endl;
                shown++;
            }
        }
    }
}

// Test computational complexity analysis
void test_performance() {
    cout << "\n=== Performance Analysis ===" << endl;
    
    LWECrypto crypto;
    
    cout << "Performing 100 encryption operations..." << endl;
    
    // Simple timing simulation (counts operations)
    int encryption_ops = 0;
    for (int i = 0; i < 100; i++) {
        Vector<MAX_N> cipher = crypto.encrypt(i % 2);
        encryption_ops += MAX_N * 3;  // Rough operation count
    }
    
    cout << "Approximate operations for 100 encryptions: " << encryption_ops << endl;
    
    cout << "Performing 50 homomorphic additions..." << endl;
    
    Vector<MAX_N> c1 = crypto.encrypt(0);
    Vector<MAX_N> c2 = crypto.encrypt(1);
    
    int addition_ops = 0;
    for (int i = 0; i < 50; i++) {
        Vector<MAX_N> result = crypto.homomorphic_add(c1, c2);
        addition_ops += MAX_N;  // Vector addition
    }
    
    cout << "Approximate operations for 50 additions: " << addition_ops << endl;
}

// Demonstrate practical usage scenario
void demonstrate_practical_usage() {
    cout << "\n=== Practical Usage Demonstration ===" << endl;
    
    LWECrypto crypto;
    
    cout << "Scenario: Secure computation of (a + b) * c where a=1, b=0, c=1" << endl;
    
    // Encrypt the inputs
    Vector<MAX_N> enc_a = crypto.encrypt(1);
    Vector<MAX_N> enc_b = crypto.encrypt(0);
    Vector<MAX_N> enc_c = crypto.encrypt(1);
    
    cout << "Encrypted inputs a, b, c" << endl;
    
    // Compute (a + b)
    Vector<MAX_N> enc_sum = crypto.homomorphic_add(enc_a, enc_b);
    cout << "Computed encrypted (a + b)" << endl;
    
    // Compute (a + b) * c
    Vector<MAX_N> enc_result = crypto.homomorphic_multiply(enc_sum, enc_c);
    cout << "Computed encrypted (a + b) * c" << endl;
    
    // Decrypt the result
    int result = crypto.decrypt(enc_result);
    cout << "Final result: " << result << endl;
    cout << "Expected result: " << ((1 + 0) * 1) << endl;
    
    // Demonstrate noise management
    cout << "\nDemonstrating noise reduction:" << endl;
    Vector<MAX_N> reduced_noise = crypto.reduce_noise(enc_result);
    int clean_result = crypto.decrypt(reduced_noise);
    cout << "Result after noise reduction: " << clean_result << endl;
}

int main() {
    cout << "LWE-based Fully Homomorphic Encryption Implementation" << endl;
    cout << "Based on Dowerah et al. (IET Information Security 2022)" << endl;
    cout << "=====================================================" << endl;
    
    try {
        // Run all tests
        test_modular_arithmetic();
        test_matrix_operations();
        test_polynomial_operations();
        test_random_utils();
        test_lwe_cryptosystem();
        test_performance();
        demonstrate_practical_usage();
        
        cout << "\n=====================================================" << endl;
        cout << "All tests completed successfully!" << endl;
        
    } catch (const exception& e) {
        cout << "Error during testing: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
