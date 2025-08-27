#ifndef LWE_CRYPTO_H
#define LWE_CRYPTO_H

#include "types.h"
#include "modular_arithmetic.h"
#include "matrix_operations.h"
#include "polynomial_operations.h"
#include "random_utils.h"

class LWECrypto {
private:
    // System parameters
    int n;           // Dimension
    int q;           // Field modulus
    int l;           // Polynomial parameter
    int r;           // Polynomial degree
    int r1;          // Generator polynomial degree
    int dim_I;       // Ideal dimension
    int dim_I2;      // Extended ideal dimension
    
    // Key components
    Matrix<MAX_N, MAX_N> B;              // Basis matrix
    Matrix<MAX_N, MAX_N> G;              // Evaluation matrix
    Vector<MAX_N> s1, s2;                // Secret vectors
    Vector<MAX_N> sk;                    // LWE secret key (improved scheme)
    Matrix<MAX_N, MAX_N> R1, R1_inv;     // Randomization matrices
    Matrix<MAX_N, MAX_N> E, D;           // Encryption/Decryption matrices
    Matrix<MAX_N, MAX_N> P;              // Bit decomposition matrix
    
    // Polynomial structures
    Polynomial generator;                 // Generator polynomial
    Polynomial basis_polys[MAX_DIM_I];   // Polynomial basis
    Vector<2> eval_points[MAX_N];        // Evaluation points
    
    // Tensor matrices for homomorphic operations
    Matrix<MAX_N, MAX_N> T[MAX_N];       // Tensor matrices
    
public:
    LWECrypto() : n(5), q(17), l(2), r(3), r1(1), dim_I(3), dim_I2(10) {
        ModularArithmetic::set_field(q);
        initialize_system();
    }

    // Lightweight ciphertext structure for proper LWE form (a,b)
    struct LweCiphertext {
        Vector<MAX_N> a; // length n (only first n entries used)
        mod_int b;       // scalar component
    };
    
    // Initialize the cryptographic system
    void initialize_system() {
        // Initialize random number generator
        RandomUtils::init_random(12345);
        
        // Generate evaluation points
        RandomUtils::generate_evaluation_points<MAX_N>(eval_points, l);
        
        // Create generator polynomial g = x^r1
        PolynomialOperations::create_generator_polynomial(r1, generator);
        
        // Generate polynomial basis for ideal
        int basis_count = PolynomialOperations::generate_ideal_basis(
            l, r, r1, generator, basis_polys, MAX_DIM_I);
        
        // Evaluate basis at points to form matrix B
        Matrix<MAX_N, MAX_DIM_I> B_temp;
        PolynomialOperations::evaluate_basis_at_points<MAX_N, MAX_DIM_I>(
            basis_polys, basis_count, eval_points, n, B_temp);
        
        // Copy to B matrix (transpose)
        for (int i = 0; i < dim_I; i++) {
            for (int j = 0; j < n; j++) {
                B[i][j] = B_temp[j][i];
            }
        }
        ModularArithmetic::modular_matrix(B);
        
        // Generate secret vectors in kernel of B
        generate_secret_vectors();
        
        // Generate randomization matrices
        generate_randomization_matrices();
        
        // Setup encryption/decryption matrices
        setup_encryption_matrices();
        
        // Setup tensor matrices for homomorphic operations
        setup_tensor_matrices();
        
        // Setup bit decomposition matrix
        setup_bit_decomposition();

    // Generate improved LWE secret key sk (binary / small entries)
    keygen_lwe();
    }
    
