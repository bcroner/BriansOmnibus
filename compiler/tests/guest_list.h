/* Guest functions: every one is uint64_t f(uint64_t a, uint64_t b, uint64_t c, uint8_t *buf), buf = 256 bytes. */
#define GUEST_INT(X) \
    X(arith64) X(arith32) X(arith16) X(arith8) X(compare_all) X(shifts) X(rotates) X(bitfields) X(mul_wide) X(divide64) \
    X(divide32) X(divide_small) X(overflow) X(wide_add) X(bits_count) X(byteswap) X(branches) X(switch_case) X(gcd) X(fib_rec) \
    X(crc32_bitwise) X(sort_words) X(sieve) X(strings) X(memory_mix) X(struct_walk) X(func_pointers) X(collatz) X(sha_mix) \
    X(matrix) X(atomics) X(globals) X(ternaries) X(xorshift_loop) X(bit_tests) X(many_args) X(unaligned)
#define GUEST_VEC(X) X(vec_add32) X(vec_mix) X(vec_cmp) X(vec_sum) X(vec_bytes) X(vec_shift)
#define GUEST_FP(X)  X(fp_arith) X(fp_compare) X(fp_convert) X(fp_newton) X(fp_float32) X(fp_minmax) X(fp_vec)
