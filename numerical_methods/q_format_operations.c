/**
 * @file
 * @brief [Q-format](https://en.wikipedia.org/wiki/Q_(number_format)) fixed-point arithmetic implementation
 * @details
 * Implementing Q31 fixed-point arithmetic operations commonly used in ARM Cortex-M DSP programming.
 * Q31 format represents numbers in the range [-1, 0.9999999995] with a scaling factor of 2^31.
 * 
 * In ARM CMSIS-DSP, these are often optimized using intrinsics like __QADD, __QSUB, etc.
 * Here we provide a portable C implementation to demonstrate the logic.
 */

#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include <stdbool.h>
#include <inttypes.h>

/**
 * @brief Q31 fixed-point type definition
 */
typedef int32_t q31_t;

/**
 * @brief Maximum value for Q31
 */
#define Q31_MAX ((q31_t)0x7FFFFFFF)

/**
 * @brief Minimum value for Q31
 */
#define Q31_MIN ((q31_t)0x80000000)

/**
 * @brief Convert float to Q31
 * @param x Float value (should be in range [-1.0, 1.0))
 * @return Q31 representation
 */
q31_t float_to_q31(float x) {
    if (x >= 1.0f) return Q31_MAX;
    if (x <= -1.0f) return Q31_MIN;
    return (q31_t)(x * 2147483648.0f); // 2^31
}

/**
 * @brief Convert Q31 to float
 * @param x Q31 value
 * @return Float representation
 */
float q31_to_float(q31_t x) {
    return (float)x / 2147483648.0f;
}

/**
 * @brief Q31 Addition with Saturation
 * @param a First operand
 * @param b Second operand
 * @return Saturated sum
 */
q31_t q31_add(q31_t a, q31_t b) {
    int64_t result = (int64_t)a + b;
    if (result > Q31_MAX) return Q31_MAX;
    if (result < Q31_MIN) return Q31_MIN;
    return (q31_t)result;
}

/**
 * @brief Q31 Subtraction with Saturation
 * @param a First operand
 * @param b Second operand
 * @return Saturated difference
 */
q31_t q31_sub(q31_t a, q31_t b) {
    int64_t result = (int64_t)a - b;
    if (result > Q31_MAX) return Q31_MAX;
    if (result < Q31_MIN) return Q31_MIN;
    return (q31_t)result;
}

/**
 * @brief Q31 Multiplication
 * @details Multiplies two Q31 numbers and keeps the high 31 bits of the result.
 * Effectively: (a * b) >> 31
 * @param a First operand
 * @param b Second operand
 * @return Product in Q31
 */
q31_t q31_mul(q31_t a, q31_t b) {
    // Determine result using 64-bit arithmetic
    int64_t product = (int64_t)a * b;
    
    // Shift right by 31 to maintain Q31 format
    // Note: In typical DSP, we might shift by 31.
    // However, product of two Q31 numbers (range -1 to 1) results in Q62.
    // We need Q31 result.
    // Example: 0.5 * 0.5 = 0.25
    // (1<<30) * (1<<30) = (1<<60)
    // We want (1<<29)
    // (1<<60) >> 31 = (1<<29)
    
    // Corner case: -1 * -1 = 1 (overflows Q31 max)
    if (a == Q31_MIN && b == Q31_MIN) {
        return Q31_MAX;
    }
    
    // The result of multiplication needs to be shifted right by 31 bits
    return (q31_t)(product >> 31);
}

/**
 * @brief Main function to demonstrate Q31 operations
 */
int main() {
    float f1 = 0.5f;
    float f2 = -0.25f;
    float f3 = 0.9f;
    
    printf("Demonstrating Q31 Fixed-Point Operations:\n\n");

    // Conversion Test
    q31_t q1 = float_to_q31(f1);
    q31_t q2 = float_to_q31(f2);
    q31_t q3 = float_to_q31(f3);
    
    printf("Float to Q31:\n");
    printf("  %f -> %" PRId32 " (Hex: 0x%08X)\n", f1, q1, q1);
    printf("  %f -> %" PRId32 " (Hex: 0x%08X)\n", f2, q2, q2);
    printf("  Q31 to Float: %" PRId32 " -> %f\n", q1, q31_to_float(q1));
    printf("\n");

    // Addition
    printf("Addition (0.5 + -0.25):\n");
    q31_t sum = q31_add(q1, q2);
    printf("  Q31 Result: %" PRId32 "\n", sum);
    printf("  Float Result: %f\n", q31_to_float(sum));
    printf("  Expected: %f\n", f1 + f2);
    printf("\n");
    
    // Saturation Test
    printf("Addition Saturation Test (0.9 + 0.5):\n");
    // 0.9 + 0.5 = 1.4 (Overflows Q31 range [-1, 1))
    q31_t sat_sum = q31_add(q3, q1); 
    printf("  Q31 Result: %" PRId32 " (Should be MAX: %d)\n", sat_sum, Q31_MAX);
    printf("  Float Result: %f\n", q31_to_float(sat_sum));
    printf("\n");

    // Multiplication
    printf("Multiplication (0.5 * -0.25):\n");
    q31_t prod = q31_mul(q1, q2);
    printf("  Q31 Result: %" PRId32 "\n", prod);
    printf("  Float Result: %f\n", q31_to_float(prod));
    printf("  Expected: %f\n", f1 * f2);
    
    return 0;
}