    // Generate secret vectors s1, s2 in kernel of B
    void generate_secret_vectors() {
        // This is a simplified version - in practice you'd solve for kernel vectors
        Vector<3> B1_part;
        Vector<2> B2_part;
        
        // Extract submatrices
        Matrix<3, 3> B1;
        Matrix<2, 3> B2;
        
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                B1[i][j] = B[i][j];
            }
        }
        
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 3; j++) {
                B2[i][j] = B[i + 3][j];
            }
        }
        
        // Solve for secret vectors (simplified)
        s1[0] = 1; s1[1] = 0; s1[2] = 0; s1[3] = 1; s1[4] = 0;
        s2[0] = 0; s2[1] = 1; s2[2] = 0; s2[3] = 0; s2[4] = 1;
        
        ModularArithmetic::modular_vector(s1);
        ModularArithmetic::modular_vector(s2);
    }

    // Generate LWE secret key sk (independent of legacy s1/s2)
    void keygen_lwe() {
        for (int i = 0; i < n; ++i) {
            sk[i] = RandomUtils::random_int(0,1); // binary secret
        }
        // Zero-out the rest for determinism
        for (int i = n; i < MAX_N; ++i) sk[i] = 0;
    }
    
    // Generate randomization matrices R1 and R1_inv
    void generate_randomization_matrices() {
        // Generate random R2 submatrix
        Matrix<3, 2> R2;
        RandomUtils::generate_random_matrix(R2);
        
        // Construct block matrix R1 = [I R2; 0 I]
        MatrixOperations::identity(R1);
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 2; j++) {
                R1[i][j + 3] = R2[i][j];
            }
        }
        
        // Construct inverse R1_inv = [I -R2; 0 I]
        MatrixOperations::identity(R1_inv);
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 2; j++) {
                R1_inv[i][j + 3] = ModularArithmetic::mod_sub(0, R2[i][j]);
            }
        }
        
        ModularArithmetic::modular_matrix(R1);
        ModularArithmetic::modular_matrix(R1_inv);
    }
    
    // Setup encryption and decryption matrices
    void setup_encryption_matrices() {
        // Initialize matrices
        MatrixOperations::identity(E);
        MatrixOperations::identity(D);
        
        // Set up D matrix with secret vectors
        for (int i = 0; i < dim_I; i++) {
            D[i][0] = s1[i];
            D[i][1] = s2[i];
        }
        
        // Apply R1_inv to D
        Matrix<MAX_N, MAX_N> D_temp;
        MatrixOperations::multiply(D, R1_inv, D_temp);
        MatrixOperations::copy_matrix(D_temp, D);
        
        ModularArithmetic::modular_matrix(E);
        ModularArithmetic::modular_matrix(D);
    }
    
    // Setup tensor matrices for homomorphic operations
    void setup_tensor_matrices() {
        // Initialize tensor matrices T[i]
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < MAX_N; i++) {
                for (int j = 0; j < MAX_N; j++) {
                    T[k][i][j] = 0;
                }
            }
            // Diagonal tensor for basic operations
            T[k][k][k] = 1;
        }
    }
    
    // Setup bit decomposition matrix P
    void setup_bit_decomposition() {
        int log_q = 0;
        int temp_q = q;
        while (temp_q > 1) {
            log_q++;
            temp_q /= 2;
        }
        
        // Initialize P matrix
        for (int i = 0; i < MAX_N; i++) {
            for (int j = 0; j < MAX_N; j++) {
                P[i][j] = 0;
            }
        }
        
        // Set up bit decomposition pattern
        for (int j = 0; j < n; j++) {
            for (int i = 0; i < log_q; i++) {
                if (i * n + j < MAX_N) {
                    P[i * n + j][j] = ModularArithmetic::mod_pow(2, i);
                }
            }
        }
    }
    
    // Encrypt a message bit
    Vector<MAX_N> encrypt(int message_bit) {
        Vector<MAX_N> ciphertext;
        Vector<MAX_N> error;
        
        // Generate error vector
        RandomUtils::generate_error_vector(error, 2);
        
        // Basic LWE encryption: c = A*s + e + m*(q/2)
        // Simplified version
        for (int i = 0; i < n; i++) {
            ciphertext[i] = error[i];
            if (i == 0 && message_bit) {
                ciphertext[i] = ModularArithmetic::mod_add(ciphertext[i], q / 2);
            }
        }
        
        ModularArithmetic::modular_vector(ciphertext);
        return ciphertext;
    }

    // Improved LWE encryption: given bit m returns (a,b) with a uniform and b = <a,sk> + e + m*q/2
    LweCiphertext encrypt_bit(int message_bit) {
        LweCiphertext ct;
        // Helper lambdas for positive modular arithmetic in [0,q)
        auto pos_mod = [this](int x)->int { int r = x % q; if (r < 0) r += q; return r; };
        auto pos_add = [this,&pos_mod](int a,int b){ return pos_mod(a + b); };
        auto pos_sub = [this,&pos_mod](int a,int b){ return pos_mod(a - b); };

        // sample a uniformly in Z_q^n (store as symmetric afterwards only for display if needed)
        for (int i = 0; i < n; ++i) {
            int raw = RandomUtils::random_int(0, q-1);
            ct.a[i] = raw; // keep raw in [0,q)
        }
        // small error e in {-1,0,1}
        int e = RandomUtils::random_int(-1,1);
        int ip = 0;
        for (int i = 0; i < n; ++i) {
            ip = pos_add(ip, (ct.a[i] * sk[i]) % q);
        }
        int b = pos_add(ip, e); // add error
        if (message_bit) b = pos_add(b, q/2); // embed bit half-way
        ct.b = b; // store in [0,q)
        // Convert a entries to symmetric representatives for downstream operations relying on ModularArithmetic
        for (int i = 0; i < n; ++i) ct.a[i] = ModularArithmetic::modular(ct.a[i]);
        return ct;
    }

    // Improved LWE decryption: returns recovered bit
    int decrypt_bit(const LweCiphertext &ct) const {
        // We stored b in [0,q) but a[] as symmetric. Reconstruct inner product modulo q using positive domain.
        auto pos_mod = [this](int x)->int { int r = x % q; if (r < 0) r += q; return r; };
        auto pos_add = [this,&pos_mod](int a,int b){ return pos_mod(a + b); };
        auto pos_sub = [this,&pos_mod](int a,int b){ return pos_mod(a - b); };
        int ip = 0;
        for (int i = 0; i < n; ++i) {
            // Convert symmetric a[i] back to [0,q)
            int ai = pos_mod(ct.a[i]);
            ip = pos_add(ip, (ai * sk[i]) % q);
        }
        int t = pos_sub(ct.b, ip); // t in [0,q)
        // Decision interval: encode bit 1 shifted by q/2. Use bands: [q/4, 3q/4) = 1 else 0
        int q4 = q/4; // integer division
        int three_q4 = 3*q4; // coarse but acceptable for small q
        if (three_q4 <= q/2) three_q4 = (3*q)/4; // adjust if truncation too aggressive
        return (t >= q4 && t < three_q4) ? 1 : 0;
    }
    
    // Decrypt a ciphertext
    int decrypt(const Vector<MAX_N>& ciphertext) {
        // Compute inner product with secret key
        mod_int result = 0;
        for (int i = 0; i < n; i++) {
            result = ModularArithmetic::mod_add(result,
                ModularArithmetic::mod_mul(ciphertext[i], s1[i]));
        }
        
        // Threshold decryption
        int threshold = q / 4;
        return (abs(result) > threshold) ? 1 : 0;
    }
    
    // Homomorphic addition
    Vector<MAX_N> homomorphic_add(const Vector<MAX_N>& c1, const Vector<MAX_N>& c2) {
        Vector<MAX_N> result;
        MatrixOperations::add_vectors(c1, c2, result);
        return result;
    }
    
    // Homomorphic multiplication (simplified)
    Vector<MAX_N> homomorphic_multiply(const Vector<MAX_N>& c1, const Vector<MAX_N>& c2) {
        Vector<MAX_N> result;
        
        // This is a simplified version - full implementation would use
        // the tensor matrices and relinearization
        for (int i = 0; i < n; i++) {
            result[i] = ModularArithmetic::mod_mul(c1[i], c2[i]);
        }
        
        ModularArithmetic::modular_vector(result);
        return result;
    }
    
    // Apply relinearization after multiplication
    Vector<MAX_N> relinearize(const Vector<MAX_N>& expanded_ciphertext) {
        Vector<MAX_N> result;
        
        // Apply evaluation key transformation (simplified)
        MatrixOperations::multiply_vector(P, expanded_ciphertext, result);
        ModularArithmetic::modular_vector(result);
        
        return result;
    }
    
    // Generate fresh encryption of zero for bootstrapping
    Vector<MAX_N> generate_zero_encryption() {
        return encrypt(0);
    }
    
    // Noise reduction (simplified bootstrapping)
    Vector<MAX_N> reduce_noise(const Vector<MAX_N>& noisy_ciphertext) {
        // Decrypt and re-encrypt (simplified bootstrapping)
        int message = decrypt(noisy_ciphertext);
        return encrypt(message);
    }
    
    // Print system parameters
    void print_parameters() {
        std::cout << "LWE Parameters:" << std::endl;
        std::cout << "n = " << n << ", q = " << q << ", l = " << l;
        std::cout << ", r = " << r << ", r1 = " << r1 << std::endl;
        std::cout << "dim_I = " << dim_I << ", dim_I2 = " << dim_I2 << std::endl;
    std::cout << "(Improved LWE mode active: simple (a,b) encryption)" << std::endl;
    }
    
    // Print vector (for debugging)
    template<int SIZE>
    void print_vector(const Vector<SIZE>& vec, const char* name) {
        std::cout << name << ": [";
        for (int i = 0; i < SIZE && i < 10; i++) {  // Print first 10 elements
            std::cout << vec[i];
            if (i < SIZE - 1 && i < 9) std::cout << ", ";
        }
        std::cout << "]" << std::endl;
    }
};

#endif // LWE_CRYPTO_H
