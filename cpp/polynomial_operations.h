#ifndef POLYNOMIAL_OPERATIONS_H
#define POLYNOMIAL_OPERATIONS_H

#include "types.h"
#include "modular_arithmetic.h"

class PolynomialOperations {
public:
    // Evaluate monomial at point (x, y)
    static mod_int evaluate_monomial(const Monomial& mono, mod_int x, mod_int y) {
        mod_int result = 1;
        
        // Compute x^x_degree
        for (int i = 0; i < mono.x_degree; i++) {
            result = ModularArithmetic::mod_mul(result, x);
        }
        
        // Compute y^y_degree
        for (int i = 0; i < mono.y_degree; i++) {
            result = ModularArithmetic::mod_mul(result, y);
        }
        
        return result;
    }
    
    // Evaluate polynomial at point (x, y)
    static mod_int evaluate_polynomial(const Polynomial& poly, mod_int x, mod_int y) {
        mod_int result = 0;
        
        for (int i = 0; i < poly.num_terms; i++) {
            mod_int term_value = ModularArithmetic::mod_mul(
                poly.coefficients[i],
                evaluate_monomial(poly.terms[i], x, y)
            );
            result = ModularArithmetic::mod_add(result, term_value);
        }
        
        return result;
    }
    
    // Generate all monomials up to degree r with l variables
    static int generate_monomials(int l, int r, Monomial* monomials, int max_count) {
        int count = 0;
        
        // Add constant term
        if (count < max_count) {
            monomials[count] = Monomial(0, 0);
            count++;
        }
        
        // Generate monomials of each degree
        for (int degree = 1; degree <= r && count < max_count; degree++) {
            for (int x_deg = 0; x_deg <= degree && count < max_count; x_deg++) {
                int y_deg = degree - x_deg;
                if (y_deg >= 0 && y_deg <= l - 1) {  // Assuming l variables includes x,y
                    monomials[count] = Monomial(x_deg, y_deg);
                    count++;
                }
            }
        }
        
        return count;
    }
    
    // Generate polynomial basis for ideal
    static int generate_ideal_basis(int l, int r, int r1, const Polynomial& generator,
                                   Polynomial* basis, int max_count) {
        // Generate monomials of degree less than r-r1
        Monomial monomials[64];
        int mono_count = generate_monomials(l, r - r1, monomials, 64);
        
        int basis_count = 0;
        
        // Multiply each monomial by the generator polynomial
        for (int i = 0; i < mono_count && basis_count < max_count; i++) {
            basis[basis_count].num_terms = 0;
            
            // For each term in the generator polynomial
            for (int j = 0; j < generator.num_terms; j++) {
                if (basis[basis_count].num_terms < Polynomial::MAX_TERMS) {
                    // Multiply monomial by generator term
                    basis[basis_count].terms[basis[basis_count].num_terms] = 
                        Monomial(monomials[i].x_degree + generator.terms[j].x_degree,
                                monomials[i].y_degree + generator.terms[j].y_degree);
                    basis[basis_count].coefficients[basis[basis_count].num_terms] = 
                        generator.coefficients[j];
                    basis[basis_count].num_terms++;
                }
            }
            basis_count++;
        }
        
        return basis_count;
    }
    
    // Evaluate polynomial basis at evaluation points
    template<int POINTS, int BASIS_SIZE>
    static void evaluate_basis_at_points(const Polynomial* basis, int basis_count,
                                        const Vector<2>* eval_points, int point_count,
                                        Matrix<POINTS, BASIS_SIZE>& result) {
        for (int i = 0; i < point_count && i < POINTS; i++) {
            for (int j = 0; j < basis_count && j < BASIS_SIZE; j++) {
                result[i][j] = evaluate_polynomial(basis[j], 
                    eval_points[i][0], eval_points[i][1]);
            }
        }
    }
    
    // Create generator polynomial g = x^r1
    static void create_generator_polynomial(int r1, Polynomial& generator) {
        generator.num_terms = 1;
        generator.terms[0] = Monomial(r1, 0);  // x^r1
        generator.coefficients[0] = 1;
    }
    
    // Compute polynomial modulo another polynomial (simplified)
    static void polynomial_mod(const Polynomial& poly, const Polynomial& modulus, 
                              Polynomial& result) {
        // Simplified implementation - just copy for now
        // In a full implementation, this would perform polynomial division
        result = poly;
        
        // Reduce coefficients modulo q
        for (int i = 0; i < result.num_terms; i++) {
            result.coefficients[i] = ModularArithmetic::modular(result.coefficients[i]);
        }
    }
    
    // Add two polynomials
    static void add_polynomials(const Polynomial& a, const Polynomial& b, Polynomial& result) {
        result.num_terms = 0;
        
        // This is a simplified implementation
        // In practice, you'd need to combine like terms
        for (int i = 0; i < a.num_terms && result.num_terms < Polynomial::MAX_TERMS; i++) {
            result.terms[result.num_terms] = a.terms[i];
            result.coefficients[result.num_terms] = a.coefficients[i];
            result.num_terms++;
        }
        
        for (int i = 0; i < b.num_terms && result.num_terms < Polynomial::MAX_TERMS; i++) {
            result.terms[result.num_terms] = b.terms[i];
            result.coefficients[result.num_terms] = b.coefficients[i];
            result.num_terms++;
        }
        
        // Reduce coefficients
        for (int i = 0; i < result.num_terms; i++) {
            result.coefficients[i] = ModularArithmetic::modular(result.coefficients[i]);
        }
    }
    
    // Multiply polynomial by scalar
    static void scalar_multiply(const Polynomial& poly, mod_int scalar, Polynomial& result) {
        result = poly;
        for (int i = 0; i < result.num_terms; i++) {
            result.coefficients[i] = ModularArithmetic::mod_mul(result.coefficients[i], scalar);
        }
    }
};

#endif // POLYNOMIAL_OPERATIONS_H
