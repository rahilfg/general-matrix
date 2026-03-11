
#pragma once
#include <array>
#include <cstddef>
#include <type_traits>
#include "matrix.h"

namespace mxx {

// Fixed-size matrix with stack storage for small N
// Provides constexpr identity and determinant helpers.

template <std::size_t N>
struct Mat {
    static_assert(N > 0, "N must be > 0");
    std::array<double, N*N> a{}; // zero-initialized

    constexpr double &at(std::size_t i, std::size_t j) { return a[i*N + j]; }
    constexpr double  at(std::size_t i, std::size_t j) const { return a[i*N + j]; }

    // Convert to C Matrix (heap-alloc) for interop
    Matrix to_c() const {
        Matrix C = mat_zero((int)N);
        for (std::size_t i=0;i<N;i++)
            for (std::size_t j=0;j<N;j++)
                MAT_AT(C,(int)i,(int)j) = at(i,j);
        return C;
    }

    static constexpr Mat identity() {
        Mat I{};
        for (std::size_t i=0;i<N;i++) I.a[i*N + i] = 1.0;
        return I;
    }
};

// Generic constexpr determinant by Laplace expansion (exponential, use for small N)
// For N up to ~5 at compile time use only.

template <std::size_t N>
struct Det {
    static constexpr double eval(const std::array<double,N*N>& m) {
        double d = 0.0;
        for (std::size_t j=0;j<N;j++) {
            // Build minor (0,j)
            std::array<double,(N-1)*(N-1)> minor{};
            std::size_t idx=0;
            for (std::size_t r=1;r<N;r++) {
                for (std::size_t c=0;c<N;c++) if (c!=j) minor[idx++] = m[r*N + c];
            }
            double cofactor = ((j%2)==0 ? 1.0 : -1.0) * m[0*N + j] * Det<N-1>::eval(minor);
            d += cofactor;
        }
        return d;
    }
};

template <>
struct Det<1> {
    static constexpr double eval(const std::array<double,1>& m) { return m[0]; }
};

// Helper for Mat<N>

template <std::size_t N>
constexpr double det(const Mat<N>& M) {
    return Det<N>::eval(M.a);
}

} // namespace mxx
